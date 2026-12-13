// #28 practice reports (the duty, the reader, own-player bands, shown grades, notes, evaluations) and #19 joint
// practices in camp (booking rules, the joint session, scuffles, scouting credit); #25 3b potential bands.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/reports.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

const Staff* role_of(const World& w, const std::string& team, const char* role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

} // namespace

TEST_CASE("reports: the duty - coaches only, up to 3, stretch lowers the read, uncovered falls to the practice runner")
{
    Lab L;
    const Staff* oc = role_of(L.w, L.A, "Offensive coordinator");
    const Staff* qc = role_of(L.w, L.A, "Position coach"); // the stage 4-8 staff has no QC coach
    const Staff* scout = role_of(L.w, L.A, "College scout");
    REQUIRE(oc);
    REQUIRE(qc);
    REQUIRE(scout);
    // a scout can't hold it; four coaches is too many; another team's coach isn't yours
    CHECK_FALSE(set_report_duty(L.w, L.A, "offence", {scout->id}).empty());
    std::vector<std::string> coaches;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.A && can_hold_report_duty(L.w, s)) coaches.push_back(s.id);
    REQUIRE(coaches.size() >= 4);
    CHECK_FALSE(set_report_duty(L.w, L.A, "offence", {coaches[0], coaches[1], coaches[2], coaches[3]}).empty());
    const Staff* other = role_of(L.w, L.w.L.teams[1].id, "Offensive coordinator");
    CHECK_FALSE(set_report_duty(L.w, L.A, "offence", {other->id}).empty());
    // the coordinator holding it carries its load (2) on top of his other duties (04 A4)
    REQUIRE(set_report_duty(L.w, L.A, "offence", {}).empty());
    const double ocWithout = coach_load(L.w, *oc);
    REQUIRE(set_report_duty(L.w, L.A, "offence", {oc->id}).empty());
    CHECK(coach_load(L.w, *oc) == doctest::Approx(ocWithout + 2));
    const ReportReader byOc = report_reader(L.w, L.A, "WR");
    CHECK(byOc.who == oc->id);
    CHECK(byOc.skills.technique <= scout_skills(L.w.sd, *oc).technique + 1e-9);
    // shared: each pays half the load
    const double qcBefore = coach_load(L.w, *qc); // he may already read the other side
    REQUIRE(set_report_duty(L.w, L.A, "offence", {oc->id, qc->id}).empty());
    CHECK(coach_load(L.w, *qc) == doctest::Approx(qcBefore + 1));
    // uncovered: the offensive practice runner (the coordinator) at 75 %
    REQUIRE(set_report_duty(L.w, L.A, "offence", {}).empty());
    const ReportReader cover = report_reader(L.w, L.A, "WR");
    CHECK(cover.covering);
    CHECK(cover.skills.technique == doctest::Approx(scout_skills(L.w.sd, *oc).technique * 0.75));
    // special teams: read within the special teams duty
    CHECK(report_reader(L.w, L.A, "ST").who == role_of(L.w, L.A, "Special teams coordinator")->id);
    // the AI's layout moves a side off a stretched holder to someone with room
    REQUIRE(set_report_duty(L.w, L.A, "offence", {oc->id}).empty());
    reports_ai_layout(L.w, L.A);
    const auto now = duty_holders(L.w, L.A, "reports_offence");
    REQUIRE(now.size() == 1);
    CHECK(coach_effectiveness(L.w, *now.front()) == doctest::Approx(1.0));
}

TEST_CASE("reports: one band formula - better readers, film and exposure narrow faster; the errors shrink with skill")
{
    Lab L;
    CHECK(grade_error_sd(20) == doctest::Approx(1.0));
    CHECK(grade_error_sd(10) == doctest::Approx(4.5));
    CHECK(centre_error_sd(20) == doctest::Approx(0.5));
    CHECK(centre_error_sd(10) == doctest::Approx(1.75));
    CHECK(grade_meter(L.w, 1.0) == 4);
    CHECK(grade_meter(L.w, 6.6) == 1);
    const Player* p = L.w.on_team(L.A, Status::Roster).front();
    CHECK(band_narrowing(L.w, L.A, *p, 0.0) == doctest::Approx(0));
    const double full = band_narrowing(L.w, L.A, *p, 1.0);
    CHECK(band_narrowing(L.w, L.A, *p, 0.6) == doctest::Approx(full * 0.6));
    // a stronger reader narrows faster
    Staff* holder = nullptr;
    const std::string side = p->group == "ST" ? "" : (p->group == "QB" || p->group == "RB" || p->group == "FB" || p->group == "WR" || p->group == "TE" || p->group == "OL") ? "offence" : "defence";
    REQUIRE_FALSE(side.empty());
    const std::string id = duty_holders(L.w, L.A, "reports_" + side).front()->id;
    for (auto& s : L.w.st.staff)
        if (s.id == id) holder = &s;
    REQUIRE(holder);
    for (const char* k : {"sc_athleticism", "sc_technique", "sc_mental"}) holder->ratings[static_cast<std::size_t>(L.w.sd.rating(k))] = 4;
    const double weak = band_narrowing(L.w, L.A, *p, 1.0);
    for (const char* k : {"sc_athleticism", "sc_technique", "sc_mental"}) holder->ratings[static_cast<std::size_t>(L.w.sd.rating(k))] = 20;
    const double strong = band_narrowing(L.w, L.A, *p, 1.0);
    MESSAGE("weekly narrowing: weak reader " << weak << ", strong " << strong);
    CHECK(strong > weak * 1.4);
    // opening widths: a rookie opens wider than a veteran with the team
    Player rookie = *p, vet = *p;
    rookie.yearsPro = rookie.yearsWithTeam = 0;
    vet.yearsPro = 8;
    vet.yearsWithTeam = 5;
    CHECK(band_open_width(L.w, L.A, rookie) > band_open_width(L.w, L.A, vet));
}

TEST_CASE("reports: a camp and season - bands narrow, notes flag the notable, evaluations at camp's end, shown grades carry error [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2829}};
    World& w = f.w();
    f.run_until(w.year.weekGames[5] + 1);
    int notes = 0, notable = 0, evals = 0, open = 0, narrowed = 0, shown = 0, joint = 0;
    double err = 0;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        for (const auto& n : tf.practiceNotes) {
            ++notes;
            notable += n.notable;
            CHECK(n.meter >= 1);
            CHECK(n.meter <= 4);
            CHECK_FALSE(n.note.empty());
        }
        joint += !tf.joint.empty();
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            const PlayerFile& pf = w.files.at(p->id);
            evals += !pf.evaluations.empty();
            if (pf.bandTeam == t.id && pf.bandWidth >= 0) { ++open; narrowed += pf.bandWidth < pf.bandOpen; }
            if (pf.shownGrade >= 0 && pf.lastGrade >= 0) { err += std::abs(pf.shownGrade - pf.lastGrade); ++shown; }
        }
    }
    MESSAGE(notes << " weekly notes (" << notable << " notable), " << evals << " players with an evaluation, " << narrowed << " of " << open
                  << " bands narrowed, mean shown-grade error " << (shown ? err / shown : 0) << ", teams with joint practices " << joint);
    const int nTeams = static_cast<int>(w.L.teams.size());
    CHECK(notes > 100 * nTeams);
    CHECK(notable > 0);
    CHECK(notable < notes);
    CHECK(evals > 45 * nTeams);
    CHECK(narrowed > open * 3 / 4);
    CHECK(shown > 30 * nTeams);
    CHECK(err / shown > 0.5);
    CHECK(err / shown < 8);
    CHECK(joint >= 1);
    // a full evaluation's content
    const Player* p = w.on_team(w.L.teams[0].id, Status::Roster).front();
    const PracticeEvaluation ev = full_evaluation(w, w.L.teams[0].id, p->id, "request");
    CHECK(ev.letters.size() == 4);
    CHECK(ev.strengths.size() == 3);
    CHECK(ev.weaknesses.size() == 3);
    CHECK_FALSE(ev.comparison.empty());
    CHECK_FALSE(ev.verdict.empty());
}

TEST_CASE("joint practices: the rules - two partners, host one, the travel tier, camp only (#19)")
{
    Lab L;
    std::vector<std::string> near;
    for (const auto& t : L.w.L.teams) {
        if (t.id == L.A) continue;
        const City& a = L.w.L.city_of(L.A);
        const City& b = L.w.L.city_of(t.id);
        const std::string tier = L.w.L.tier_for(haversine_km(a.lat, a.lon, b.lat, b.lon)).id;
        if (tier == "local" || tier == "regional" || tier == "national") near.push_back(t.id);
        else if (near.size() < 100) CHECK_FALSE(book_joint_practice(L.w, L.A, t.id, true).empty()); // too far
    }
    REQUIRE(near.size() >= 3);
    int booked = 0, hosts = 0;
    for (const auto& id : near) {
        const std::string why = book_joint_practice(L.w, L.A, id, true);
        if (why.empty()) { ++booked; continue; }
        if (book_joint_practice(L.w, L.A, id, false).empty()) ++booked;
    }
    const TeamFile& tf = L.w.teams.at(L.A);
    for (const auto& b : tf.joint) {
        hosts += b.host;
        CHECK(static_cast<int>(b.days.size()) == L.w.rules.practice.jointDaysPerPartner);
        // the partner has the mirror booking
        bool mirror = false;
        for (const auto& x : L.w.teams.at(b.partner).joint) mirror = mirror || (x.partner == L.A && x.host != b.host && x.days == b.days);
        CHECK(mirror);
    }
    CHECK(booked == 2);
    CHECK(static_cast<int>(tf.joint.size()) == L.w.rules.practice.jointPartnersMax);
    CHECK(hosts <= L.w.rules.practice.jointHostMax);
    // a joint session in a regular-season week is refused
    PracticeWeek wk = practice_preset(L.w, "standard");
    wk.days[2].blocks[0] = {"full_pads", "joint", "normal"};
    CHECK(check_practice_plan(L.w, L.A, wk, 3).find("camp only") != std::string::npos);
}

TEST_CASE("joint practices: in camp the sessions run, the visitor scouts the host, scuffles are rare (#19)")
{
    Franchise f{DataDir(), {"stage4-8", 2830}};
    World& w = f.w();
    f.run_until(w.year.day_of("cutdown"));
    int teams = 0, scuffles = 0, brawls = 0, jointDays = 0;
    double scouted = 0;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        if (tf.joint.empty()) continue;
        ++teams;
        for (const auto& b : tf.joint) {
            if (b.host) { scuffles += b.scuffles; brawls += b.brawls; }
            CHECK(b.scouted > 0);
        }
        for (const auto& [pid, v] : tf.jointScouted) scouted += v;
        if (!tf.practiceLog.empty() && tf.practiceLog.front().week == 0)
            for (const auto& d : tf.practiceLog.front().days)
                for (const auto& s : d.blocks) jointDays += s.focus == "joint";
    }
    MESSAGE(teams << " teams held joint practices; " << scuffles << " scuffles, " << brawls << " brawls; joint sessions logged in camp weeks " << jointDays);
    CHECK(teams >= 2);
    CHECK(scouted > 0);
    CHECK(brawls <= scuffles);
}

TEST_CASE("fog: potential is never exact, even for your own players; the band is offset from the estimate (#25 3b)")
{
    Lab L;
    const FogSettings& fs = L.w.fog;
    CHECK(fs.potentialNoiseFloor == doctest::Approx(6));
    ScoutSkills great;
    great.potential = 20;
    great.athleticism = great.technique = great.mental = 20;
    int exactMid = 0, n = 0, inside = 0;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        AssessContext ctx{L.A, &great, 100, true, false, L.w.seed, L.w.year.season};
        const PlayerKnowledge k = assess(fs, L.w.pd, *p, ctx);
        const int truth = p->potential(L.w.pd);
        const int mid = (k.potentialBand.first + k.potentialBand.second) / 2;
        exactMid += mid == truth;
        inside += truth >= k.potentialBand.first && truth <= k.potentialBand.second;
        CHECK(k.potentialBand.second - k.potentialBand.first >= 6);
        ++n;
    }
    MESSAGE("own players' potential band: midpoint on the truth " << exactMid << " of " << n << ", truth inside " << inside);
    CHECK(exactMid < n / 3);
    CHECK(inside > n / 3);
}
