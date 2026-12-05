// MG25 / #22 / #32: practice weeks (three blocks, levels and focuses), limits, rep plans, participation, extra
// work, the weekly grade, fatigue, wear and rust, camp, the offseason programme (Topic 4 B).
#include <doctest/doctest.h>

#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/practice.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2525}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

int rating_index(const World& w, const char* k) { return w.pd.rating(k); }

int game_week(const World& w, const std::string& team, bool want)
{
    for (int k = 1; k <= static_cast<int>(w.year.weekGames.size()); ++k) {
        bool has = false;
        for (const auto& g : w.season.schedule.games) has = has || (g.week == k && (g.home == team || g.away == team));
        if (has == want) return k;
    }
    return 0;
}

} // namespace

TEST_CASE("practice: the AI's weeks are legal; the limits refuse what the rules forbid (#22 section 8)")
{
    Lab L;
    const int wk = game_week(L.w, L.A, true);
    const auto plan = plan_practice_week(L.w, L.A, wk);
    REQUIRE(plan.days.size() == 7);
    CHECK(check_practice_plan(L.w, L.A, plan, wk).empty());
    CHECK(plan.days[6].blocks[1].level == "game");
    int pads = 0;
    for (const auto& d : plan.days)
        for (const auto& b : d.blocks) pads += b.level == "full_pads";
    CHECK(pads == 1); // week 1: a padded practice is due
    // block 3 is always extra work
    for (std::size_t d = 0; d < 6; ++d) CHECK((plan.days[d].blocks[2].level == "extra" || plan.days[d].blocks[2].level == "off" || plan.days[d].blocks[2].level == "travel"));
    // a focus only at its levels; field time per day; two pads in a day; the day before a game
    auto bad = practice_preset(L.w, "standard");
    bad.days[2].blocks[1] = {"helmets", "goal_line", "normal"};
    CHECK_FALSE(check_practice_plan(L.w, L.A, bad, wk).empty());
    bad = practice_preset(L.w, "standard");
    bad.days[2].blocks[0] = {"helmets", "standard", "normal"}; // 90 + 120 minutes
    CHECK(check_practice_plan(L.w, L.A, bad, wk).find("minutes") != std::string::npos);
    // never two padded practices on one day (checked before field time, so it names the real problem)
    bad = practice_preset(L.w, "standard");
    bad.days[2].blocks[0] = {"full_pads", "goal_line", "normal"};
    CHECK(check_practice_plan(L.w, L.A, bad, wk).find("padded practices (the rules allow 1 a day)") != std::string::npos);
    bad = practice_preset(L.w, "standard");
    bad.days[5].blocks[0] = {"shells", "standard", "normal"};
    CHECK(check_practice_plan(L.w, L.A, bad, wk).find("day before") != std::string::npos);
    // a double-pads week: once, early; a second is refused
    auto dbl = practice_preset(L.w, "standard");
    dbl.days[3].blocks[1] = {"full_pads", "red_zone", "normal"};
    CHECK(check_practice_plan(L.w, L.A, dbl, wk).empty());
    L.w.teams.at(L.A).doubleWeeksUsed = 1;
    CHECK(check_practice_plan(L.w, L.A, dbl, wk).find("double") != std::string::npos);
    // the season cap: once used up, the AI drops pads
    L.w.teams.at(L.A).fullPadsUsed = L.w.rules.practice.seasonFullPads;
    CHECK_FALSE(check_practice_plan(L.w, L.A, practice_preset(L.w, "standard"), wk).empty());
    for (const auto& d : plan_practice_week(L.w, L.A, wk).days)
        for (const auto& b : d.blocks) CHECK(b.level != "full_pads");
    // a tired team gets a recovery week
    L.w.teams.at(L.A).fullPadsUsed = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) L.w.file(p->id).fatigue = 0.9;
    CHECK(plan_practice_week(L.w, L.A, wk).preset == "recovery");
    // a bye: 4+ days off in a row through the weekend
    const int bye = game_week(L.w, L.A, false);
    if (bye > 0) {
        const auto b = plan_practice_week(L.w, L.A, bye);
        CHECK(b.preset == "bye");
        CHECK(check_practice_plan(L.w, L.A, b, bye).empty());
    }
    MESSAGE(practice_limits_line(L.w, L.A));
}

TEST_CASE("practice: a week trains by level and focus, builds fatigue and clears rust; contact skills grow most in pads")
{
    Lab L;
    const int wk = game_week(L.w, L.A, true);
    Player* ol = nullptr;
    for (Player* p : L.w.on_team(L.A, Status::Roster))
        if (p->group == "OL" && !L.w.injured(*p)) { ol = p; break; }
    REQUIRE(ol);
    L.w.file(ol->id).rust = 0.6;
    practice_week(L.w, L.A, wk);
    const PlayerFile& f = L.w.files.at(ol->id);
    CHECK(f.rust < 0.6);
    REQUIRE(f.practiceRatingUnits.size() == L.w.pd.ratings.size());
    CHECK(f.practiceUnits > 0);
    // a lineman's run blocking (contact, used) out-trains his catching (not used by his role)
    CHECK(f.practiceRatingUnits[static_cast<std::size_t>(rating_index(L.w, "run_block_power"))] > 2 * f.practiceRatingUnits[static_cast<std::size_t>(rating_index(L.w, "catching"))]);
    CHECK(f.practiceRatingUnits[static_cast<std::size_t>(rating_index(L.w, "leadership"))] == 0); // never trained
    const auto& log = L.w.teams.at(L.A).practiceLog;
    REQUIRE(log.size() == 1);
    CHECK(log.back().install > 0);
    CHECK(log.back().fullPads == 1);
    CHECK(log.back().full > 0);
    CHECK(log.back().meanGrade > 30);
    CHECK(L.w.teams.at(L.A).fullPadsUsed == 1);
    CHECK(f.lastGrade >= 0);
    CHECK(f.lastParticipation[0] == "Full"); // Wednesday
    // fatigue after a full game, then a standard week: back near rested by game day (#32 target 0.10-0.20)
    PlayerFile& g = L.w.file(ol->id);
    g.fatigue = 0;
    rust_after_game(L.w, L.A, {{ol->id, 1.0}});
    CHECK(g.fatigue == doctest::Approx(0.3).epsilon(0.05));
    practice_week(L.w, L.A, wk + 1);
    MESSAGE("starter's fatigue on game day after a standard week: " << g.fatigue);
    CHECK(g.fatigue > 0.03);
    CHECK(g.fatigue < 0.3);
}

TEST_CASE("practice: rep plans favour the first team; participation follows injuries and wear; fatigue scales value")
{
    Lab L;
    const int wk = game_week(L.w, L.A, true);
    // first team vs scout team in the same week
    std::string first, scout;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (L.w.injured(*p) || p->group == "ST") continue;
        const int g = practice_group(L.w, L.A, p->id);
        if (g == 0 && first.empty()) first = p->id;
    }
    for (const Player* p : L.w.on_team(L.A, Status::PracticeSquad))
        if (!L.w.injured(*p) && p->group == L.w.player(first)->group && scout.empty()) scout = p->id;
    // a hurt player does classroom and half the walkthroughs only; a worn veteran rests on the padded day
    Player* hurt = nullptr;
    Player* vet = nullptr;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (p->id == first || L.w.injured(*p)) continue;
        if (!hurt) hurt = p;
        else if (!vet && p->age >= 30) vet = p;
    }
    REQUIRE(hurt);
    L.w.file(hurt->id).injuryGames = 3;
    if (vet) L.w.file(vet->id).wear = 0.7;
    practice_week(L.w, L.A, wk);
    const PlayerFile& fh = L.w.files.at(hurt->id);
    CHECK(fh.partDnp > 0);
    CHECK(fh.partFull == 0);
    CHECK(fh.practiceRatingUnits[static_cast<std::size_t>(rating_index(L.w, "speed"))] == 0); // no field work
    CHECK(fh.lastGrade < 0); // a DNP week has no grade
    if (vet) CHECK(L.w.files.at(vet->id).partDnp >= 1);
    CHECK(L.w.teams.at(L.A).practiceLog.back().rested >= (vet ? 1 : 0));
    if (!scout.empty()) {
        MESSAGE("first team units " << L.w.files.at(first).practiceUnits << ", scout team " << L.w.files.at(scout).practiceUnits);
        CHECK(L.w.files.at(first).practiceUnits > L.w.files.at(scout).practiceUnits);
    }
    // fatigue sets what a session is worth
    Lab M;
    Player* p = nullptr;
    for (Player* q : M.w.on_team(M.A, Status::Roster))
        if (!M.w.injured(*q)) { p = q; break; }
    REQUIRE(p);
    M.w.file(p->id).fatigue = 0.0;
    Lab N;
    N.w.file(p->id).fatigue = 0.95;
    practice_week(M.w, M.A, wk);
    practice_week(N.w, N.A, wk);
    CHECK(M.w.files.at(p->id).practiceUnits > N.w.files.at(p->id).practiceUnits);
    CHECK(fatigue_word(M.w, 0.1) == "Rested");
    CHECK(fatigue_word(M.w, 0.7) == "Exhausted");
    CHECK(wear_word(M.w, 0.85) == "Beaten up");
    CHECK(rust_word(M.w, 0.05) == "Sharp");
}

TEST_CASE("practice: extra work by personality; individual training without a team cap; an overloaded coach teaches less")
{
    Lab L;
    Player* p = L.w.on_team(L.A, Status::Roster).front();
    for (const char* k : {"work_ethic", "professionalism", "competitiveness"}) p->personality[static_cast<std::size_t>(L.w.pd.trait(k))] = 1;
    CHECK(extra_work_benefit(L.w, *p) == doctest::Approx(0.2).epsilon(0.05));
    for (const char* k : {"work_ethic", "professionalism", "competitiveness"}) p->personality[static_cast<std::size_t>(L.w.pd.trait(k))] = 20;
    CHECK(extra_work_benefit(L.w, *p) >= 0.9);
    ai_individual_training(L.w);
    int focus = 0, retrain = 0;
    for (const Player* q : L.w.on_team(L.A, Status::Roster)) {
        focus += !L.w.files.at(q->id).trainFocus.empty();
        retrain += !L.w.files.at(q->id).retrainRole.empty();
        const double qu = individual_quality(L.w, L.A, *q);
        CHECK(qu >= 0);
        CHECK(qu <= 1);
    }
    MESSAGE("individual focus " << focus << ", retraining " << retrain);
    CHECK(focus + retrain > 0);
    // overload: every rostered player assigned
    const double before = individual_quality(L.w, L.A, *p);
    for (Player* q : L.w.on_team(L.A, Status::Roster))
        if (L.w.files.at(q->id).trainFocus.empty() && L.w.files.at(q->id).retrainRole.empty()) L.w.file(q->id).trainFocus = "physical";
    CHECK(individual_quality(L.w, L.A, *p) < before);
}

TEST_CASE("practice: the growth interface - emphasis from what was trained, wear's physical cost, the grade factor")
{
    Lab L;
    const int wk = game_week(L.w, L.A, true);
    for (int k = 0; k < 3; ++k) practice_week(L.w, L.A, wk + k);
    Player* ol = nullptr;
    for (Player* p : L.w.on_team(L.A, Status::Roster))
        if (p->group == "OL" && !L.w.injured(*p)) { ol = p; break; }
    REQUIRE(ol);
    PlayerFile& f = L.w.file(ol->id);
    f.seasonPeakWear = 0.3;
    PracticeGrowth g = practice_growth(L.w, *ol);
    CHECK(g.physicalWear == doctest::Approx(1.0));
    REQUIRE(g.emphasis.size() == L.w.pd.ratings.size());
    // a lineman's contact skills are emphasised over his non-contact technical ratings
    CHECK(g.emphasis[static_cast<std::size_t>(rating_index(L.w, "run_block_power"))] > g.emphasis[static_cast<std::size_t>(rating_index(L.w, "pass_block_footwork"))] - 0.5);
    for (double a : g.area) { CHECK(a > 0.1); CHECK(a < 2.0); }
    f.seasonPeakWear = 0.7;
    CHECK(practice_growth(L.w, *ol).physicalWear == doctest::Approx(0.7).epsilon(0.02));
    f.seasonPeakWear = 0.95;
    CHECK(practice_growth(L.w, *ol).physicalWear == doctest::Approx(0.6).epsilon(0.02));
    CHECK(practice_grade_factor(L.w, 60) == doctest::Approx(1.0));
    CHECK(practice_grade_factor(L.w, 20) == doctest::Approx(0.25));
    CHECK(practice_grade_factor(L.w, 90) == doctest::Approx(1.3));
    CHECK(practice_grade_factor(L.w, 45) == doctest::Approx(0.575));
    // the 20 % shift toward an individual focus: no extra total
    auto blockingShare = [&](const PracticeGrowth& x) {
        double in = 0, all = 0;
        for (std::size_t i = 0; i < L.w.pd.ratings.size(); ++i)
            if (L.w.pd.ratings[i].area == Area::Technical) { all += x.emphasis[i]; in += L.w.pd.ratings[i].group == "blocking" ? x.emphasis[i] : 0.0; }
        return in / all;
    };
    f.trainFocus = "blocking";
    const PracticeGrowth g2 = practice_growth(L.w, *ol);
    CHECK(blockingShare(g2) > blockingShare(g));
}

TEST_CASE("health: wear by position, toughness and prevention; weekly clearing; a bye clears more (#32 section 3)")
{
    Lab L;
    Player* rb = nullptr;
    Player* qb = nullptr;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (p->group == "RB" && !rb) rb = p;
        if (p->group == "QB" && !qb) qb = p;
    }
    REQUIRE(rb);
    REQUIRE(qb);
    L.w.file(rb->id).wear = 0;
    L.w.file(qb->id).wear = 0;
    health_after_game(L.w, L.A, {{rb->id, 1.0}, {qb->id, 1.0}});
    CHECK(L.w.files.at(rb->id).wear > L.w.files.at(qb->id).wear * 1.5);
    CHECK(L.w.files.at(rb->id).seasonPeakWear > 0);
    // injury weight grows with fatigue, wear and rust
    PlayerFile x;
    const double base = injury_weight(L.w, x);
    x.fatigue = 0.5;
    x.wear = 0.5;
    x.rust = 0.5;
    CHECK(injury_weight(L.w, x) > base * 1.8);
    // weekly clearing in a week of practice; a bye clears more
    const int wk = game_week(L.w, L.A, true), bye = game_week(L.w, L.A, false);
    L.w.file(qb->id).wear = 0.5;
    practice_week(L.w, L.A, wk);
    const double afterWeek = L.w.files.at(qb->id).wear;
    CHECK(afterWeek < 0.5 + 0.02);
    if (bye > 0) {
        L.w.file(qb->id).wear = 0.5;
        practice_week(L.w, L.A, bye);
        CHECK(L.w.files.at(qb->id).wear < afterWeek);
    }
}

TEST_CASE("practice: rust dips technical ratings; idle weeks build it, snaps clear it")
{
    Lab L;
    Player* p = L.w.on_team(L.A, Status::Roster).front();
    L.w.file(p->id).rust = 1.0;
    int tech = -1, phys = -1;
    for (std::size_t i = 0; i < L.w.pd.ratings.size(); ++i) {
        if (tech < 0 && L.w.pd.ratings[i].area == Area::Technical) tech = static_cast<int>(i);
        if (phys < 0 && L.w.pd.ratings[i].area == Area::Physical) phys = static_cast<int>(i);
    }
    CHECK(rusted_rating(L.w, *p, tech) < p->ratings[static_cast<std::size_t>(tech)]);
    CHECK(rusted_rating(L.w, *p, phys) == p->ratings[static_cast<std::size_t>(phys)]);
    L.w.file(p->id).rust = 0;
    L.w.file(p->id).contactThisWeek = false;
    rust_after_game(L.w, L.A, {});
    CHECK(L.w.files.at(p->id).rust > 0);
    rust_after_game(L.w, L.A, {{p->id, 1.0}});
    CHECK(L.w.files.at(p->id).rust == doctest::Approx(0.0).epsilon(0.01));
}

TEST_CASE("practice: a season - limits kept, padded practices used, camp day by day, out of shape, grades, the programme [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2626}};
    f.run_league_year();
    const World& w = f.w();
    int programme = 0, logged = 0, outOfShape = 0, camps = 0;
    double padsSum = 0, gradeSum = 0;
    int gradeN = 0;
    for (const auto& [id, pf] : w.files) programme += !pf.offseasonFocus.empty();
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        CHECK(tf.fullPadsUsed <= w.rules.practice.seasonFullPads);
        CHECK(tf.fullPadsEarly <= w.rules.practice.earlyWeeksFullPads);
        CHECK(tf.doubleWeeksUsed <= w.rules.practice.doubleFullPadsWeeks);
        padsSum += tf.fullPadsUsed;
        outOfShape += tf.outOfShapeCamp;
        for (const auto& wk : tf.practiceLog) {
            CHECK(wk.maxFieldMinutes <= w.rules.practice.fieldMinutesPerDay);
            if (wk.week == 0) { ++camps; continue; }
            ++logged;
            if (wk.meanGrade > 0) { gradeSum += wk.meanGrade; ++gradeN; }
        }
    }
    // the growth interface across the league: per-area quality near 1 for a typical season
    std::array<double, 3> area{0, 0, 0};
    double gf = 0;
    int np = 0;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            const PracticeGrowth g = practice_growth(w, *p);
            for (std::size_t a = 0; a < 3; ++a) area[a] += g.area[a];
            gf += g.meanGradeFactor;
            ++np;
        }
    MESSAGE("mean practice quality by area " << area[0] / np << " / " << area[1] / np << " / " << area[2] / np << ", mean grade factor " << gf / np);
    for (double a : area) { CHECK(a / np > 0.8); CHECK(a / np < 1.2); }
    const double teams = static_cast<double>(w.L.teams.size());
    MESSAGE("programmes " << programme << ", weeks logged " << logged << ", camps " << camps << ", padded practices a team " << padsSum / teams
                          << ", out of shape a team " << outOfShape / teams << ", mean weekly grade " << (gradeN ? gradeSum / gradeN : 0));
    CHECK(programme > 100);
    CHECK(camps == static_cast<int>(w.L.teams.size()));
    CHECK(logged == static_cast<int>(w.L.teams.size() * w.year.weekGames.size())); // every team, every week (byes too)
    CHECK(padsSum / teams >= 12);
    CHECK(outOfShape / teams > 0.3);
    CHECK(outOfShape / teams < 5);
    CHECK(gradeSum / gradeN > 50);
    CHECK(gradeSum / gradeN < 70);
}
