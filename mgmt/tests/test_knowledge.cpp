// #3 scheme knowledge, #27 (clutch, coaches' mind traits and personality drift), #31 off weeks, in the franchise.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/weekly.h"

using namespace fmgmt;

namespace {

struct Kfx {
    Franchise f{DataDir(), {"stage4-8", 4242}};
};
Kfx& kfx()
{
    static Kfx k;
    return k;
}

} // namespace

TEST_CASE("knowledge: six defensive families, each a front base and a coverage base; similarity is symmetric (#3 sections 1-2)")
{
    World& w = kfx().f.w();
    REQUIRE(w.schemes.families.size() == 6);
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        const DefFamily* f = w.schemes.family(tf.defFamily);
        REQUIRE(f);
        if (f->id != "multiple") {
            CHECK(f->front == tf.defScheme);
            CHECK(f->coverage == tf.coverage);
        }
    }
    CHECK(w.schemes.similar("west_coast", "zone_run") == doctest::Approx(0.6));
    CHECK(w.schemes.similar("zone_run", "west_coast") == doctest::Approx(0.6));
    CHECK(w.schemes.similar("tampa2", "two_high") == doctest::Approx(0.6));
    CHECK(w.schemes.similar("cover3", "cover3") == 1.0);
    // effective proficiency borrows from a related scheme: Proficient 15 in Wide zone -> West Coast 9 on day one
    std::map<std::string, SchemeProf> k{{"zone_run", {15, 15, 0, 0}}};
    CHECK(effective_scheme(w, k, "west_coast") == doctest::Approx(9.0));
    CHECK(scheme_word(w, 9) == "Competent");
    CHECK(scheme_word(w, 17) == "Expert");
    CHECK(scheme_word(w, 3) == "Unfamiliar");
}

TEST_CASE("knowledge: the growth targets - average player Expert about season 4, 20 in 8-10; average coach 20 in 12-15 (#3 section 4)")
{
    World& w = kfx().f.w();
    auto seasonsTo = [&](bool coach, double target, double mult) {
        for (int s = 1; s <= 30; ++s)
            if (scheme_growth_seasons(w, coach, 3, s, mult, 20) >= target) return s;
        return 99;
    };
    const double p1 = scheme_growth_seasons(w, false, 3, 1, 1.0, 20), p2 = scheme_growth_seasons(w, false, 3, 2, 1.0, 20);
    const double c1 = scheme_growth_seasons(w, true, 3, 1, 1.0, 20), c2 = scheme_growth_seasons(w, true, 3, 2, 1.0, 20);
    MESSAGE("player: " << p1 << " after 1, " << p2 << " after 2, Expert in season " << seasonsTo(false, 17, 1.0) << ", 20 in " << seasonsTo(false, 19.5, 1.0)
                       << "; coach: " << c1 << ", " << c2 << ", Expert " << seasonsTo(true, 17, 1.0) << ", 20 in " << seasonsTo(true, 19.5, 1.0));
    CHECK(p1 == doctest::Approx(8).epsilon(0.15));
    CHECK(p2 == doctest::Approx(13).epsilon(0.12));
    CHECK(seasonsTo(false, 17, 1.0) >= 4);
    CHECK(seasonsTo(false, 17, 1.0) <= 5);
    CHECK(seasonsTo(false, 19.5, 1.0) >= 8);
    CHECK(seasonsTo(false, 19.5, 1.0) <= 10);
    CHECK(c1 == doctest::Approx(6.5).epsilon(0.15));
    CHECK(seasonsTo(true, 17, 1.0) >= 7);
    CHECK(seasonsTo(true, 17, 1.0) <= 8);
    CHECK(seasonsTo(true, 19.5, 1.0) >= 12);
    CHECK(seasonsTo(true, 19.5, 1.0) <= 15);
    // a fast learner under expert staff gets there faster; a slow one under competent staff slower (and is capped)
    CHECK(seasonsTo(false, 17, 1.2 * 1.15) < seasonsTo(false, 17, 1.0));
    CHECK(scheme_growth_seasons(w, false, 3, 20, 0.8 * 0.85, 12) <= 12.0 + 1e-9);
}

TEST_CASE("knowledge: everyone starts with knowledge; prospects a college scheme; the week grows the scheme run and fades the rest")
{
    World& w = kfx().f.w();
    int prospects = 0, withCollege = 0;
    for (const auto& p : w.st.players) {
        if (p.group == "ST") continue;
        CHECK_FALSE(p.schemes.empty());
        if (p.status == Status::DraftProspect) {
            ++prospects;
            double best = 0;
            for (const auto& [id, sp] : p.schemes) best = std::max(best, sp.value);
            withCollege += best >= 4 && best <= 9;
        }
    }
    CHECK(prospects > 0);
    CHECK(withCollege == prospects);
    for (const auto& s : w.st.staff)
        if (s.role == "Offensive coordinator") {
            CHECK(effective_scheme(w, s.schemes, team_scheme(w, s.teamId, true)) >= 6);
            CHECK(s.mind.size() == 5);
            for (const auto& [k, v] : s.mind) { CHECK(v >= 1); CHECK(v <= 20); }
        }
    // a starter's knowledge of his team's scheme grows over a camp's weeks; a scheme he left fades only after a grace year
    Player* p = nullptr;
    for (auto& x : w.st.players)
        if (!x.teamId.empty() && x.status == Status::Roster && x.group == "WR") { p = &x; break; }
    REQUIRE(p);
    const std::string scheme = team_scheme(w, p->teamId, true);
    p->schemes[scheme] = {3, 3, 0, w.year.season};
    std::string old;
    for (const auto& [id, sp] : p->schemes)
        if (id != scheme && w.schemes.similar(id, scheme) < 0.35) { old = id; break; }
    REQUIRE_FALSE(old.empty());
    p->schemes[old] = {15, 15, 3, w.year.season - 3};
    const double before = p->schemes[old].value;
    w.today = w.year.day_of("camp") + 3;
    for (int k = 0; k < 4; ++k) scheme_knowledge_week(w);
    MESSAGE(scheme << " after four camp weeks from 3: " << p->schemes[scheme].value << "; " << old << " " << before << " -> " << p->schemes[old].value);
    CHECK(p->schemes[scheme].value > 3.5);
    CHECK(p->schemes[old].value < before);
    CHECK(p->schemes[old].value >= p->schemes[old].peak / 2);
}

TEST_CASE("knowledge: learning a new scheme lowers scheme discipline, -6 at 1 to 0 at 15 (#184 68)")
{
    World& w = kfx().f.w();
    Player* p = nullptr;
    for (auto& x : w.st.players)
        if (!x.teamId.empty() && x.status == Status::Roster && x.group == "CB") { p = &x; break; }
    REQUIRE(p);
    const std::string scheme = team_scheme(w, p->teamId, false);
    auto keep = p->schemes;
    for (auto& [id, sp] : p->schemes) sp.value = 1;
    p->schemes[scheme].value = 1;
    CHECK(scheme_learning_discipline(w, p->teamId, *p) == doctest::Approx(-6));
    p->schemes[scheme].value = 8;
    CHECK(scheme_learning_discipline(w, p->teamId, *p) == doctest::Approx(-3));
    p->schemes[scheme].value = 15;
    CHECK(scheme_learning_discipline(w, p->teamId, *p) == doctest::Approx(0));
    p->schemes[scheme].value = 19;
    CHECK(scheme_learning_discipline(w, p->teamId, *p) == doctest::Approx(0));
    CHECK(scheme_learning_discipline(w, "", *p) == doctest::Approx(0)); // a free agent has no scheme to learn
    p->schemes = keep;
}

TEST_CASE("knowledge: the practice grade reads scheme understanding (#3 section 5); off weeks re-centred (#31)")
{
    World& w = kfx().f.w();
    Player* p = nullptr;
    for (auto& x : w.st.players)
        if (!x.teamId.empty() && x.status == Status::Roster && x.group == "LB") { p = &x; break; }
    REQUIRE(p);
    const std::string scheme = team_scheme(w, p->teamId, false);
    auto keep = p->schemes;
    for (auto& [id, sp] : p->schemes) sp.value = 1;
    p->schemes[scheme].value = 18;
    CHECK(scheme_grade_term(w, p->teamId, *p) == doctest::Approx(5));
    for (auto& [id, sp] : p->schemes) sp.value = 1;
    p->schemes[scheme].value = 3;
    CHECK(scheme_grade_term(w, p->teamId, *p) == doctest::Approx(-15));
    p->schemes = keep;
    // off weeks: a streaky player's weekly grades average below a steady one's, the league average stays near the model
    Player steady = *p, streaky = *p;
    steady.hidden[static_cast<std::size_t>(w.pd.hidden_index("consistency"))] = 20;
    streaky.hidden[static_cast<std::size_t>(w.pd.hidden_index("consistency"))] = 1;
    double gs = 0, gk = 0;
    const int day = w.today;
    for (int k = 0; k < 400; ++k) {
        w.today = day + k;
        gs += practice_weekly_grade(w, p->teamId, steady, 3, 0);
        gk += practice_weekly_grade(w, p->teamId, streaky, 3, 0);
    }
    w.today = day;
    MESSAGE("mean weekly grade: consistency 20 " << gs / 400 << ", consistency 1 " << gk / 400);
    CHECK(gs / 400 > gk / 400 + 1.5);
}

TEST_CASE("knowledge: clutch grows with big-game experience, at most +3 a career (#27)")
{
    World& w = kfx().f.w();
    Player* p = nullptr;
    for (auto& x : w.st.players)
        if (!x.teamId.empty() && x.status == Status::Roster) { p = &x; break; }
    REQUIRE(p);
    int& clutch = p->hidden[static_cast<std::size_t>(w.pd.hidden_index("clutch"))];
    clutch = 10;
    for (int s = 0; s < 12; ++s) {
        w.file(p->id).bigSnaps = 5;
        clutch_season_end(w);
    }
    CHECK(clutch == 13);
    clutch = 20;
    w.file(p->id).clutchGained = 0;
    for (int s = 0; s < 4; ++s) { w.file(p->id).bigSnaps = 5; clutch_season_end(w); }
    CHECK(clutch == 20); // never past 20
}

TEST_CASE("knowledge: young coaches drift toward the coach above them, by coachability (#27 section 4)")
{
    World& w = kfx().f.w();
    Staff* hc = nullptr;
    Staff* oc = nullptr;
    for (auto& s : w.st.staff) {
        if (s.teamId != w.L.teams[0].id) continue;
        if (s.role == "Head coach") hc = &s;
        if (s.role == "Offensive coordinator") oc = &s;
    }
    REQUIRE(hc);
    REQUIRE(oc);
    const auto we = static_cast<std::size_t>(w.pd.trait("work_ethic"));
    hc->age = 58;
    oc->age = 34;
    hc->personality[we] = 20;
    oc->personality[we] = 6;
    oc->personality[static_cast<std::size_t>(w.pd.trait("coachability"))] = 18;
    for (int y = 0; y < 6; ++y) coach_personality_season(w);
    MESSAGE("a 34-year-old coordinator's work ethic after six seasons under a 20 head coach: " << oc->personality[we]);
    CHECK(oc->personality[we] > 6);
    CHECK(oc->personality[we] <= 9); // capped a season
    CHECK(hc->personality[we] == 20); // never toward juniors
}
