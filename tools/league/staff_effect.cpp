// #20 R3 staff-effect test (Rob 2026-12-11): one team's coach held at a level (5 = poor, 15 = elite) on his role's key
// ratings, the same league and seed otherwise, over several league years. One run prints one JSON line per league
// year; tools/staff_effect.py pairs the 5 and 15 runs by seed, judges them against the targets
// (docs/design/proposals/20-enhanced-soak.md R3) and writes docs/tuning-staffeffect.txt.
#include "staff_effect.h"

#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/world.h"

namespace {

using namespace fmgmt;

// The roles each test row holds at the level (every holder of the role on the test team), on the role's primary ratings.
const std::map<std::string, std::vector<std::string>>& row_roles()
{
    static const std::map<std::string, std::vector<std::string>> m{
        {"hc", {"Head coach"}},
        {"oc", {"Offensive coordinator"}},
        {"dc", {"Defensive coordinator"}},
        {"pos", {"Position coach"}},
        {"med", {"Team doctor", "Head athletic trainer", "Physio", "Strength and conditioning coach"}},
        {"st", {"Special teams coordinator"}},
        {"scout", {"Director of player personnel", "College scout"}},
    };
    return m;
}

void pin(World& w, const std::string& team, const std::vector<std::string>& roles, int level)
{
    for (auto& s : w.st.staff) {
        if (s.teamId != team) continue;
        bool hit = false;
        for (const auto& r : roles) hit = hit || s.role == r;
        if (!hit) continue;
        for (const auto& alts : w.sd.role(s.role).primary) {
            if (alts.size() != 1) continue; // "offence|defence": the side's knowledge, not a held rating
            const auto i = static_cast<std::size_t>(alts.front());
            if (i < s.ratings.size()) s.ratings[i] = level;
            if (i < s.exact.size()) s.exact[i] = level;
        }
    }
}

} // namespace

int run_staff_effect(const fmgmt::DataDir& dir, const std::string& config, std::uint64_t seed, const std::string& row,
                     int level, int years, bool sim)
{
    const auto it = row_roles().find(row);
    if (it == row_roles().end()) {
        std::fprintf(stderr, "--staff-effect: row must be hc, oc, dc, pos, med, st or scout\n");
        return 2;
    }
    Franchise fr(dir, LeagueGenOptions{config, seed});
    World& w = fr.w();
    // the real game (fast mode, one thread: tools/staff_effect.py runs many leagues at once); the placeholder score
    // reads team strength only, so a coach's game-day ratings never reach it
    SimEngine engine;
    engine.threads = 1;
    if (sim) engine.install(w);
    const std::string team = w.L.teams.front().id;
    pin(w, team, it->second, level);

    std::map<std::string, int> youngStart;   // young players (24 and under) at the league year's start -> overall
    std::set<std::string> rookiesSeen;       // drafted rookies already counted
    int injDays = 0;
    double rookiePot = 0;
    int rookieN = 0;
    auto snapshot_young = [&]() {
        youngStart.clear();
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->age <= 24 && p->group != "ST") youngStart[p->id] = p->overall;
    };
    snapshot_young();
    const int first = w.year.season;
    int season = first;
    bool scored = false;
    while (w.year.season < first + years) {
        fr.advance_day();
        pin(w, team, it->second, level); // a new hire in the role is held at the level too
        const auto& wg = w.year.weekGames;
        if (!wg.empty() && w.today >= wg.front() && w.today <= wg.back()) {
            for (const Player* p : w.on_team(team, Status::Roster)) {
                const auto f = w.files.find(p->id);
                if (f != w.files.end() && f->second.injuryGames > 0) ++injDays;
            }
            if (w.today == wg.front()) // the drafted rookies who made the roster this year (truth: potential overall)
                for (const Player* p : w.on_team(team, Status::Roster))
                    if (p->yearsPro == 0 && p->bg.draftAge > 0 && p->draftYear == w.year.season && rookiesSeen.insert(p->id).second) {
                        rookiePot += p->overallPotential;
                        ++rookieN;
                    }
        }
        if (w.season.complete && !scored) {
            scored = true;
            int wins = 0, games = 0, pf = 0, pa = 0;
            double ties = 0;
            for (const auto& g : w.season.results) {
                if (g.home != team && g.away != team) continue;
                const bool home = g.home == team;
                const int us = home ? g.homeScore : g.awayScore, them = home ? g.awayScore : g.homeScore;
                ++games;
                pf += us;
                pa += them;
                if (us > them) ++wins;
                else if (us == them) ties += 0.5;
            }
            // young players' growth: this league year's start to now (the season's end), those still in the league
            double grow = 0;
            int growN = 0;
            for (const auto& [id, ov] : youngStart)
                for (const auto& p : w.st.players)
                    if (p.id == id) { grow += p.overall - ov; ++growN; break; }
            std::printf("{\"row\": \"%s\", \"level\": %d, \"seed\": %llu, \"year\": %d, \"games\": %d, \"wins\": %.1f, "
                        "\"pf\": %d, \"pa\": %d, \"injDays\": %d, \"youngGrowth\": %.3f, \"youngN\": %d, \"rookiePot\": %.3f, "
                        "\"rookieN\": %d}\n",
                        row.c_str(), level, static_cast<unsigned long long>(seed), season - first + 1, games, wins + ties, pf, pa,
                        injDays, growN ? grow / growN : 0.0, growN, rookieN ? rookiePot / rookieN : 0.0, rookieN);
            std::fflush(stdout);
            injDays = 0;
            rookiePot = 0;
            rookieN = 0;
        }
        if (w.year.season != season) { // a new league year
            season = w.year.season;
            scored = false;
            snapshot_young();
        }
    }
    return 0;
}
