// The front (front.h): a worker thread owns the GameSession; callers queue commands and read snapshots.
#include "footballmgmt/front.h"
#include "footballmgmt/booth_feed.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/league.h"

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
    int loads = 0;                           // leagues loaded
    mutable std::map<std::string, std::pair<std::filesystem::file_time_type, SaveInfo>> peeks; // a save read once until it changes
    mutable std::mutex m;               // guards view, jobs, quit
    std::condition_variable cv;
    std::deque<std::pair<std::string, std::function<void()>>> jobs; // (what it's doing, the job)
    FrontView view;
    bool quit = false;
    std::atomic<bool> closing{false};   // the front is going: a running load gives up
    std::thread worker;
    // the match out in the engine (guarded by m)
    std::shared_ptr<FrontMatch> match;   // waiting for take_match
    const SimMatch* matchSim = nullptr;  // the engine's match while one is out
    bool matchTaken = false, matchDone = false, matchCancel = false;
    SimBoxScore matchBox;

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
    SimBoxScore hand_over(const SimMatch& sm, const std::string& me, const std::string& title, fcall::BoothInfo booth = {})
    {
        auto fm = std::make_shared<FrontMatch>();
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
            if (e.is_regular_file(ec) && e.path().extension() == ".json") files.push_back({e.last_write_time(ec), e.path()});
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
        const std::string err = s->save(savesDir + "/" + clean + ".json");
        if (!err.empty()) throw std::runtime_error("Save failed: " + err);
        pageNote = "Saved: " + clean + " (" + date_label(s->w().today) + ")";
        ++pageNoteId;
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
        for (const auto& t : w.L.teams) v.teams.push_back({t.id, name(t.id), divName(t.divisionId)});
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
            if (g.week == lastWeek && lastWeek > 0)
                v.scores.push_back({name(g.home), name(g.away), g.homeScore, g.awayScore, g.week, g.home == me || g.away == me});

        for (const auto& t : s->todos())
            if (t.open) v.todos.push_back({t.id, t.text, t.recommendation, t.decision, t.kind});
        const auto& log = s->staff_log();
        for (std::size_t i = log.size(); i > 0 && v.staffLog.size() < 12; --i)
            v.staffLog.push_back(date_label(log[i - 1].day).substr(0, 6) + "  " + log[i - 1].text);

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
            if (pageSection == "Home" && pageScreen == "Saves") v.page = ui::saves_page(v.saves, true, default_save_name(), savesDir);
            v.pageNote = pageNote;
            v.pageNoteId = pageNoteId;
        }

        if (chosen && (s->stop().kind == StopKind::GameDay || s->stop().kind == StopKind::CheckIn)) { // the check-in is on game day too
            const GameSession::NextGame ng = s->next_game();
            if (ng.week > 0 && ng.day == w.today) {
                v.canPlay = true;
                v.matchup = matchup(ng);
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
        if (!o.dataDir.empty()) p_->dataDir = o.dataDir; // a load replays with the same data
        p_->live = p_->s.get();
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
        if (p_->stepAtStop) p_->stepFrom = -1;
    });
}

void Front::go_to_game_day()
{
    p_->push("To game day", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        const GameSession::NextGame ng = p_->s->next_game();
        if (ng.week == 0) throw std::runtime_error("no game on the schedule");
        p_->s->stop_request = false;
        p_->s->fast_forward(ng.day);
    });
}

void Front::sim_game()
{
    p_->push("Simming the game", [this] {
        if (!p_->s || !p_->chosen) throw std::runtime_error("pick your team first");
        const GameSession::NextGame ng = p_->s->next_game();
        if (ng.week == 0) throw std::runtime_error("no game on the schedule");
        p_->s->stop_request = false;
        p_->s->fast_forward(ng.day + 1);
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
            SimBoxScore box = p_->hand_over(m, me, title, std::move(booth));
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

void Front::save(const std::string& name)
{
    p_->push("Saving", [this, name] { p_->save_to(name); });
}

void Front::load_game(const std::string& path)
{
    p_->push("Loading", [this, path] { p_->load_from(path); });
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

} // namespace fmgmt
