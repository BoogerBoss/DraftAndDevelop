// The front (front.h): a worker thread owns the GameSession; callers queue commands and read snapshots.
#include "footballmgmt/front.h"
#include "footballmgmt/booth_feed.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <mutex>
#include <stdexcept>
#include <thread>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"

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
            if (g.week == lastWeek && lastWeek > 0)
                v.scores.push_back({name(g.home), name(g.away), g.homeScore, g.awayScore, g.week, g.home == me || g.away == me});

        for (const auto& t : s->todos())
            if (t.open) v.todos.push_back({t.id, t.text, t.recommendation, t.decision, t.kind});
        const auto& log = s->staff_log();
        for (std::size_t i = log.size(); i > 0 && v.staffLog.size() < 12; --i)
            v.staffLog.push_back(date_label(log[i - 1].day).substr(0, 6) + "  " + log[i - 1].text);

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

        if (chosen && s->stop().kind == StopKind::GameDay) {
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

} // namespace fmgmt
