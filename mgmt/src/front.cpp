// The front (front.h): a worker thread owns the GameSession; callers queue commands and read snapshots.
#include "footballmgmt/front.h"
#include "footballmgmt/booth_feed.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/watch.h"

#include <footballcall/broadcast.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <map>
#include <set>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>

#include "footballmgmt/dates.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/business.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/league.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {
const char* const kStepJob = "Continuing a day";
} // namespace

struct Front::Impl {
    std::unique_ptr<GameSession> s;
    std::atomic<GameSession*> live{nullptr}; // for stop() from the caller's thread
    bool chosen = false;                     // you picked your team (worker thread only)
    int stepFrom = -1;                       // the day a run of step_day began (-1: none running; worker thread only)
    bool stepAtStop = true;                  // the last step reached Continue's stop (worker thread only)
    std::string pageSection, pageScreen;     // the built screen on show (worker thread only)
    ui::PageArgs pageArgs;
    std::string pageNote;
    int pageNoteId = 0;
    std::string savesDir, dataDir;           // set_saves_dir (worker thread only)
    std::string settingsFile;                // M7: the App settings' file ("" = none: changes last the run)
    AppSettings app;
    int loads = 0;                           // leagues loaded
    mutable std::map<std::string, std::pair<std::filesystem::file_time_type, SaveInfo>> peeks; // a save read once until it changes
    mutable std::mutex m;               // guards view, jobs, quit
    std::condition_variable cv;
    std::deque<std::pair<std::string, std::function<void()>>> jobs; // (what it's doing, the job)
    FrontView view;
    bool quit = false;
    std::atomic<bool> closing{false};   // the front is going: a running load gives up
    int reviewSeason = 0;    // #124: the review the view shows (0 = the latest) and the club it reads ("" = yours)
    std::string reviewTeam;
    std::thread worker;
    // the match out in the engine (guarded by m)
    std::shared_ptr<FrontMatch> match;   // waiting for take_match
    const SimMatch* matchSim = nullptr;  // the engine's match while one is out
    bool matchTaken = false, matchDone = false, matchCancel = false;
    SimBoxScore matchBox;
    // M2: the booth's line files (loaded on the first watched game) and the last replay
    std::unique_ptr<fcall::RuleSet> boothRules;
    std::shared_ptr<const GameReplay> replay;
    int replayId = 0;
    // views asked for (worker thread only): #118 search, #102 compare, #86 the log's filters
    std::string searchQuery, compareA, compareB, txTeam, txType, txOther;

    Impl() { worker = std::thread([this] { loop(); }); }
    ~Impl()
    {
        {
            std::lock_guard<std::mutex> g(m);
            quit = true;
            jobs.clear();
        }
        closing = true; // a load in progress stops at the end of its day
        if (GameSession* x = live.load()) x->stop_request = true;
        cv.notify_all();
        if (worker.joinable()) worker.join();
    }

    // SimEngine::human, on the worker thread inside a Continue: hand the match out and wait for the engine.
    SimBoxScore hand_over(const SimMatch& sm, const std::string& me, const std::string& title, fcall::BoothInfo booth = {},
                          std::string line = {}, double vig = 0, std::shared_ptr<std::vector<std::string>> said = nullptr, double fill = -1)
    {
        auto fm = std::make_shared<FrontMatch>();
        fm->line = std::move(line); // #126
        fm->linesOn = !fm->line.empty();
        fm->vig = vig;
        fm->fill = fill;
        fm->booth = std::move(booth);
        fm->setup = sm.setup;
        fm->you = sm.request.home == me ? 0 : 1;
        fm->home = sm.setup.teams[0].name;
        fm->away = sm.setup.teams[1].name;
        fm->title = title;
        std::unique_lock<std::mutex> g(m);
        match = fm;
        matchSim = &sm;
        matchTaken = matchDone = matchCancel = false;
        view.playing = true;
        view.busyText = "Your game: " + title;
        ++view.version;
        cv.notify_all();
        cv.wait(g, [this] { return quit || matchDone || matchCancel; });
        const bool done = matchDone;
        SimBoxScore box = std::move(matchBox);
        match.reset();
        matchSim = nullptr;
        view.playing = false;
        view.busyText = "Simming the rest of the day";
        ++view.version;
        g.unlock();
        if (!done) {
            // cancelled (the engine never got the game going, or closing): the sim plays it from the kickoff, full
            // mode as built. A game left partway never comes here: the engine finishes it from where it stands and
            // hands it back (finish_match; audit F8).
            fsim::Game game(sm.setup);
            SimGameTracker t(game);
            sim_rest_of_game(game, t);
            box = finish_sim_match(sm, game, t);
        }
        // a save keeps the game as played, and what the booth told for the season (booth plan 4a)
        if (s) s->record_played(box, said ? *said : std::vector<std::string>{});
        return box;
    }

    void push(const std::string& what, std::function<void()> job)
    {
        {
            std::lock_guard<std::mutex> g(m);
            jobs.emplace_back(what, std::move(job));
            view.busy = true;
            if (view.busyText.empty()) view.busyText = what;
            ++view.version;
        }
        cv.notify_all();
    }

    void loop()
    {
        for (;;) {
            std::pair<std::string, std::function<void()>> job;
            {
                std::unique_lock<std::mutex> g(m);
                cv.wait(g, [this] { return quit || !jobs.empty(); });
                if (quit) return;
                job = std::move(jobs.front());
                jobs.pop_front();
                if (job.first != kStepJob) stepFrom = -1; // anything else ends a run of steps
                view.busy = true;
                view.busyText = job.first;
                ++view.version;
            }
            std::string error;
            try {
                job.second();
            } catch (const std::exception& e) {
                error = e.what();
            } catch (...) {
                error = "unknown failure";
            }
            FrontView next;
            try {
                next = build();
            } catch (const std::exception& e) {
                if (error.empty()) error = e.what();
            } catch (...) {
                if (error.empty()) error = "unknown failure building the view";
            }
            std::lock_guard<std::mutex> g(m);
            next.version = view.version + 1;
            next.error = error.empty() ? std::string() : error;
            next.busy = !jobs.empty();
            next.busyText = jobs.empty() ? std::string() : jobs.front().first;
            if (!s) next.teams = view.teams;  // nothing built: keep what we had
            next.replay = replay; // M2
            next.replayId = replayId;
            view = std::move(next);
        }
    }

    // ------------------------------------------------------------ save and load (worker thread)
    std::vector<ui::SaveRow> list_saves() const
    {
        std::vector<ui::SaveRow> out;
        if (savesDir.empty()) return out;
        std::vector<std::pair<std::filesystem::file_time_type, std::filesystem::path>> files;
        std::error_code ec;
        for (const auto& e : std::filesystem::directory_iterator(savesDir, ec))
            if (e.is_regular_file(ec) && (e.path().extension() == ".sav" || e.path().extension() == ".json")) // M1 .sav; older replay saves .json
                files.push_back({e.last_write_time(ec), e.path()});
        std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (const auto& [t, f] : files) {
            const std::string path = f.generic_string();
            auto it = peeks.find(path);
            if (it == peeks.end() || it->second.first != t) it = peeks.insert_or_assign(path, std::make_pair(t, GameSession::peek(path))).first;
            const SaveInfo& i = it->second.second;
            out.push_back({f.stem().string(), path, i.ok, i.team, i.date, i.config, i.teamId, i.summary});
        }
        return out;
    }

    // A file name from anything: letters, digits, spaces, - and _ ("save" if nothing is left).
    static std::string clean_name(const std::string& name)
    {
        std::string c;
        for (char ch : name)
            if (std::isalnum(static_cast<unsigned char>(ch)) || ch == ' ' || ch == '-' || ch == '_') c += ch;
        while (!c.empty() && c.back() == ' ') c.pop_back();
        return c.empty() ? "save" : c;
    }

    std::string default_save_name() const
    {
        if (!s || !chosen) return "save";
        return clean_name(s->w().L.team(s->team()).fullName + " " + date_label(s->w().today));
    }

    void save_to(const std::string& name)
    {
        if (!s || !chosen) throw std::runtime_error("pick your team first");
        if (savesDir.empty()) throw std::runtime_error("no saves folder");
        const std::string clean = clean_name(name);
        const std::string err = s->save(savesDir + "/" + clean + ".sav");
        if (!err.empty()) throw std::runtime_error("Save failed: " + err);
        pageNote = "Saved: " + clean + " (" + date_label(s->w().today) + ")";
        ++pageNoteId;
    }

    // M1: an autosave at every stop Continue reaches. Three slots in rotation (Rob 2026-12-12: "Autosave 1" to
    // "Autosave 3"; each time the oldest, or an empty one, is overwritten), so one bad save can't lose a career. A
    // failure is a note, never a stop: the league goes on.
    void autosave()
    {
        if (!s || !chosen || savesDir.empty()) return;
        namespace fs = std::filesystem;
        std::string slot;
        fs::file_time_type oldest = fs::file_time_type::max();
        for (int k = 1; k <= 3; ++k) {
            const std::string p = savesDir + "/Autosave " + std::to_string(k) + ".sav";
            std::error_code ec;
            if (!fs::exists(p, ec)) { slot = p; break; }
            const auto t = fs::last_write_time(p, ec);
            if (!ec && t < oldest) { oldest = t; slot = p; }
        }
        if (slot.empty()) slot = savesDir + "/Autosave 1.sav";
        const std::string err = s->save(slot);
        if (!err.empty()) {
            pageNote = "Autosave failed: " + err;
            ++pageNoteId;
        }
    }

    void load_from(const std::string& path)
    {
        const SaveInfo info = GameSession::peek(path);
        if (!info.ok) throw std::runtime_error("Load failed: not a readable save");
        const std::string what = "Loading " + info.team + ", " + info.date;
        // the replay takes as long as simming those days did: the busy text follows the day it has reached
        std::atomic<int> day{0};
        std::atomic<bool> done{false};
        std::thread follow([&] {
            while (!done) {
                std::this_thread::sleep_for(std::chrono::milliseconds(250));
                const int d = day.load();
                std::lock_guard<std::mutex> g(m);
                view.busyText = d > 0 ? what + ": replaying, now at " + date_label(d) : what;
                ++view.version;
            }
        });
        std::string err;
        std::unique_ptr<GameSession> loaded;
        try {
            loaded = GameSession::load(path, err, dataDir.empty() ? DataDir() : DataDir(dataDir), &day, &closing);
        } catch (const std::exception& e) {
            err = e.what();
        } catch (...) {
            err = "unknown failure";
        }
        done = true;
        follow.join();
        if (!loaded) throw std::runtime_error("Load failed: " + (err.empty() ? std::string("unknown failure") : err));
        live = nullptr;
        s = std::move(loaded);
        live = s.get();
        chosen = !s->team().empty();
        stepFrom = -1;
        stepAtStop = true;
        pageSection.clear();
        pageScreen.clear();
        pageArgs.clear();
        ++loads;
        pageNote = "Loaded: " + info.team + ", " + info.date;
        ++pageNoteId;
    }

    // Everything the UI shows, read on the worker thread (the only thread that touches the World).
    FrontView build() const
    {
        FrontView v;
        v.savesDir = savesDir;
        v.saves = list_saves();
        v.app = app;
        v.loads = loads;
        v.pageNote = pageNote;
        v.pageNoteId = pageNoteId;
        if (!s) return v;
        const World& w = s->w();
        v.ready = true;
        auto name = [&](const std::string& id) {
            for (const auto& t : w.L.teams)
                if (t.id == id) return t.fullName.empty() ? t.city + " " + t.name : t.fullName;
            return id;
        };
        auto divName = [&](const std::string& id) {
            for (const auto& d : w.L.divisions)
                if (d.id == id) return d.name;
            return id;
        };
        for (const auto& t : w.L.teams) {
            v.teams.push_back({t.id, name(t.id), divName(t.divisionId)});
            v.teams.back().logo = logo_key(t.logo, t.primary, t.secondary);
        }
        const std::string me = s->team();
        v.chosen = chosen;
        v.date = date_label(w.today);
        v.teamName = name(me);
        v.stopLabel = s->stop().label;
        v.stopHard = s->stop().hard;
        v.nextStop = s->next_stop_line();
        v.held = (s->stop().kind == StopKind::DepthChart || s->stop().kind == StopKind::CheckIn) && s->stop().day == s->w().today;
        v.nextStopDetail = s->next_stop_detail();
        v.lastSim = s->last_sim;

        const Standings st = s->standings_now();
        std::string myDiv;
        for (const auto& t : w.L.teams)
            if (t.id == me) myDiv = t.divisionId;
        std::vector<const TeamRecord*> rows;
        for (const auto& r : st.teams) {
            if (r.teamId == me) v.record = r.record();
            for (const auto& t : w.L.teams)
                if (t.id == r.teamId && t.divisionId == myDiv) rows.push_back(&r);
        }
        std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->pct() > b->pct(); });
        for (const TeamRecord* r : rows) v.division.push_back({name(r->teamId), r->record(), r->pf, r->pa, r->teamId == me});

        if (const GameResult* g = s->last_game()) {
            const bool home = g->home == me;
            const int us = home ? g->homeScore : g->awayScore, them = home ? g->awayScore : g->homeScore;
            v.lastGame = "Week " + std::to_string(g->week) + ": " + name(g->away) + " " + std::to_string(g->awayScore) + " at " + name(g->home) + " " +
                         std::to_string(g->homeScore) + (us > them ? " (W)" : us < them ? " (L)" : " (T)");
        }
        int lastWeek = 0;
        for (const auto& g : w.season.results) lastWeek = std::max(lastWeek, g.week);
        for (const auto& g : w.season.results)
            if (g.week == lastWeek && lastWeek > 0) {
                FrontGame fg{name(g.home), name(g.away), g.homeScore, g.awayScore, g.week, g.home == me || g.away == me};
                if (const GameLine* l = game_line(w, g.gameId)) { // #126: the closing line kept on the result
                    fg.line = line_text(w, *l);
                    fg.lineResult = line_result_text(w, *l);
                }
                v.scores.push_back(fg);
            }

        // #126: next week's slate with the book's lines
        v.linesOn = odds_on(w);
        for (const GameLine* l : slate(w, lastWeek + 1)) {
            FrontGame fg{name(l->home), name(l->away), 0, 0, l->week, l->home == me || l->away == me};
            fg.line = line_text(w, *l);
            v.slate.push_back(fg);
        }
        for (const auto& t : s->todos())
            if (t.open) v.todos.push_back({t.id, t.text, t.recommendation, t.decision, t.kind});
        { // #107 your code of conduct
            const TeamCode& code = s->discipline_code();
            v.codeWord = s->discipline_code_word();
            v.codeRead = s->discipline_code_read();
            v.disciplineMode = s->discipline_mode();
            v.codeAnnounced = code.announced;
            for (const auto& [k, row] : code.rows) {
                std::string line = infraction_label(w, k) + ":";
                for (std::size_t i = 0; i < row.cells.size(); ++i) line += (i ? " | " : " ") + code_cell_text(row.cells[i]);
                v.code.push_back(line);
            }
        }
        const auto& log = s->staff_log();
        for (std::size_t i = log.size(); i > 0 && v.staffLog.size() < 12; --i)
            v.staffLog.push_back(date_label(log[i - 1].day).substr(0, 6) + "  " + log[i - 1].text);
        { // #56 / #121 / #122: your team's voices, newest first
            std::vector<std::pair<int, std::string>> vs;
            for (const Post* p : posts_feed(w, me, 12))
                if (const Player* pl = w.player(p->playerId)) vs.push_back({p->day, pl->name() + ": \"" + p->text + "\""});
            for (const FanLine* f : fan_lines(w, me, 12)) vs.push_back({f->day, "Fans (" + f->type + "): \"" + f->text + "\""});
            for (const CommunityEvent* e : community_events(w, me, w.year.season)) vs.push_back({e->day, e->text});
            std::stable_sort(vs.begin(), vs.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (std::size_t i = 0; i < vs.size() && v.voices.size() < 12; ++i) v.voices.push_back(date_label(vs[i].first).substr(0, 6) + "  " + vs[i].second);
            if (const RadioShow* r = latest_radio(w, me))
                for (const auto& c : r->calls) v.radio.push_back(c.second);
            v.socialLine = social_line_label(w, social_line(w, me));
            v.programme = community_programme_choice(w, me);
        }

        { // #118 the news through your filters, the headline spots, the groups; search
            const NewsPrefs& np = s->news_prefs();
            std::map<std::string, std::string> label;
            for (const auto& g : news_groups(w)) {
                v.newsGroups.push_back({g.id, g.label});
                label[g.id] = g.label;
            }
            v.newsGroupsOn.assign(np.groups.begin(), np.groups.end());
            v.newsMuted.assign(np.muted.begin(), np.muted.end());
            v.newsFollowing = np.following;
            for (const NewsRow& r : s->news(60)) v.news.push_back({date_label(r.day).substr(0, 6), r.team, label[r.group], r.headline, r.tier == "headline"});
            for (const NewsRow& r : s->headlines(w.today - 7, 10)) v.headlines.push_back({date_label(r.day).substr(0, 6), r.team, label[r.group], r.headline, true});
            v.searchQuery = searchQuery;
            if (!searchQuery.empty())
                for (const SearchHit& h : s->search(searchQuery)) v.searchResults.push_back(h.group + ": " + h.text);
        }
        { // #101 who you follow
            for (const auto& e : s->follows()) {
                if (e.kind == "team") v.following.push_back(name(e.id));
                else if (const Player* p = w.player(e.id)) v.following.push_back(p->position + " " + p->name() + (p->teamId.empty() ? "" : " (" + p->teamId + ")"));
                else if (const Staff* sf = find_staff(w, e.id)) v.following.push_back(sf->role + " " + sf->name() + (sf->teamId.empty() ? "" : " (" + sf->teamId + ")"));
            }
            v.followShortlists = w.follow.shortlists;
        }
        if (!compareA.empty()) { // #102
            v.compareA = compareA;
            v.compareB = compareB;
            const OJson c = s->compare(compareA, compareB);
            if (c.contains("error")) v.compareError = c.at("error").get<std::string>();
            else
                for (const auto& r : c.at("rows")) {
                    auto str = [](const OJson& x) { return x.is_string() ? x.get<std::string>() : x.dump(); };
                    v.compare.push_back({r.at("section").get<std::string>(), r.at("label").get<std::string>(), str(r.at("a")), str(r.at("b")), r.at("better").get<std::string>()});
                }
        }
        { // #86 the Transaction log as filtered
            TxFilter f;
            f.team = txTeam.empty() ? me : txTeam == "all" ? std::string() : txTeam;
            f.type = txType;
            f.other = txOther;
            f.max = 60;
            for (const TxRow& r : s->transactions(f)) {
                std::string line = date_label(r.day).substr(0, 6) + "  " + r.team + (r.other.empty() ? "" : " / " + r.other) + "  " + r.kind;
                if (const Player* p = r.playerId.empty() ? nullptr : w.player(r.playerId)) line += "  " + p->position + " " + p->name();
                if (!r.line.empty()) line += ": " + r.line;
                if (r.trade && !r.sides.empty()) {
                    for (const auto& sd : r.sides) line += "  [" + sd.team + " (" + holder_name(w, sd.gm) + ") " + (sd.hindsight.empty() ? "-" : sd.hindsight) + (sd.settled ? "" : " running") + "]";
                    if (!r.winner.empty()) line += r.winner == "even" ? "  even" : "  winner " + r.winner;
                }
                v.transactionLog.push_back(line);
            }
            if (!f.team.empty() && !txOther.empty() && (txType.empty() || txType == "trades")) v.tradeSummary = s->trades_summary(f.team, txOther).line;
        }

        // #99 / #16: out of work, the job market
        if (s->out_of_work()) {
            v.outOfWork = true;
            v.teamName.clear();
            v.record.clear();
            for (const auto& t : job_openings(w)) v.jobOpenings.push_back(name(t));
            for (const auto& o : w.seatOffers)
                if (o.state == "open") {
                    char pay[32];
                    std::snprintf(pay, sizeof pay, "$%.1fM", static_cast<double>(o.ask) / 1e6);
                    v.jobOffers.push_back({o.id, name(o.team), name(o.team) + ": " + std::to_string(o.years) + " years, " + pay + " a year (reply by " + date_label(o.deadline) + ")",
                                           o.id == w.you.guaranteeOffer});
                }
            const Json& Q = w.dir.cached("owner/interviews.json").at("questions");
            for (const auto& iv : w.youInterviews) {
                if (iv.done || w.today > iv.deadline) continue;
                FrontInterview fi{iv.id, name(iv.team), date_label(iv.deadline), {}};
                for (const auto& qid : iv.questions)
                    for (const auto& q : Q)
                        if (q.at("id").get<std::string>() == qid) {
                            FrontQuestion fq{qid, q.value("text", qid), {}};
                            for (const auto& r : q.at("replies")) fq.replies.push_back({r.at("id").get<std::string>(), r.value("text", std::string())});
                            fi.questions.push_back(fq);
                        }
                v.jobInterviews.push_back(fi);
            }
            v.jobQuestion = just_hired_question(w);
        }

        // #133: your roster's Training tab facts
        if (chosen)
            for (const Player* p : w.on_team(me, Status::Roster)) {
                const Json t = s->training(p->id);
                if (t.empty()) continue;
                FrontTraining x;
                x.playerId = p->id;
                x.name = p->name();
                x.position = p->position;
                x.option = t.value("option", "");
                x.label = t.value("label", "");
                x.setBy = t.value("setBy", "");
                for (const auto& r : t.value("ratings", Json::array())) x.ratings.push_back(r.get<std::string>());
                x.aimed = t.value("aimed", "");
                x.extra = t.value("extra", "");
                x.line = t.value("line", "");
                if (t.contains("position")) x.position_line = t.at("position").value("line", "");
                const Json& sg = t.at("suggestion");
                x.suggestion = sg.value("option", "");
                x.suggestionRole = sg.value("role", "");
                x.suggestionCoach = sg.value("coach", "");
                x.suggestionReason = sg.value("reason", "");
                const Json& d = t.at("drivers");
                x.snaps = d.value("snaps", 0.0);
                x.age = d.value("age", 0);
                x.development = d.value("development", "");
                for (const auto& o : t.at("offered")) {
                    FrontTrainingOption fo{o.value("id", ""), o.value("label", ""), o.value("area", ""), {}};
                    for (const auto& r : o.at("ratings")) fo.ratings.push_back(r.get<std::string>());
                    x.offered.push_back(std::move(fo));
                }
                v.training.push_back(std::move(x));
            }

        // #128: your roster's offseason plans
        if (chosen) {
            const Json pv = s->offseason_plans();
            v.plansOpen = pv.value("open", false);
            for (const auto& r : pv.at("players")) {
                FrontPlan x;
                x.playerId = r.value("player", "");
                x.name = r.value("name", "");
                x.position = r.value("position", "");
                x.group = r.value("group", "");
                x.weightLb = r.value("weightLb", 0);
                x.option = r.value("option", "");
                x.label = r.value("label", "");
                x.goalLb = r.value("goalLb", 0);
                x.setBy = r.value("setBy", "");
                const Json& sg = r.at("suggestion");
                x.suggestion = sg.value("option", "");
                x.suggestionGoalLb = sg.value("goalLb", 0);
                x.suggestionCoach = sg.value("coach", "");
                x.suggestionReason = sg.value("reason", "");
                for (const auto& o : r.at("offered")) x.offered.push_back({o.value("id", ""), o.value("label", ""), o.value("area", ""), {}});
                for (const auto& g : r.at("weightGoals")) x.weightGoals.push_back({g.value("goalLb", 0), g.value("label", "")});
                x.checkin = r.value("checkin", "");
                if (r.contains("result")) {
                    const Json& rs = r.at("result");
                    x.result = rs.value("result", "");
                    x.weightChange = rs.value("weightChange", 0);
                    for (auto it = rs.at("moved").begin(); it != rs.at("moved").end(); ++it) x.moved.push_back({it.key(), it.value().get<double>()});
                }
                v.plans.push_back(std::move(x));
            }
        }

        // #127: your camp theme and position battles
        if (chosen) {
            const Json c = s->camp_theme();
            FrontCampTheme& x = v.campTheme;
            x.pickOpen = c.value("pickOpen", false);
            x.battlesOpen = c.value("battlesOpen", false);
            x.named = c.value("named", false);
            x.buffsOn = c.value("buffsOn", false);
            x.theme = c.value("theme", "");
            x.label = c.value("label", "");
            x.text = c.value("text", "");
            x.by = c.value("by", "");
            x.pick = c.value("pick", "");
            if (c.contains("suggestion")) {
                const Json& sg = c.at("suggestion");
                x.suggestion = sg.value("theme", "");
                x.suggestionLabel = sg.value("label", "");
                x.suggestionReason = sg.value("reason", "");
            }
            for (const auto& t : c.value("themes", Json::array())) x.themes.push_back({t.value("id", ""), t.value("label", ""), t.value("kind", ""), t.value("text", "")});
            for (const auto& b : c.value("boosts", Json::array())) {
                FrontCampBoost fb{b.value("player", ""), b.value("name", ""), b.value("position", ""), {}};
                for (const auto& r : b.at("ratings")) fb.ratings.push_back({r.value("label", ""), r.value("delta", 0)});
                x.boosts.push_back(std::move(fb));
            }
            for (const auto& b : c.value("battles", Json::array())) {
                FrontBattle fb;
                fb.package = b.value("package", "");
                fb.slot = b.value("slot", "");
                fb.role = b.value("role", "");
                fb.by = b.value("by", "");
                fb.open = b.value("open", false);
                fb.leader = b.value("leader", "");
                fb.read = b.value("read", "");
                fb.winner = b.value("winner", "");
                for (const auto& p : b.at("players")) {
                    fb.playerIds.push_back(p.value("player", ""));
                    fb.names.push_back(p.value("name", ""));
                }
                x.battles.push_back(std::move(fb));
            }
            x.maxBattles = c.value("maxBattles", 6);
            x.report = c.value("report", "");
        }

        // #124: the season in review
        if (chosen) {
            const OJson r = s->season_review(reviewSeason, reviewTeam);
            FrontSeasonReview& x = v.review;
            x.seasons = s->season_reviews();
            if (r.is_object()) {
                x.season = r.value("season", 0);
                x.title = r.value("title", "");
                x.team = r.value("team", "");
                x.yours = r.value("yours", false);
                for (const auto& t : r.at("picker")) x.picker.push_back({t.value("id", ""), t.value("name", ""), ""});
                for (const auto& t : r.at("tabs")) {
                    FrontReviewTab ft{t.value("id", ""), t.value("title", ""), {}};
                    for (const auto& sec : t.at("sections")) {
                        FrontReviewSection fs{sec.value("id", ""), sec.value("title", ""), sec.value("note", ""), {}};
                        for (const auto& c : sec.at("cards")) {
                            FrontReviewCard fc{c.value("title", ""), c.value("blurb", ""), {}};
                            for (const auto& l : c.value("links", OJson::array())) fc.links.push_back({l.value("kind", ""), l.value("id", "")});
                            fs.cards.push_back(std::move(fc));
                        }
                        ft.sections.push_back(std::move(fs));
                    }
                    x.tabs.push_back(std::move(ft));
                }
                for (const auto& n : r.at("notBuilt")) x.notBuilt.push_back(n.get<std::string>());
            }
        }

        v.stepAtStop = stepAtStop;
        if (chosen) {
            v.screens = true;
            v.shell = ui::shell(*s);
            v.home = ui::home_week(*s);
            v.team = ui::team_overview(*s);
            v.staff = ui::staff_overview(*s);
            v.scouting = ui::scouting_overview(*s);
            v.transactions = ui::transactions_overview(*s);
            v.league = ui::league_overview(*s);
            v.business = ui::business_overview(*s);
            if (!pageScreen.empty() && ui::page_built(pageSection, pageScreen)) v.page = ui::page(*s, pageSection, pageScreen, pageArgs);
            if (pageSection == "Home" && pageScreen == "Saves") v.page = ui::saves_page(v.saves, true, default_save_name(), savesDir, pageArgs);
            if (pageSection == "Settings") { // M7: the App tab reads the settings file's values
                v.page = ui::settings_page(s.get(), app, pageScreen, pageArgs);
                v.page.popups = ui::staff_popups(*s);
            }
            v.popups = ui::staff_popups(*s);
            v.pageNote = pageNote;
            v.pageNoteId = pageNoteId;
        }

        if (chosen && (s->stop().kind == StopKind::GameDay || s->stop().kind == StopKind::CheckIn || s->stop().kind == StopKind::DepthChart)) { // the check-in is on game day too
            const GameSession::NextGame ng = s->next_game();
            if (ng.week > 0 && ng.day == w.today) {
                v.canPlay = true;
                if (s->stop().kind == StopKind::DepthChart) v.playHold = s->stop().label; // Play asks first (Rob 2026-12-12)
                v.matchup = matchup(ng);
                v.matchupLine = ng.line; // #126
                v.matchupOpen = ng.lineOpen;
            }
        }
        return v;
    }

    std::string matchup(const GameSession::NextGame& ng) const
    {
        const World& w = s->w();
        const std::string me = s->team();
        const std::string home = ng.home ? me : ng.opponent, away = ng.home ? ng.opponent : me;
        return "Week " + std::to_string(ng.week) + ": " + w.L.team(away).fullName + " at " + w.L.team(home).fullName;
    }
};

Front::Front() : p_(std::make_unique<Impl>()) {}
Front::~Front() = default;

void Front::new_league(const FrontOptions& o)
{
    p_->push("Building the league (players, staff, contracts, the draft class)", [this, o] {
        p_->live = nullptr;
        p_->s.reset();
        p_->chosen = false;
        SessionOptions so;
        so.config = o.config;
        so.seed = o.seed;
        so.fast = o.fast;
        so.threads = o.threads;
        so.rules = o.rules; // M7 setup
        so.leaguePreset = o.leaguePreset;
        so.difficulty = o.difficulty.empty() ? "standard" : o.difficulty;
        so.hints = o.hints;
        so.name = o.name == "You" ? "" : o.name;
        if (!o.dataDir.empty() && !std::filesystem::is_directory(o.dataDir + "/league"))
            throw std::runtime_error("no league data in " + o.dataDir);
        p_->s = o.dataDir.empty() ? std::make_unique<GameSession>(so) : std::make_unique<GameSession>(so, DataDir(o.dataDir));
        if (!o.dataDir.empty()) p_->dataDir = o.dataDir; // a load replays with the same data
        p_->live = p_->s.get();
        if (o.start == "just_hired") { // #99: out of work; the AI plays the season to Black Monday
            const std::string why = p_->s->start_just_hired(o.name);
            if (!why.empty()) throw std::runtime_error(why);
            p_->chosen = true; // your career has begun (the owners pick your club)
        }
    });
}

void Front::choose_team(const std::string& teamId)
{
    p_->push("Setting up your team", [this, teamId] {
        if (!p_->s) throw std::runtime_error("no league yet");
        const std::string why = p_->s->choose_team(teamId);
        if (!why.empty()) throw std::runtime_error(why);
        p_->chosen = true;
    });
}

void Front::advance()
{
    p_->push("Simming to the next stop", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        p_->s->stop_request = false;
        p_->s->advance();
        p_->autosave();
    });
}

void Front::step_day()
{
    p_->push(kStepJob, [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        GameSession& s = *p_->s;
        World& w = s.w();
        const int before = w.today;
        if (p_->stepFrom < 0) p_->stepFrom = before;
        p_->stepAtStop = true; // until this day is done
        // one day of Continue: a daily hook asks it to return at the day's end (the same path as Stop, which a save replays)
        w.dailyHooks.push_back({"front-step", [&s](World&) { s.stop_request = true; }});
        struct Unhook {
            World& w;
            ~Unhook()
            {
                auto& h = w.dailyHooks;
                h.erase(std::remove_if(h.begin(), h.end(), [](const auto& x) { return x.first == "front-step"; }), h.end());
            }
        } unhook{w};
        s.stop_request = false;
        const Stop st = s.advance();
        p_->stepAtStop = !(st.kind == StopKind::None && w.today > before);
        const int n = w.today - p_->stepFrom;
        const std::string line = std::to_string(n) + (n == 1 ? " day: " : " days: ") + date_label(p_->stepFrom) + " to " + date_label(w.today);
        if (s.last_sim.empty()) s.last_sim.push_back(line);
        else s.last_sim.front() = line;
        if (p_->stepAtStop) {
            p_->stepFrom = -1;
            p_->autosave();
        }
    });
}

void Front::go_to_game_day()
{
    p_->push("To game day", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        const GameSession::NextGame ng = p_->s->next_game();
        if (ng.week == 0) throw std::runtime_error("no game on the schedule");
        p_->s->stop_request = false;
        p_->s->fast_forward(ng.day, false);
        p_->autosave();
    });
}

void Front::sim_game()
{
    p_->push("Simming the game", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        const GameSession::NextGame ng = p_->s->next_game();
        if (ng.week == 0) throw std::runtime_error("no game on the schedule");
        p_->s->stop_request = false;
        p_->s->fast_forward(ng.day + 1, false);
        p_->autosave();
    });
}

void Front::play_game(bool handChartToHeadCoach)
{
    p_->push("Game day: getting your game ready", [this, handChartToHeadCoach] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        GameSession& s = *p_->s;
        // your chart's empty starting spots: Play asked first; "the head coach covers it" fills them for this game only
        // (the staff pop-up's one-time fix; the chart stays yours)
        if (s.stop().kind == StopKind::DepthChart) {
            if (!handChartToHeadCoach) throw std::runtime_error(s.stop().label);
            s.depth_cover_once();
        }
        if (s.stop().kind == StopKind::StaffMove || s.stop().kind == StopKind::CheckIn) throw std::runtime_error(s.stop().label);
        const GameSession::NextGame ng = s.next_game();
        if (s.stop().kind != StopKind::GameDay || ng.week == 0 || ng.day != s.w().today) throw std::runtime_error("no game of yours today");
        const std::string me = s.team(), title = p_->matchup(ng);
        SimEngine& e = s.engine();
        e.mine = [me](const GameRequest& r) { return r.home == me || r.away == me; };
        e.human = [this, me, title, &s](const SimMatch& m) {
            // The booth's snapshot (#110), taken here on the worker that owns the World; what it says comes back after.
            auto said = std::make_shared<std::vector<std::string>>();
            fcall::BoothInfo booth = booth_snapshot(s.w(), m, &s.engine(), said);
            const GameLine* gl = game_line(s.w(), m.request.id); // #126: the closing line (set before kick-off)
            // The stands (stadium plan): the business model's gate for this game, on a ground that has one.
            double fill = -1;
            if (business_layer(s.w()) != "off" && (!m.request.neutral)) fill = home_game_quote(s.w(), m.request.home, m.request.away, m.request.playoff).fill;
            SimBoxScore box = p_->hand_over(m, me, title, std::move(booth), gl ? line_text(s.w(), *gl) : std::string(), odds_vig(s.w()), said, fill);
            apply_booth_said(s.w(), *said);
            return box;
        };
        struct Unhook {
            SimEngine& e;
            ~Unhook()
            {
                e.mine = nullptr;
                e.human = nullptr;
            }
        } unhook{e};
        s.stop_request = false;
        s.advance();
    });
}

void Front::watch_game()
{
    p_->push("Game day: your game", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        GameSession& s = *p_->s;
        const GameSession::NextGame ng = s.next_game();
        if (ng.week == 0) throw std::runtime_error("no game on the schedule");
        if (ng.day != s.w().today || (s.stop().kind != StopKind::GameDay && s.stop().kind != StopKind::CheckIn)) {
            s.stop_request = false;
            s.fast_forward(ng.day, false); // to game day first (its holds still hold)
        }
        // held (your chart's holes, your 48, a staff pop-up): nothing to watch until it's settled
        if (s.w().today != ng.day) throw std::runtime_error(s.stop().label);
        if (s.stop().kind == StopKind::DepthChart || s.stop().kind == StopKind::CheckIn || s.stop().kind == StopKind::StaffMove) throw std::runtime_error(s.stop().label);
        if (!p_->boothRules) {
            try {
                p_->boothRules = std::make_unique<fcall::RuleSet>(p_->dataDir.empty() ? fcall::load_rules() : fcall::load_rules(p_->dataDir + "/commentary"));
            } catch (...) {
                p_->boothRules.reset(); // no booth: the replay has no lines
            }
        }
        const std::string me = s.team(), title = p_->matchup(ng);
        SimEngine& e = s.engine();
        e.mine = [me](const GameRequest& r) { return r.home == me || r.away == me; };
        e.human = [this, me, title, &s](const SimMatch& m) {
            auto said = std::make_shared<std::vector<std::string>>();
            fcall::BoothInfo booth = booth_snapshot(s.w(), m, &s.engine(), said);
            const GameLine* gl = game_line(s.w(), m.request.id);
            fsim::Game game(m.setup);
            SimGameTracker t(game);
            sim_rest_of_game(game, t);
            SimBoxScore box = finish_sim_match(m, game, t);
            auto rp = std::make_shared<GameReplay>(build_replay(s.w(), m, game, box, p_->boothRules.get(), std::move(booth)));
            rp->title = title;
            rp->you = m.request.home == me ? 0 : 1;
            rp->line = gl ? line_text(s.w(), *gl) : std::string();
            s.record_played(box, *said);
            apply_booth_said(s.w(), *said);
            {
                std::lock_guard<std::mutex> g(p_->m);
                p_->replay = std::move(rp);
                ++p_->replayId;
            }
            return box;
        };
        struct Unhook {
            SimEngine& e;
            ~Unhook()
            {
                e.mine = nullptr;
                e.human = nullptr;
            }
        } unhook{e};
        s.stop_request = false;
        s.fast_forward(ng.day + 1, false);
    });
}

std::shared_ptr<const FrontMatch> Front::take_match()
{
    std::lock_guard<std::mutex> g(p_->m);
    if (!p_->match || p_->matchTaken) return nullptr;
    p_->matchTaken = true;
    return p_->match;
}

void Front::finish_match(const fsim::Game& game, const SimGameTracker& tracker)
{
    {
        std::lock_guard<std::mutex> g(p_->m);
        if (!p_->matchSim || p_->matchDone || p_->matchCancel) return;
        if (!game.over()) {
            p_->view.error = "the match isn't over";
            ++p_->view.version;
            return;
        }
        try {
            p_->matchBox = finish_sim_match(*p_->matchSim, game, tracker);
            p_->matchDone = true;
        } catch (...) {
            p_->matchCancel = true; // no box: the sim plays it
        }
    }
    p_->cv.notify_all();
}

void Front::cancel_match()
{
    {
        std::lock_guard<std::mutex> g(p_->m);
        if (!p_->matchSim || p_->matchDone) return;
        p_->matchCancel = true;
    }
    p_->cv.notify_all();
}

void Front::open_page(const std::string& section, const std::string& screen, const ui::PageArgs& args)
{
    p_->push("Opening " + screen, [this, section, screen, args] {
        p_->pageSection = section;
        p_->pageScreen = screen;
        p_->pageArgs = args;
    });
}

void Front::page_act(const std::string& action)
{
    p_->push("Working on it", [this, action] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        const auto tab = action.find('\t');
        const std::string verb = action.substr(0, tab), rest = tab == std::string::npos ? "" : action.substr(tab + 1);
        if (verb == "save") return p_->save_to(rest);
        if (verb == "load") return p_->load_from(rest);
        if (verb == "rename" || verb == "delete") { // M7 (7c): the saves page's own commands
            const auto t2 = rest.find('\t');
            const std::string path = rest.substr(0, t2), name = t2 == std::string::npos ? "" : rest.substr(t2 + 1);
            const std::string why = verb == "rename" ? ui::save_rename(path, name) : ui::save_delete(path);
            if (!why.empty()) throw std::runtime_error(why);
            p_->pageArgs.erase("confirm");
            p_->pageArgs.erase("rename");
            p_->pageNote = verb == "rename" ? "Renamed to " + name : "Deleted";
            ++p_->pageNoteId;
            return;
        }
        if (verb == "app") { // M7: an App setting, then the file
            const auto t2 = rest.find('\t');
            const std::string why = apply_app_setting(p_->app, rest.substr(0, t2), t2 == std::string::npos ? "" : rest.substr(t2 + 1));
            if (!why.empty()) throw std::runtime_error(why);
            if (!p_->settingsFile.empty())
                if (const std::string e = save_app_settings(p_->settingsFile, p_->app); !e.empty()) throw std::runtime_error("Settings not saved: " + e);
            p_->pageNote = "Settings saved";
            ++p_->pageNoteId;
            return;
        }
        p_->pageNote = ui::page_act(*p_->s, p_->pageSection, p_->pageScreen, action);
        ++p_->pageNoteId;
    });
}

void Front::todo_accept(int id)
{
    p_->push("Acting on the to-do", [this, id] {
        if (!p_->s) return;
        const std::string why = p_->s->todo_accept(id);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::todo_delegate(int id)
{
    p_->push("Handing it to the staff", [this, id] {
        if (!p_->s) return;
        const std::string why = p_->s->todo_delegate(id);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::set_saves_dir(const std::string& dir, const std::string& dataDir)
{
    p_->push("Reading your saves", [this, dir, dataDir] {
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        p_->savesDir = dir;
        p_->dataDir = dataDir;
    });
}

void Front::set_settings_file(const std::string& path)
{
    p_->push("Reading your settings", [this, path] {
        p_->settingsFile = path;
        p_->app = load_app_settings(path);
    });
}

void Front::save(const std::string& name)
{
    p_->push("Saving", [this, name] { p_->save_to(name); });
}

void Front::load_game(const std::string& path)
{
    p_->push("Loading", [this, path] { p_->load_from(path); });
}

void Front::set_social_line(const std::string& line)
{
    p_->push("Setting the social media line", [this, line] {
        if (!p_->s) return;
        const std::string why = p_->s->set_social_line(line);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::discipline_answer(int id, const std::string& choice, long long fine, int quarters, int games, const std::string& reason)
{
    p_->push("Deciding the case", [this, id, choice, fine, quarters, games, reason] {
        if (!p_->s) return;
        const std::string why = p_->s->discipline_answer(id, choice, fine, quarters, games, reason);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::set_community_programme(const std::string& choice)
{
    p_->push("Setting the community programme", [this, choice] {
        if (!p_->s) return;
        const std::string why = p_->s->set_community_programme(choice);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::follow(const std::string& id)
{
    p_->push("Following", [this, id] {
        if (!p_->s) return;
        const std::string why = p_->s->follow(id);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::unfollow(const std::string& id)
{
    p_->push("Unfollowing", [this, id] {
        if (!p_->s) return;
        const std::string why = p_->s->unfollow(id);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::follow_shortlists(bool on)
{
    p_->push("Setting the shortlist alerts", [this, on] {
        if (p_->s) p_->s->follow_shortlists(on);
    });
}

void Front::news_filter(const std::vector<std::string>& groups, bool following, const std::string& team)
{
    p_->push("Filtering the news", [this, groups, following, team] {
        if (!p_->s) return;
        NewsPrefs np = p_->s->news_prefs();
        np.groups = std::set<std::string>(groups.begin(), groups.end());
        np.following = following;
        np.team = team;
        const std::string why = p_->s->set_news_filters(np);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::news_reset()
{
    p_->push("Showing all the news", [this] {
        if (p_->s) p_->s->reset_news();
    });
}

void Front::news_mute(const std::vector<std::string>& groups)
{
    p_->push("Setting the headline muting", [this, groups] {
        if (!p_->s) return;
        const std::string why = p_->s->mute_headlines(groups);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::search(const std::string& query)
{
    p_->push("Searching", [this, query] { p_->searchQuery = query; });
}

void Front::compare(const std::string& a, const std::string& b)
{
    p_->push("Comparing", [this, a, b] {
        p_->compareA = a;
        p_->compareB = b;
    });
}

void Front::transactions(const std::string& team, const std::string& type, const std::string& other)
{
    p_->push("Filtering the transactions", [this, team, type, other] {
        p_->txTeam = team;
        p_->txType = type;
        p_->txOther = other;
    });
}

void Front::job_interest(const std::string& teamId)
{
    p_->push("Asking about the job", [this, teamId] {
        if (!p_->s) return;
        const std::string why = p_->s->job_interest(teamId);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::job_answer(int interviewId, const std::vector<std::pair<std::string, std::string>>& answers)
{
    p_->push("Answering the owner", [this, interviewId, answers] {
        if (!p_->s) return;
        const std::string why = p_->s->job_answer_interview(interviewId, std::map<std::string, std::string>(answers.begin(), answers.end()));
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::job_accept(int offerId)
{
    p_->push("Taking the job", [this, offerId] {
        if (!p_->s) return;
        const std::string why = p_->s->job_accept(offerId);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::job_decline(int offerId)
{
    p_->push("Turning down the job", [this, offerId] {
        if (!p_->s) return;
        const std::string why = p_->s->job_decline(offerId);
        if (!why.empty()) throw std::runtime_error(why); // the last offer: the view's jobQuestion asks first
    });
}

void Front::job_sit_out(bool out)
{
    p_->push(out ? "Sitting the season out" : "Back on the market", [this, out] {
        if (!p_->s) return;
        const std::string why = p_->s->job_sit_out(out);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::bundle_answer(int id, bool accept)
{
    p_->push(accept ? "Taking the package" : "Turning the package down", [this, id, accept] {
        if (!p_->s) return;
        const std::string why = p_->s->bundle_answer(id, accept);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::discipline_mode(const std::string& mode)
{
    p_->push("Setting how discipline cards are handled", [this, mode] {
        if (!p_->s) return;
        const std::string why = p_->s->delegate_discipline(mode);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::set_training(const std::string& playerId, const std::string& option, const std::string& role)
{
    p_->push("Setting individual training", [this, playerId, option, role] {
        if (!p_->s) return;
        const std::string why = p_->s->set_training(playerId, option, role);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::apply_training(const std::string& group, const std::string& option)
{
    p_->push("Setting individual training", [this, group, option] {
        if (!p_->s) return;
        const std::string why = p_->s->apply_training(group, option);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::set_offseason_plan(const std::string& playerId, const std::string& option, int goalLb)
{
    p_->push("Setting an offseason plan", [this, playerId, option, goalLb] {
        if (!p_->s) return;
        const std::string why = p_->s->set_offseason_plan(playerId, option, goalLb);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::apply_offseason_plan(const std::string& group, const std::string& option, int goalLb)
{
    p_->push("Setting offseason plans", [this, group, option, goalLb] {
        if (!p_->s) return;
        const std::string why = p_->s->apply_offseason_plan(group, option, goalLb);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::offseason_plan_talk(const std::string& playerId, const std::string& approach)
{
    p_->push("A word on his offseason plan", [this, playerId, approach] {
        if (!p_->s) return;
        if (p_->s->offseason_plan_talk(playerId, approach).empty()) throw std::runtime_error("no running offseason plan to talk about");
    });
}

void Front::set_camp_theme(const std::string& themeId)
{
    p_->push("Picking the camp theme", [this, themeId] {
        if (!p_->s) return;
        const std::string why = p_->s->set_camp_theme(themeId);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::name_battle(const std::string& package, const std::string& slot, const std::vector<std::string>& playerIds)
{
    p_->push("Naming a position battle", [this, package, slot, playerIds] {
        if (!p_->s) return;
        const std::string why = p_->s->name_battle(package, slot, playerIds);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::season_review(int season, const std::string& teamId)
{
    p_->push("Opening the season in review", [this, season, teamId] {
        p_->reviewSeason = season;
        p_->reviewTeam = teamId;
    });
}

void Front::drop_battle(const std::string& package, const std::string& slot)
{
    p_->push("Dropping a position battle", [this, package, slot] {
        if (!p_->s) return;
        const std::string why = p_->s->drop_battle(package, slot);
        if (!why.empty()) throw std::runtime_error(why);
    });
}

void Front::stop()
{
    // stop_request is atomic: safe to set from the caller's thread while the worker sims
    if (GameSession* x = p_->live.load()) x->stop_request = true;
}

FrontView Front::snapshot() const
{
    std::lock_guard<std::mutex> g(p_->m);
    return p_->view;
}

int Front::version() const
{
    std::lock_guard<std::mutex> g(p_->m);
    return p_->view.version;
}

std::vector<FrontLeagueChoice> league_choices(const std::string& dataDir, std::string& error)
{
    std::vector<FrontLeagueChoice> out;
    error.clear();
    try {
        const DataDir dir = dataDir.empty() ? DataDir() : DataDir(dataDir);
        for (const std::string& id : league_configs(dir)) {
            try {
                const League L = load_league(dir, id);
                FrontLeagueChoice c;
                c.id = id;
                c.name = L.configName;
                c.description = L.configDescription;
                c.conferences = static_cast<int>(L.conferences.size());
                c.divisions = static_cast<int>(L.divisions.size());
                c.games = L.rules.leagueAndCap.seasonGames;
                c.playoffTeams = L.rules.leagueAndCap.playoffTeams;
                c.deadlineWeek = L.rules.leagueAndCap.tradeDeadlineWeek;
                bool europe = false, america = false;
                for (const City& ct : L.cities) (ct.region == "europe" ? europe : america) = true;
                c.reach = europe && america ? "North America and Europe" : europe ? "Europe" : "North America";
                for (const Division& d : L.divisions) c.divisionNames.push_back(L.conference(d.conferenceId).name + " · " + d.name);
                for (const Team& t : L.teams) {
                    FrontTeam f;
                    f.id = t.id;
                    f.name = t.fullName.empty() ? t.city + " " + t.name : t.fullName;
                    f.division = L.division(t.divisionId).name;
                    f.conference = L.conference(t.conferenceId).name;
                    f.primary = t.primary;
                    f.secondary = t.secondary;
                    f.logo = logo_key(t.logo, t.primary, t.secondary);
                    f.logoConcept = t.logoConcept;
                    f.identity = t.identity;
                    f.stadium = t.stadium.name;
                    f.surface = t.stadium.surface;
                    f.roof = t.stadium.roof;
                    f.capacity = t.stadium.capacity;
                    f.founded = t.founded;
                    if (L.team_index(t.rivalId) >= 0) f.rival = L.team(t.rivalId).fullName;
                    const City& ct = L.city(t.cityId);
                    f.market = ct.market == "L" ? "large" : ct.market == "S" ? "small" : "mid-size";
                    f.cold = ct.cold;
                    f.city = ct.name;
                    f.country = ct.country;
                    c.teams.push_back(std::move(f));
                }
                out.push_back(std::move(c));
            } catch (const std::exception& e) {
                error += (error.empty() ? "" : "; ") + id + ": " + e.what();
            }
        }
    } catch (const std::exception& e) {
        error += (error.empty() ? "" : "; ") + std::string(e.what());
    } catch (...) {
        error += "unknown failure reading the leagues";
    }
    std::stable_sort(out.begin(), out.end(), [](const FrontLeagueChoice& a, const FrontLeagueChoice& b) { return a.teams.size() > b.teams.size(); });
    return out;
}

std::string front_live_moneyline(double homeWinProb, double vig)
{
    const LiveOdds o = live_moneyline(homeWinProb, vig); // #126
    return o.text;
}

} // namespace fmgmt
