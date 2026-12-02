// #44 GM philosophy: seeded from the man, sliders centred and moving money, themes and labels, scheme leans, the
// draft method through value, drift of at most one step a season.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/gm_philosophy.h"

using namespace fmgmt;

namespace {
Staff gm_with(const World& w, int age, std::initializer_list<std::pair<const char*, int>> traits)
{
    Staff s;
    s.id = "test-gm";
    s.age = age;
    s.personality.assign(w.pd.traits.size(), 10);
    for (const auto& [k, v] : traits) s.personality[static_cast<std::size_t>(w.pd.trait(k))] = v;
    return s;
}
} // namespace

TEST_CASE("#44 A1 the philosophy comes from the man: loyal GMs lean loyal, competitive older GMs lean win now")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    const World& w = f.w();
    const std::string team = w.L.teams[0].id;
    double loyalR = 0, ruthR = 0, oldWin = 0, youngWin = 0;
    const int n = 300;
    for (int i = 0; i < n; ++i) {
        Rng r(1000 + static_cast<std::uint64_t>(i));
        loyalR += seed_philosophy(w, gm_with(w, 52, {{"loyalty", 19}, {"ego", 4}}), team, nullptr, "", r).get("ruthless");
        ruthR += seed_philosophy(w, gm_with(w, 52, {{"loyalty", 2}, {"ego", 18}}), team, nullptr, "", r).get("ruthless");
        oldWin += seed_philosophy(w, gm_with(w, 64, {{"competitiveness", 18}}), team, nullptr, "", r).get("win_now");
        youngWin += seed_philosophy(w, gm_with(w, 40, {{"competitiveness", 4}}), team, nullptr, "", r).get("win_now");
    }
    CHECK(ruthR / n - loyalR / n > 3.0);
    CHECK(oldWin / n - youngWin / n > 3.0);
    // still noise: not every loyal GM is loyal
    int spread = 0;
    for (int i = 0; i < 100; ++i) {
        Rng r(5000 + static_cast<std::uint64_t>(i));
        spread += seed_philosophy(w, gm_with(w, 52, {{"loyalty", 19}}), team, nullptr, "", r).get("ruthless") >= 11;
    }
    CHECK(spread > 0);
    CHECK(spread < 50);
}

TEST_CASE("#44 A2 sliders are centred on the man, move money by about 4 % a point, and themes are read from them")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        double sum = 0;
        for (const auto& [g, v] : ph.positionalValue) { sum += v; CHECK(std::abs(v) <= 2.0 + 1e-9); }
        CHECK(std::abs(sum) < 1.0); // centred (rounding and the clamp leave a little)
        CHECK(ph.labels.size() <= 2);
        CHECK_FALSE(ph.background.empty());
    }
    const std::string team = w.L.teams[0].id;
    Philosophy& ph = w.teams.at(team).philosophy;
    ph.positionalValue["OL"] = 2.0;
    ph.positionalValue["RB"] = -2.0;
    CHECK(gm_price_factor(w, team, "OL") == doctest::Approx(1.08));
    CHECK(gm_price_factor(w, team, "RB") == doctest::Approx(0.92));
    CHECK(gm_price_factor(w, team, "ST") == doctest::Approx(1.0));
    Philosophy trench;
    for (const char* g : {"QB", "RB", "WR", "TE", "LB", "CB", "S"}) trench.positionalValue[g] = -0.6;
    for (const char* g : {"OL", "DL", "Edge"}) trench.positionalValue[g] = 1.4;
    label_philosophy(w, trench);
    CHECK(trench.theme == "Builds in the trenches");
    CHECK(std::find(trench.labels.begin(), trench.labels.end(), "Builds in the trenches") != trench.labels.end());
}

TEST_CASE("#44 A5 labels: one or two from the strongest leanings, Balanced only when nothing stands out")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    const World& w = f.w();
    Philosophy ph;
    ph.scale = {{"win_now", 10}, {"analytics", 10}, {"ruthless", 10}, {"aggressive", 10}, {"trades_picks", 10}, {"fa_spender", 10}, {"draft_lean", 10}};
    label_philosophy(w, ph);
    CHECK(ph.labels.empty());
    CHECK(philosophy_summary(ph) == "Balanced");
    ph.scale["ruthless"] = 19;
    ph.scale["draft_lean"] = 2;
    ph.scale["aggressive"] = 15;
    ph.scale["trades_picks"] = 14;
    label_philosophy(w, ph);
    CHECK(ph.labels.size() == 2); // three apply; the two strongest show
    // across many seeded GMs, Balanced is a minority and no label dominates
    const std::string team = w.L.teams[0].id;
    int balanced = 0;
    std::map<std::string, int> counts;
    const int n = 400;
    for (int i = 0; i < n; ++i) {
        Rng r(77 + static_cast<std::uint64_t>(i));
        Rng t(900 + static_cast<std::uint64_t>(i));
        Staff s = gm_with(w, 40 + t.below(25), {});
        for (auto& v : s.personality) v = 1 + t.below(20);
        const Philosophy p = seed_philosophy(w, s, team, nullptr, "", r);
        balanced += p.labels.empty();
        for (const auto& l : p.labels) ++counts[l];
    }
    CHECK(balanced * 100 / n >= 8);
    CHECK(balanced * 100 / n <= 35);
    for (const auto& [l, c] : counts) CHECK_MESSAGE(c * 100 / n <= 30, l);
}

TEST_CASE("#44 A4 scheme leans pick a new head coach's schemes and weight scheme fit")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    Philosophy& ph = w.teams.at(team).philosophy;
    for (auto& [fam, l] : ph.schemeLean) l = 0;
    ph.schemeLean["power_run"] = 3.0;
    CHECK(scheme_preference(w, ph, "offence") == "power_run");
    CHECK(scheme_preference(w, ph, "defence").empty());
    CHECK(scheme_pick_weight(w, team, "power_run", 1.0) > 5.0);
    CHECK(gm_fit_weight(w, team) == doctest::Approx(1.3));
    int hits = 0;
    for (int y = 0; y < 20; ++y) {
        w.year.season += 1; // a new hire each "season" (a new seed)
        pick_schemes_for_head_coach(w, team);
        hits += w.teams.at(team).offScheme == "power_run";
    }
    CHECK(hits >= 10);
}

TEST_CASE("#44 A3 the draft method: a high-professionalism GM marks character risk down more than a low one")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("draft") - 1);
    const std::string team = w.L.teams[0].id;
    const std::string gmId = gm_of(w, team);
    Staff* gm = nullptr;
    for (auto& s : w.st.staff) if (s.id == gmId) gm = &s;
    REQUIRE(gm);
    const int prof = w.pd.trait("professionalism");
    double strict = 0, loose = 0;
    int risky = 0;
    for (const auto& p : w.st.players) {
        if (p.status != Status::DraftProspect) continue;
        gm->personality[static_cast<std::size_t>(prof)] = 19;
        const double a = draft_character_cost(w, team, p);
        gm->personality[static_cast<std::size_t>(prof)] = 2;
        const double b = draft_character_cost(w, team, p);
        CHECK(a >= b);
        strict += a;
        loose += b;
        risky += a > 0;
    }
    CHECK(risky > 0);
    CHECK(strict > loose);
}

TEST_CASE("#44 A7 drift: at most one step a season on each scale, and it is logged [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    for (int y = 0; y < 3; ++y) {
        std::map<std::string, Philosophy> before = w.gmPhilosophy;
        f.run_until(w.year.day_of("season_end") + 1);
        for (const auto& [gm, ph] : w.gmPhilosophy) {
            if (!before.count(gm)) continue;
            for (const auto& [k, v] : ph.scale) CHECK(std::abs(v - before.at(gm).get(k)) <= 1);
        }
        f.run_until(w.year.start + 400); // into the next league year
    }
    int logged = 0;
    for (const auto& [gm, ph] : w.gmPhilosophy) logged += static_cast<int>(ph.driftLog.size());
    CHECK(logged > 0);
}
