// #95 coach tendencies (proposals/95-coaching-style.md; group 8 M1): six 1-20 tendencies on every coach replace the
// Taskmaster, Player's coach, Aggressive and Conservative traits; one list for everyone (players carry the coach-only
// four asleep); readers on a sliding scale; a GM's Aggression is his philosophy's scale.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/depth.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 9595}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    Staff* coach(const std::string& team, const std::string& role)
    {
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == role) return &s;
        return nullptr;
    }
    void set(Staff* s, const char* key, int v) { s->tendencies[static_cast<std::size_t>(w.pd.tendency(key))] = v; }
    bool coach_role(const std::string& role) const
    {
        for (const auto& r : w.traitData.at("coachRoles"))
            if (r.get<std::string>() == role) return true;
        return false;
    }
};

const char* kSix[] = {"aggression", "patience", "run_pass", "tempo", "trick_plays", "coaching_style"};

} // namespace

TEST_CASE("#95 T1: one list - the coach-only four are on the players' list, last; the four traits are gone")
{
    Lab L;
    int coachOnly = 0;
    for (const auto& t : L.w.pd.tendencies) coachOnly += t.coachOnly;
    CHECK(coachOnly == 4);
    const auto n = L.w.pd.tendencies.size();
    for (std::size_t i = n - 4; i < n; ++i) CHECK(L.w.pd.tendencies[i].coachOnly); // appended last: players' others roll as before
    CHECK(L.w.pd.tendency("aggression") >= 0);
    CHECK_FALSE(L.w.pd.tendencies[static_cast<std::size_t>(L.w.pd.tendency("aggression"))].coachOnly); // shared, the players' own
    for (const auto& t : L.w.traitData.at("traits")) {
        const std::string id = t.at("id").get<std::string>();
        CHECK(id != "taskmaster");
        CHECK(id != "players_coach");
        CHECK(id != "aggressive");
        CHECK(id != "conservative");
    }
    // players carry every tendency, the coach-only four among them
    for (const auto& p : L.w.st.players)
        if (p.status != Status::DraftProspect) { CHECK(p.tendencies.size() == n); break; }
}

TEST_CASE("#95 T2: every coach is seeded 1-20; about 1 in 6 at each end; seeding is keyed by his id")
{
    Lab L;
    int coaches = 0;
    std::map<std::string, std::pair<int, int>> ends;
    for (const auto& s : L.w.st.staff) {
        REQUIRE(s.tendencies.size() == L.w.pd.tendencies.size());
        if (!L.coach_role(s.role)) continue;
        ++coaches;
        for (const char* k : kSix) {
            const int v = coach_tendency(L.w, &s, k);
            CHECK(v >= 1);
            CHECK(v <= 20);
            ends[k].first += v <= 5;
            ends[k].second += v >= 16;
        }
    }
    REQUIRE(coaches > 40);
    for (const char* k : kSix) {
        MESSAGE(k << ": low end " << ends[k].first << ", high end " << ends[k].second << " of " << coaches);
        CHECK(ends[k].first > coaches * 5 / 100);
        CHECK(ends[k].first < coaches * 35 / 100);
        CHECK(ends[k].second > coaches * 5 / 100);
        CHECK(ends[k].second < coaches * 35 / 100);
    }
    // the same league seeds the same coaches
    Lab M;
    CHECK(M.w.st.staff.front().tendencies == L.w.st.staff.front().tendencies);
}

TEST_CASE("#95 GMs: a general manager's Aggression is his philosophy's aggressive scale")
{
    Lab L;
    int gms = 0;
    for (const auto& s : L.w.st.staff) {
        if (s.role != "General manager" || !L.w.gmPhilosophy.count(s.id)) continue;
        ++gms;
        CHECK(coach_tendency(L.w, &s, "aggression") == L.w.gmPhilosophy.at(s.id).get("aggressive"));
    }
    CHECK(gms > 0);
    CHECK(coach_tendency_word(L.w, "aggression", 3) == "Very cautious");
    CHECK(coach_tendency_word(L.w, "aggression", 10) == "Balanced");
    CHECK(coach_tendency_word(L.w, "coaching_style", 18) == "Taskmaster");
    CHECK(coach_tendency_ends(L.w, "aggression", "Head coach").second == "Goes for it");
    CHECK(coach_tendency_ends(L.w, "aggression", "General manager").first == "Cautious");
}

TEST_CASE("#95 T5: readers on a straight line, nothing at 10 - practice fatigue x0.92 to x1.12, blitz and pass leans")
{
    Lab L;
    CHECK(coach_effect_mult(L.w, "practiceFatigue", 1) == doctest::Approx(0.92));
    CHECK(coach_effect_mult(L.w, "practiceFatigue", 20) == doctest::Approx(1.12));
    CHECK(coach_effect_mult(L.w, "practiceFatigue", 10) == doctest::Approx(1.0));
    CHECK(coach_effect_mult(L.w, "practiceFatigue", 15) == doctest::Approx(1.06));
    CHECK(coach_effect(L.w, "blitz", 20) == doctest::Approx(0.05));
    CHECK(coach_effect(L.w, "blitz", 1) == doctest::Approx(-0.05));
    CHECK(coach_effect(L.w, "pass", 10) == doctest::Approx(0.0));
    CHECK(coach_effect(L.w, "rookieWait", 20) == doctest::Approx(2.0)); // a patient coach brings a rookie in slowly
    CHECK(coach_effect(L.w, "rookieWait", 1) == doctest::Approx(-1.0)); // a quick hook plays him sooner
}

TEST_CASE("#95 T5: coach fit - a player who wants a Player's coach fits an easygoing head coach, not a Taskmaster")
{
    Lab L;
    Staff* hc = L.coach(L.A, "Head coach");
    REQUIRE(hc);
    const Player* p = nullptr;
    for (const Player* q : L.w.on_team(L.A, Status::Roster)) { p = q; break; }
    REQUIRE(p);
    L.set(hc, "coaching_style", 2);
    const double soft = preference_fit(L.w, L.A, *p, "coaching_style", 1);
    L.set(hc, "coaching_style", 19);
    const double hard = preference_fit(L.w, L.A, *p, "coaching_style", 1);
    CHECK(soft > 0.5);
    CHECK(hard < -0.5);
    CHECK(preference_fit(L.w, L.A, *p, "coaching_style", -1) > 0.5); // the other direction wants the Taskmaster
}

TEST_CASE("#95 T5: a delegated coordinator's aggression sets his unit's dial; the matchup moves it from there")
{
    Lab L;
    Staff* oc = L.coach(L.A, "Offensive coordinator");
    Staff* dc = L.coach(L.A, "Defensive coordinator");
    REQUIRE(oc);
    REQUIRE(dc);
    L.set(oc, "aggression", 19);
    L.set(dc, "aggression", 2);
    ai_game_plan_dials(L.w, L.A, L.B, 0.0); // an even game
    CHECK(L.w.teams.at(L.A).planDials.qb >= 1);
    CHECK(L.w.teams.at(L.A).planDials.defence <= -1);
    L.set(oc, "aggression", 10);
    ai_game_plan_dials(L.w, L.A, L.B, 0.0);
    CHECK(L.w.teams.at(L.A).planDials.qb == 0);
    ai_game_plan_dials(L.w, L.A, L.B, 10.0); // a big underdog takes shots, as before
    CHECK(L.w.teams.at(L.A).planDials.qb == 2);
}

TEST_CASE("#95 to the sim: the coaching record carries the head coach's aggression and the callers' tendencies")
{
    Lab L;
    Staff* hc = L.coach(L.A, "Head coach");
    REQUIRE(hc);
    L.set(hc, "aggression", 17);
    L.set(hc, "patience", 4);
    const CoachingRecord r = coaching_record(L.w, L.A);
    CHECK(r.hcAggression == doctest::Approx(17));
    CHECK(r.hcPatience == doctest::Approx(4));
    const Staff* caller = play_caller(L.w, L.A, true);
    REQUIRE(caller);
    CHECK(r.offRunPass == doctest::Approx(coach_tendency(L.w, caller, "run_pass")));
    CHECK(r.offTempo == doctest::Approx(coach_tendency(L.w, caller, "tempo")));
}

TEST_CASE("#95 T3: coaches drift at most a step a season, only the six read; a GM's aggression stays his philosophy's")
{
    Lab L;
    std::map<std::string, std::vector<int>> before;
    for (const auto& s : L.w.st.staff) before[s.id] = s.tendencies;
    coach_tendencies_season_end(L.w);
    int moved = 0;
    for (const auto& s : L.w.st.staff)
        for (std::size_t i = 0; i < s.tendencies.size(); ++i) {
            const int d = s.tendencies[i] - before.at(s.id)[i];
            CHECK(std::abs(d) <= 1);
            moved += d != 0;
            bool read = false;
            for (const char* k : kSix) read = read || L.w.pd.tendencies[i].key == k;
            if (!read || s.role == "General manager") CHECK(d == 0); // player-only tendencies stay frozen
        }
    CHECK(moved > 0);
}

TEST_CASE("#95 T4 / T7: players drift toward their coaches' own values (shared and asleep), by coachability")
{
    Lab L;
    const int ai = L.w.pd.tendency("aggression"), st = L.w.pd.tendency("coaching_style"), co = L.w.pd.trait("coachability");
    auto mean_of = [&](const std::string& team, int idx) {
        double s = 0;
        int n = 0;
        for (const Player* p : L.w.on_team(team, Status::Roster)) { s += p->tendencies[static_cast<std::size_t>(idx)]; ++n; }
        return s / n;
    };
    // team A's coaches at the high end, team B's at the low end; every player at 10 and very coachable
    for (const std::string& team : {L.A, L.B})
        for (auto& s : L.w.st.staff)
            if (s.teamId == team && !s.tendencies.empty())
                for (const char* k : {"aggression", "coaching_style"}) L.set(&s, k, team == L.A ? 20 : 1);
    for (auto& p : L.w.st.players)
        if (p.teamId == L.A || p.teamId == L.B) {
            p.tendencies[static_cast<std::size_t>(ai)] = 10;
            p.tendencies[static_cast<std::size_t>(st)] = 10;
            p.personality[static_cast<std::size_t>(co)] = 20;
        }
    for (int season = 0; season < 4; ++season) {
        // hold the coaches where they are (they drift too)
        for (const std::string& team : {L.A, L.B})
            for (auto& s : L.w.st.staff)
                if (s.teamId == team && !s.tendencies.empty())
                    for (const char* k : {"aggression", "coaching_style"}) L.set(&s, k, team == L.A ? 20 : 1);
        tendencies_season_end(L.w);
        ++L.w.year.season;
    }
    MESSAGE("aggression: A " << mean_of(L.A, ai) << ", B " << mean_of(L.B, ai) << "; coaching style (asleep): A " << mean_of(L.A, st) << ", B " << mean_of(L.B, st));
    CHECK(mean_of(L.A, ai) > mean_of(L.B, ai) + 1.0);
    CHECK(mean_of(L.A, st) > mean_of(L.B, st) + 1.0);
}

TEST_CASE("#95 T5: the head coach's patience - a patient one keeps his starter on a bigger margin")
{
    Lab L;
    CHECK(coach_effect_mult(L.w, "hookMargin", 20) == doctest::Approx(2.0));
    CHECK(coach_effect_mult(L.w, "hookMargin", 1) == doctest::Approx(0.4));
    // the chart still builds for every team with any patience
    Staff* hc = L.coach(L.A, "Head coach");
    REQUIRE(hc);
    for (int v : {1, 10, 20}) {
        L.set(hc, "patience", v);
        build_depth_chart(L.w, L.A);
        CHECK_FALSE(L.w.teams.at(L.A).depth.chart.at("base_off").empty());
    }
}
