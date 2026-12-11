// The front (front.h): a worker thread owns the GameSession; callers queue commands and read snapshots.
#include "footballmgmt/front.h"
#include "footballmgmt/booth_feed.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <map>
#include <set>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <mutex>
#include <stdexcept>
#include <thread>

#include "footballmgmt/dates.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

struct Front::Impl {
    std::unique_ptr<GameSession> s;
    std::atomic<GameSession*> live{nullptr}; // for stop() from the caller's thread
    bool chosen = false;                     // you picked your team (worker thread only)
    mutable std::mutex m;               // guards view, jobs, quit
    std::condition_variable cv;
    std::deque<std::pair<std::string, std::function<void()>>> jobs; // (what it's doing, the job)
    FrontView view;
    bool quit = false;
    std::thread worker;
    // the match out in the engine (guarded by m)
    std::shared_ptr<FrontMatch> match;   // waiting for take_match
    const SimMatch* matchSim = nullptr;  // the engine's match while one is out
    bool matchTaken = false, matchDone = false, matchCancel = false;
    SimBoxScore matchBox;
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
        if (GameSession* x = live.load()) x->stop_request = true;
        cv.notify_all();
        if (worker.joinable()) worker.join();
    }

    // SimEngine::human, on the worker thread inside a Continue: hand the match out and wait for the engine.
    SimBoxScore hand_over(const SimMatch& sm, const std::string& me, const std::string& title, fcall::BoothInfo booth = {}, std::string line = {}, double vig = 0)
    {
        auto fm = std::make_shared<FrontMatch>();
        fm->line = std::move(line); // #126
        fm->linesOn = !fm->line.empty();
        fm->vig = vig;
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
            // cancelled (or closing): the sim plays it from the kickoff, full mode as built
            fsim::Game game(sm.setup);
            SimGameTracker t(game);
            sim_rest_of_game(game, t);
            box = finish_sim_match(sm, game, t);
        }
        if (s) s->record_played(box); // a save keeps the game as played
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
            view = std::move(next);
        }
    }

    // Everything the UI shows, read on the worker thread (the only thread that touches the World).
    FrontView build() const
    {
        FrontView v;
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
        for (const auto& t : w.L.teams) v.teams.push_back({t.id, name(t.id), divName(t.divisionId)});
        const std::string me = s->team();
        v.chosen = chosen;
        v.date = date_label(w.today);
        v.teamName = name(me);
        v.stopLabel = s->stop().label;
        v.stopHard = s->stop().hard;
        v.nextStop = s->next_stop_line();
        v.held = s->stop().kind == StopKind::DepthChart && s->stop().day == s->w().today;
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
                v.transactions.push_back(line);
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

        if (chosen && s->stop().kind == StopKind::GameDay) {
            const GameSession::NextGame ng = s->next_game();
            if (ng.week > 0 && ng.day == w.today) {
                v.canPlay = true;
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
        if (!o.dataDir.empty() && !std::filesystem::is_directory(o.dataDir + "/league"))
            throw std::runtime_error("no league data in " + o.dataDir);
        p_->s = o.dataDir.empty() ? std::make_unique<GameSession>(so) : std::make_unique<GameSession>(so, DataDir(o.dataDir));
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
    });
}

void Front::play_game()
{
    p_->push("Game day: getting your game ready", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        GameSession& s = *p_->s;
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
            SimBoxScore box = p_->hand_over(m, me, title, std::move(booth), gl ? line_text(s.w(), *gl) : std::string(), odds_vig(s.w()));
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

void Front::set_social_line(const std::string& line)
{
    p_->push("Setting the social media line", [this, line] {
        if (!p_->s) return;
        const std::string why = p_->s->set_social_line(line);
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

std::string front_live_moneyline(double homeWinProb, double vig)
{
    const LiveOdds o = live_moneyline(homeWinProb, vig); // #126
    return o.text;
}

} // namespace fmgmt
