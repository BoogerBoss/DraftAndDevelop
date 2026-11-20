#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/scouting.h"

using namespace fmgmt;

namespace {

struct Fx {
    DataDir dir;
    PlayerDefs pd = load_player_defs(dir);
    GeneratorData gen = load_generator_data(dir, pd);
    FogSettings fog = load_fog_settings(dir, pd);
    StaffDefs sd = load_staff_defs(dir);
    LeagueState st;
    std::vector<BoardEntry> pub;
    std::vector<ScoutAssignment> assign;
    Fx()
    {
        st = generate_league(dir, {"default-32", 2027}, pd, gen);
        add_staff(st, sd, pd, gen, fog);
        pub = public_board(fog, pd, st.draft_class(), st.seed);
        assign = make_assignments(st, sd, pub, st.seed);
    }
    ScoutingInputs inputs() const { return {&st, &sd, &fog, &pd, &gen, &assign, &pub, 60}; }
};
const Fx& fx()
{
    static const Fx f;
    return f;
}

// mean |director rank - true-value rank| over the class: lower = the board reads the truth better
double board_error(const std::vector<BoardEntry>& board, const LeagueState& st, const PlayerDefs& pd)
{
    std::vector<std::pair<double, std::string>> truth;
    for (const Player* p : st.draft_class()) truth.push_back({draft_value(pd, p->group, p->overall, p->potential(pd)), p->id});
    std::sort(truth.begin(), truth.end(), std::greater<>());
    std::map<std::string, int> tr;
    for (std::size_t i = 0; i < truth.size(); ++i) tr[truth[i].second] = static_cast<int>(i) + 1;
    double e = 0;
    for (const auto& b : board) e += std::abs(b.rank - tr[b.playerId]);
    return e / static_cast<double>(board.size());
}

} // namespace

TEST_CASE("staff: 24 shared ratings and the P9b role map load")
{
    const auto& f = fx();
    CHECK(f.sd.ratings.size() == 24);
    for (const char* r : {"General manager", "Assistant GM", "Director of player personnel", "College scout", "Pro scout", "Head coach",
                          "Offensive coordinator", "Defensive coordinator", "Special teams coordinator", "Position coach", "Quality control coach",
                          "Team doctor", "Head athletic trainer", "Physio", "Strength and conditioning coach", "Director of team operations"})
        CHECK_NOTHROW(f.sd.role(r));
    CHECK(f.sd.teamStaff.size() == 22); // MG25: + position coaches, S&C, doctor, trainer; MG32: + 3 business staff; FS7: + 4 college scouts, + 1 pro scout
}

TEST_CASE("staff: every team gets its stage 4-5 staff with sane ratings, fits and scout traits")
{
    const auto& f = fx();
    CHECK(f.st.staff.size() == 32 * 22);
    int ownBest = 0;
    for (const auto& s : f.st.staff) {
        CHECK(s.ratings.size() == 24);
        for (int r : s.ratings) { CHECK(r >= 1); CHECK(r <= 20); }
        CHECK(s.roleFit.size() == f.sd.roles.size());
        CHECK(s.potential >= std::lround(s.roleFit.at(s.role)) - 0);
        CHECK(s.ages.peak < s.ages.end);
        const bool scout = s.role == "College scout" || s.role == "Pro scout" || s.role == "Director of player personnel";
        CHECK(scout == !s.biases.empty());
        if (scout) { CHECK(s.expertise.size() >= 1); CHECK(s.expertise.size() <= 2); }
        CHECK_FALSE(s.scoutGrade.empty());
        // is his own role among his three best fits?
        std::vector<std::pair<double, std::string>> fits;
        for (const auto& [r, v] : s.roleFit) fits.push_back({v, r});
        std::sort(fits.rbegin(), fits.rend());
        for (int i = 0; i < 3; ++i) ownBest += fits[static_cast<std::size_t>(i)].second == s.role || (s.role == "General manager" && fits[static_cast<std::size_t>(i)].second == "Assistant GM");
    }
    CHECK(ownBest > static_cast<int>(f.st.staff.size()) * 0.6);
}

TEST_CASE("scouting: assignments use each scout's weeks on real players")
{
    const auto& f = fx();
    std::map<std::string, int> used;
    for (const auto& a : f.assign) {
        used[a.scoutId] += a.weeks;
        CHECK(f.st.player(a.playerId) != nullptr);
        CHECK(a.weeks >= 1);
    }
    for (const auto& s : f.st.staff) {
        auto it = f.sd.assignments.find(s.role);
        if (it == f.sd.assignments.end()) CHECK(used.count(s.id) == 0);
        else CHECK(used[s.id] == it->second.weeks);
    }
}

TEST_CASE("scouting: a team's knowledge covers the class, its own players and the players its pro scouts watched")
{
    const auto& f = fx();
    const auto h0 = truth_hash(f.st.players);
    const TeamKnowledge k = build_team_knowledge(f.inputs(), "NY", true);
    CHECK(truth_hash(f.st.players) == h0);
    std::map<std::string, const PlayerKnowledge*> by;
    for (const auto& e : k.players) by[e.playerId] = &e;
    for (const Player* p : f.st.draft_class()) CHECK(by.count(p->id));
    for (const Player* p : f.st.team_players("NY")) {
        REQUIRE(by.count(p->id));
        CHECK(by[p->id]->source == "practice");
    }
    double assigned = 0, other = 0;
    int na = 0, no = 0;
    std::set<std::string> watched;
    for (const auto& a : f.assign)
        if (a.teamId == "NY") watched.insert(a.playerId);
    for (const Player* p : f.st.draft_class()) {
        if (watched.count(p->id)) { assigned += by[p->id]->pctScouted; ++na; }
        else { other += by[p->id]->pctScouted; ++no; }
    }
    CHECK(assigned / na > other / no + 10);
    CHECK(k.directorBoard.size() == f.st.draft_class().size());
    const TeamKnowledge s = build_team_knowledge(f.inputs(), "BOS", false);
    for (const auto& e : s.players) { CHECK(e.letters.empty()); CHECK(e.bands.empty()); }
}

TEST_CASE("scouting: a team of elite scouts builds a truer board than a team of poor ones")
{
    const auto& f = fx();
    LeagueState st = f.st;
    for (auto& s : st.staff) {
        if (s.teamId != "NY" && s.teamId != "BOS") continue;
        const int v = s.teamId == "NY" ? 19 : 3;
        for (const char* k : {"sc_athleticism", "sc_technique", "sc_mental", "sc_potential", "sc_character"}) s.ratings[static_cast<std::size_t>(f.sd.rating(k))] = v;
        s.biases.clear();
    }
    ScoutingInputs in = f.inputs();
    in.state = &st;
    const double eElite = board_error(build_team_knowledge(in, "NY", false).directorBoard, st, f.pd);
    const double ePoor = board_error(build_team_knowledge(in, "BOS", false).directorBoard, st, f.pd);
    MESSAGE("mean rank error: elite staff " << eElite << ", poor staff " << ePoor);
    CHECK(eElite < ePoor);
}
