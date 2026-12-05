#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/franchise_soak.h"

using namespace fmgmt;

namespace {

// One 32-team league year through the 2027 draft and season, shared by the tests.
struct DraftYear {
    Franchise f{DataDir(), {"default-32", 2027}};
    DraftYear() { f.run_league_year(); }
};
DraftYear& year()
{
    static DraftYear y;
    return y;
}

int count_kind(const World& w, const std::string& kind)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == kind;
    return n;
}

} // namespace

TEST_CASE("draft: picks for three drafts, the value chart, and trades only inside the window")
{
    Franchise f(DataDir(), {"stage4-8", 7});
    World& w = f.w();
    for (const auto& t : w.L.teams) CHECK(picks_of(w, t.id).size() == 3u * 7u);
    CHECK(pick_value(w, 1) == doctest::Approx(1000));
    for (int n = 2; n < 260; ++n) CHECK(pick_value(w, n) <= pick_value(w, n - 1));
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id;
    auto mine = picks_of(w, a, 2029);
    REQUIRE_FALSE(mine.empty());
    CHECK(pick_value(w, *mine.front()) < pick_value(w, *picks_of(w, a, 2027).front())); // future picks are discounted
    CHECK(trade_picks(w, a, b, {mine.front()->id}).empty());
    CHECK(find_pick(w, mine.front()->id)->owner == b);
    CHECK_FALSE(trade_picks(w, a, b, {mine.front()->id}).empty()); // no longer his
    CHECK_FALSE(trade_picks(w, a, b, {"2031-R1-" + a}).empty());   // outside the three drafts
}

TEST_CASE("draft: classes two years ahead; every team has a GM philosophy")
{
    Franchise f(DataDir(), {"stage4-8", 8});
    const World& w = f.w();
    std::map<int, int> byYear;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect) byYear[p.classYear]++;
    CHECK(byYear.count(2027));
    CHECK(byYear.count(2028));
    CHECK(w.classStrength.count(2028));
    for (const auto& [id, t] : w.teams) {
        CHECK(t.philosophy.scale.size() == 7); // MG24M: + draft_lean
        for (const auto& [k, v] : t.philosophy.scale) { CHECK(v >= 1); CHECK(v <= 20); }
    }
}

TEST_CASE("draft: class strength is measured after the rolls (#2 section 8) — deep groups hold more of the top, weak fewer; nothing empty, the cap holds")
{
    const PlayerDefs pd = load_player_defs(DataDir());
    const GeneratorData g = load_generator_data(DataDir(), pd);
    PlayerGenerator gen(pd, g);
    std::map<std::string, std::vector<double>> topShareByLevel; // level -> share of the class's top 64 per group, relative to its quota
    std::map<std::string, int> levelCount;
    int classes = 0;
    for (int k = 0; k < 30; ++k) {
        Rng rng(9000 + k);
        ClassStrength cs;
        const auto cls = gen.draft_class(32, 2030 + k, rng, nullptr, &cs);
        ++classes;
        std::vector<const Player*> sorted;
        std::map<std::string, int> quota;
        for (const auto& p : cls) { sorted.push_back(&p); quota[p.group]++; }
        for (const auto& [grp, s] : g.classGroupShares) CHECK(quota[grp] > 0); // never empty
        std::sort(sorted.begin(), sorted.end(), [&](const Player* a, const Player* b) { return a->overall > b->overall; });
        std::map<std::string, int> top;
        for (std::size_t i = 0; i < 64; ++i) top[sorted[i]->group]++;
        for (const auto& [grp, lvl] : cs.groupLevel) {
            levelCount[lvl]++;
            topShareByLevel[lvl].push_back(static_cast<double>(top[grp]) / (64.0 * quota[grp] / cls.size()));
        }
        for (const auto& p : cls) {
            CHECK(p.potential(pd) <= g.prog.overallPotentialCap); // the cap holds; nothing else is capped
        }
    }
    auto mean = [](const std::vector<double>& v) { double s = 0; for (double x : v) s += x; return v.empty() ? 1.0 : s / v.size(); };
    MESSAGE("top-64 share vs quota: barren " << mean(topShareByLevel["barren"]) << ", weak " << mean(topShareByLevel["weak"]) << ", normal "
                                             << mean(topShareByLevel["normal"]) << ", deep " << mean(topShareByLevel["deep"]) << ", elite " << mean(topShareByLevel["elite"]));
    CHECK(mean(topShareByLevel["deep"]) > mean(topShareByLevel["normal"]));
    CHECK(mean(topShareByLevel["normal"]) > mean(topShareByLevel["weak"]));
    CHECK(levelCount["normal"] > levelCount["deep"]);
    CHECK(levelCount["deep"] > 0);
    CHECK(levelCount["weak"] > 0);
}

TEST_CASE("draft: a full draft — every pick used, boards near the consensus, some trades, juniors went back [slow]")
{
    const World& w = year().f.w();
    int used = 0, total = 0;
    for (const auto& p : w.picks)
        if (p.year == 2027) { ++total; used += !p.usedOn.empty(); }
    CHECK(total == 7 * 32 + 32);
    CHECK(used == total);
    double gap = 0;
    int n = 0;
    for (const auto& r : w.draftHistory)
        if (r.year == 2027 && r.number <= 64 && r.consensusRank > 0) { gap += std::abs(r.consensusRank - r.number); ++n; }
    MESSAGE("first two rounds: mean |consensus rank - pick| = " << gap / std::max(1, n) << "; draft-day trades " << w.pickTrades.size()
                                                                 << "; returned to school " << count_kind(w, "returns_to_school"));
    CHECK(gap / std::max(1, n) < 60); // MG22A 25.4, MG22B 29.7; the progression rebuild ~40 (hard reads: #2 section 9); FS7 ~45: each board reads its own scouting (#36: deep only on its targets); #40 milestone 3 53.6 (one seed: priced sheets and extensions move year-one needs; mgmt-40-45-inferences C26)
    CHECK_FALSE(w.pickTrades.empty());
    CHECK(static_cast<int>(w.pickTrades.size()) <= w.draftData.tuMaxTrades);
    for (const auto& t : w.pickTrades) CHECK(t.valueGiven >= t.valueGot); // the team moving up pays a premium
    CHECK(count_kind(w, "returns_to_school") > 0); // juniors of the 2028 class decided in January 2028
    // classes keep rolling two ahead
    std::set<int> years;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect) years.insert(p.classYear);
    CHECK(years.count(2028));
    CHECK(years.count(2029));
}

TEST_CASE("draft: conditional picks change round when the condition is met")
{
    Franchise f(DataDir(), {"stage4-8", 12});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = w.on_team(team, Status::Roster).front();
    DraftPick* pk = picks_of(w, team, 2028)[2]; // a 3rd-rounder
    REQUIRE(pk->round == 3);
    PickCondition c;
    c.kind = "snap_share";
    c.playerId = p->id;
    c.threshold = 0.5;
    c.roundShift = -1;
    c.season = 2027;
    c.text = "becomes a 2nd if he plays half the snaps";
    CHECK(set_pick_condition(w, pk->id, c).empty());
    w.file(p->id).line(2027, team).snaps = 0.8 * 16;
    resolve_pick_conditions(w);
    CHECK(pk->round == 2);
    CHECK(pk->condition->met);
}

TEST_CASE("draft: compensatory picks — net losses earn picks (max 4 a team, 32 a year), gains cancel; staff-hire picks")
{
    Franchise f(DataDir(), {"default-32", 13});
    World& w = f.w();
    const std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    // A lost five good free agents and signed one; B lost one and signed none
    auto ids = w.on_team(w.L.teams[5].id, Status::Roster);
    w.year.season = 2028;
    for (int i = 0; i < 5; ++i) w.cfa.push_back({2027, ids[static_cast<std::size_t>(i)]->id, A, w.L.teams[5].id, 30000000});
    w.cfa.push_back({2027, ids[5]->id, w.L.teams[6].id, A, 30000000});
    w.cfa.push_back({2027, ids[6]->id, B, w.L.teams[7].id, 4000000});
    award_comp_picks(w);
    int a = 0, b = 0, all = 0;
    for (const auto& p : w.picks)
        if (p.comp && p.year == 2028) { ++all; a += p.owner == A && p.compReason.find("lost") != std::string::npos; b += p.owner == B && p.compReason.find("lost") != std::string::npos; }
    CHECK(a == 4); // 5 losses - 1 gain = 4, and 4 is the cap
    CHECK(b == 1);
    CHECK(all == 32); // topped up
    for (const auto& p : w.picks)
        if (p.comp && p.year == 2028) { CHECK(p.round >= 3); CHECK(p.round <= 7); }
    CHECK(award_staff_hire_picks(w, B, "developed a head coach").empty());
    int staff = 0;
    for (const auto& p : w.picks) staff += p.owner == B && p.compReason == "developed a head coach";
    CHECK(staff == 2);
}

TEST_CASE("draft: the user's pick must be on the clock")
{
    Franchise f(DataDir(), {"stage4-8", 14});
    World& w = f.w();
    f.run_until(w.year.day_of("draft"));
    auto order = draft_order(w, 2027);
    const std::string onClock = order.front()->owner;
    const auto cls = current_class(w);
    std::string other;
    for (const auto& t : w.L.teams)
        if (t.id != onClock) { other = t.id; break; }
    CHECK_FALSE(make_pick(w, other, cls.front()->id).empty());
    CHECK(make_pick(w, onClock, cls.front()->id).empty());
    CHECK(w.player(cls.front()->id)->teamId == onClock);
    CHECK(w.contracts.at(cls.front()->id).kind == "rookie");
    CHECK(w.contracts.at(cls.front()->id).draftPick == 1);
}

TEST_CASE("soak: a season snapshot at week 1 with ages, cap and churn; sanity checks read it (MG23)")
{
    World& w = year().f.w();
    REQUIRE(w.seasonSnapshots.size() == 1);
    const Json& s = w.seasonSnapshots[0];
    CHECK(s.at("season").get<int>() == 2027);
    const double age = s.at("age").at("mean").get<double>();
    MESSAGE("week-1 mean age " << age << ", 30+ " << s.at("age").at("share30").get<double>() << " %, rookies a team " << s.at("age").at("rookiesPerTeam").get<double>());
    CHECK(age > 24);
    CHECK(age < 29);
    CHECK(s.at("cap").at("overCap").get<int>() == 0);
    CHECK(s.at("churn").at("sign").get<int>() >= 0);
    const auto checks = franchise_sanity(w, 0);
    CHECK(checks.size() > 20);
    for (const auto& c : checks)
        if (c.group == "invariants") CHECK(c.verdict == "ok");
    // a retirement record carries the peak tracked at the snapshot
    Player p = w.st.players.front();
    const std::size_t before = w.retirements.size();
    record_retirement(w, p);
    CHECK(w.retirements.size() == before + 1);
    CHECK(w.retirements.back().peakAge == w.file(p.id).peakAge);
    w.retirements.pop_back();
}
