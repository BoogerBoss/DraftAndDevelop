// The front (front.h): a worker thread owns the GameSession; callers queue commands and read snapshots.
#include "footballmgmt/front.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <exception>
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
            if (t.open) v.todos.push_back({t.id, t.text, t.recommendation, t.decision});
        const auto& log = s->staff_log();
        for (std::size_t i = log.size(); i > 0 && v.staffLog.size() < 12; --i)
            v.staffLog.push_back(date_label(log[i - 1].day).substr(0, 6) + "  " + log[i - 1].text);
        return v;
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
        p_->s = std::make_unique<GameSession>(so);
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
