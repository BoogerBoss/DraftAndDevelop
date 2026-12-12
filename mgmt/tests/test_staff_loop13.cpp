// #13 staff loop (group 8 M2; proposals/13-staff-loop.md, Refresh S1-S12, Rob's answers 2026-11-24): M0's one person
// (a retired player becomes a coach with the same id and person layer), group sliders, reputation and the market,
// league-start histories (#68), the carousel (no seat ever empty; contact only after the regular season; staff-hire
// picks), staff morale in the effective-rating chain, requests, clinics, player <-> coach ties.
#include <doctest/doctest.h>

#include <map>
#include <set>

#include "footballmgmt/draft.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 1313}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    Staff* holder(const std::string& team, const std::string& role)
    {
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == role) return &s;
        return nullptr;
    }
    // every club has every seat of its staff list
    bool seats_full()
    {
        for (const auto& t : w.L.teams) {
            std::map<std::string, int> need, have;
            for (const auto& r : w.sd.teamStaff) need[r]++;
            for (const auto& s : w.st.staff)
                if (s.teamId == t.id) have[s.role]++;
            for (const auto& [r, n] : need)
                if (have[r] < n) { MESSAGE(t.id << " short of " << r << ": " << have[r] << " of " << n); return false; }
        }
        return true;
    }
};

} // namespace

TEST_CASE("#13 league start: QC coaches, sliders, reputation, pay and a contract for everyone on a club; histories end in his job")
{
    Lab L;
    int qc = 0;
    for (const auto& s : L.w.st.staff) {
        if (s.teamId.empty()) continue;
        qc += s.role == "Quality control coach";
        CHECK(s.groups.size() == 9);
        CHECK(s.reputation >= 1);
        CHECK(s.reputation <= 20);
        CHECK(s.salary > 0);
        CHECK(s.contractEnd >= L.w.year.season);
        REQUIRE_FALSE(s.career.empty());
        CHECK(s.career.back().role == s.role);
        CHECK(s.career.back().team == s.teamId);
        CHECK(s.career.back().to == 0);
        for (std::size_t i = 1; i < s.career.size(); ++i) CHECK(s.career[i].from > s.career[i - 1].from); // oldest first
    }
    CHECK(qc == 2 * static_cast<int>(L.w.L.teams.size()));
    // pay follows the role curve: head coaches cost far more than position coaches; every club within its budget
    double hc = 0, pc = 0;
    int nh = 0, np = 0;
    for (const auto& s : L.w.st.staff) {
        if (s.role == "Head coach" && !s.teamId.empty()) { hc += static_cast<double>(s.salary); ++nh; }
        if (s.role == "Position coach" && !s.teamId.empty()) { pc += static_cast<double>(s.salary); ++np; }
    }
    CHECK(hc / nh > 5 * pc / np);
    for (const auto& t : L.w.L.teams) CHECK(staff_payroll_m(L.w, t.id) < 35.0);
    CHECK(reputation_word(L.w, 3) == "Tarnished");
    CHECK(reputation_word(L.w, 18) == "Elite");
}

TEST_CASE("#13 group sliders: a coach teaches a group he knows less at less (person-bible: x (1 - (20 - group) / 30))")
{
    Lab L;
    Staff* pc = L.holder(L.A, "Position coach");
    REQUIRE(pc);
    pc->groups["QB"] = 20;
    pc->groups["WR"] = 5;
    CHECK(group_teaching_factor(L.w, pc, "QB") == doctest::Approx(1.0)); // never above x1
    CHECK(group_teaching_factor(L.w, pc, "WR") == doctest::Approx(1.0 - 15.0 / 30.0)); // audit F4
    pc->groups["WR"] = 15;
    CHECK(group_teaching_factor(L.w, pc, "WR") == doctest::Approx(0.8333).epsilon(0.001));
    pc->groups["WR"] = 1;
    CHECK(group_teaching_factor(L.w, pc, "WR") == doctest::Approx(0.3667).epsilon(0.001));
    CHECK(slider_group("CB") == "DB");
    CHECK(slider_group("FB") == "RB");
    CHECK(group_teaching_factor(L.w, pc, "K") == doctest::Approx(1.0)); // specialists have no slider
}

TEST_CASE("#13 M0: a retired player who goes into coaching is the same person - his id, personality, tendencies, ties")
{
    Lab L;
    // the oldest veteran with a long career, made a sure pick
    Player* p = nullptr;
    for (auto& q : L.w.st.players)
        if (q.status == Status::Roster && (!p || q.age > p->age)) p = &q;
    REQUIRE(p);
    tie_reason(L.w, p->id, "you", "test", 40, "A test tie");
    Json& R = const_cast<Json&>(L.w.dir.cached("staff/career.json").at("retiredPlayers"));
    const double base = R.at("base").get<double>();
    R["base"] = 100.0;
    const Player copy = *p;
    REQUIRE(retired_player_to_coach(L.w, copy));
    R["base"] = base;
    Staff* s = find_staff(L.w, copy.id);
    REQUIRE(s);
    CHECK(s->id == copy.id);
    CHECK(s->teamId.empty()); // the pool
    CHECK(s->personality == copy.personality);
    CHECK(s->tendencies == copy.tendencies); // the four asleep wake up with his values
    CHECK(s->seasonsPlayed >= 1);
    CHECK(tie_score(L.w, s->id, "you") > 0); // his ties are stored by id: they come with him
    REQUIRE_FALSE(s->career.empty());
    CHECK(s->career.front().role.rfind("Player (", 0) == 0);
    const std::string g = slider_group(copy.group);
    if (!g.empty()) CHECK(s->groups.at(g) >= 14.0);
    CHECK(find_person(L.w, copy.id).player); // still a player until the retirement step removes him
}

TEST_CASE("#13 contact: no hiring another club's coach in the regular season; a seat is never empty")
{
    Lab L;
    L.f.run_until(L.w.year.weekGames[2]);
    Staff* oc = L.holder(L.B, "Offensive coordinator");
    REQUIRE(oc);
    CHECK_FALSE(hire_staff(L.w, L.A, oc->id, "Head coach", 5'000'000, 4).empty());
    // fire A's head coach mid-season: he stays in the seat until his replacement joins (from the pool)
    Staff* hc = L.holder(L.A, "Head coach");
    REQUIRE(hc);
    const std::string old = hc->id;
    fire_staff(L.w, L.A, old, "a test");
    CHECK(L.holder(L.A, "Head coach"));
    fill_seat_now(L.w, L.A, "Head coach", "a test");
    CHECK(L.holder(L.A, "Head coach")->id != old);
    CHECK(find_staff(L.w, old)->teamId.empty()); // fired staff stay as people, in the pool
    CHECK(L.seats_full());
}

TEST_CASE("#13 the carousel through an offseason: every seat filled at camp; changes, inflow and the pool happen [slow]")
{
    Lab L;
    L.f.run_until(L.w.year.nextStart + 60);
    CHECK(L.seats_full());
    const auto& c = L.w.staffSoak;
    double inflow = 0, hires = 0;
    for (const auto& [season, m] : c)
        for (const auto& [k, v] : m) {
            if (k.rfind("inflow:", 0) == 0) inflow += v;
            if (k == "hcChanges" || k == "coordChanges") hires += v;
        }
    CHECK(inflow > 20);
    int pool = 0;
    for (const auto& s : L.w.st.staff) pool += s.teamId.empty();
    CHECK(pool > 10);
    // every on-club deal runs into the new league year
    for (const auto& s : L.w.st.staff)
        if (!s.teamId.empty() && !s.leaving) CHECK(s.contractEnd >= L.w.year.season);
    MESSAGE("head coach and coordinator hires: " << hires << ", inflow " << inflow << ", pool " << pool);
}

TEST_CASE("#13 staff-hire picks: three seasons on a staff, then a head coach elsewhere - two 3rd-rounders [slow]")
{
    Lab L;
    L.f.run_until(L.w.year.nextStart - 1); // the offseason (after the regular season)
    Staff* oc = L.holder(L.B, "Offensive coordinator");
    REQUIRE(oc);
    oc->teamSince = L.w.year.season - 3;
    std::size_t before = 0;
    for (const auto& pk : L.w.picks) before += pk.original == L.B && pk.comp;
    fire_staff(L.w, L.A, L.holder(L.A, "Head coach")->id, "a test");
    const std::string ocId = oc->id;
    REQUIRE(hire_staff(L.w, L.A, ocId, "Head coach", 6'000'000, 4).empty());
    std::size_t after = 0;
    for (const auto& pk : L.w.picks) after += pk.original == L.B && pk.comp;
    CHECK(after == before + 2);
    CHECK(L.holder(L.A, "Head coach")->id == ocId);
    CHECK(L.holder(L.B, "Offensive coordinator")); // B's seat refilled at once
}

TEST_CASE("#13 morale: reasons add up to a word; a checked-out coach works at x0.88 (half that for a professional)")
{
    Lab L;
    Staff* oc = L.holder(L.A, "Offensive coordinator");
    REQUIRE(oc);
    oc->personality[static_cast<std::size_t>(L.w.pd.trait("professionalism"))] = 10;
    const double before = effective_rating(L.w, *oc, "play_calling"), m0 = staff_morale_mult(L.w, *oc);
    for (int k = 0; k < 5; ++k) staff_morale_event(L.w, *oc, "promiseBroken", "A test");
    CHECK(staff_morale_word(L.w, *oc) == "Checked out");
    CHECK(staff_morale_mult(L.w, *oc) == doctest::Approx(0.88));
    CHECK(effective_rating(L.w, *oc, "play_calling") == doctest::Approx(before * 0.88 / m0)); // the chain's morale step
    oc->personality[static_cast<std::size_t>(L.w.pd.trait("professionalism"))] = 18;
    CHECK(staff_morale_mult(L.w, *oc) == doctest::Approx(0.94));
    // a broken promise also lands on his tie with you (S2)
    CHECK(tie_score(L.w, oc->id, decision_maker(L.w, L.A)) < 0);
    CHECK_FALSE(staff_morale_why(L.w, *oc).empty());
}

TEST_CASE("#13 requests: an AI club answers at once; yours waits for you, then your staff decide at the deadline")
{
    Lab L;
    L.w.userTeam = L.A;
    Staff* mine = L.holder(L.A, "Defensive coordinator");
    Staff* theirs = L.holder(L.B, "Defensive coordinator");
    REQUIRE(mine);
    REQUIRE(theirs);
    Json& R = const_cast<Json&>(L.w.dir.cached("staff/career.json").at("requests"));
    R["askChance"] = 100.0;
    staff_raise_trigger(L.w, *theirs, "A test");
    staff_raise_trigger(L.w, *mine, "A test");
    R["askChance"] = 0.6;
    int open = 0, answered = 0, myId = 0;
    for (const auto& q : L.w.staffRequests) {
        if (q.team == L.B) answered += !q.answer.empty();
        if (q.team == L.A) { open += q.answer.empty(); myId = q.id; }
    }
    CHECK(answered == 1);
    CHECK(open == 1);
    CHECK(answer_staff_request(L.w, myId, "promise", "play_calling").empty());
    bool promised = false;
    for (const auto& p : mine->promises) promised = promised || p.kind == "play_calling";
    CHECK(promised);
    // odds, not caps: right after a request he doesn't ask again
    R["askChance"] = 100.0;
    staff_raise_trigger(L.w, *mine, "Again");
    R["askChance"] = 0.6;
    int mineCount = 0;
    for (const auto& q : L.w.staffRequests) mineCount += q.staffId == mine->id;
    CHECK(mineCount == 1);
}

TEST_CASE("#13 clinics: booked only after the draft until camp; growth lands at the next league year [slow]")
{
    Lab L;
    Staff* pc = L.holder(L.A, "Position coach");
    REQUIRE(pc);
    CHECK_FALSE(book_clinic(L.w, L.A, pc->id, "game").empty()); // not the window
    L.f.run_until(L.w.year.nextStart + 1);
    L.f.run_until(L.w.year.day_of("draft_day3") + 2);
    pc = L.holder(L.A, "Position coach");
    REQUIRE(pc);
    pc->age = 30;
    const int pcIdx = L.w.sd.rating("play_calling");
    const std::string id = pc->id;
    REQUIRE(book_clinic(L.w, L.A, id, "game").empty());
    const double before = find_staff(L.w, id)->exact.empty() ? find_staff(L.w, id)->ratings[static_cast<std::size_t>(pcIdx)] : find_staff(L.w, id)->exact[static_cast<std::size_t>(pcIdx)];
    L.f.run_until(L.w.year.nextStart + 1);
    if (Staff* s = find_staff(L.w, id)) {
        REQUIRE(s->exact.size() == s->ratings.size());
        CHECK(s->exact[static_cast<std::size_t>(pcIdx)] > before);
    }
}

TEST_CASE("#13 S3: a season together builds a player's tie with his head coach; firing a coach he liked costs you [slow]")
{
    Lab L;
    L.f.run_until(L.w.year.day_of("season_end") + 1);
    Staff* hc = L.holder(L.A, "Head coach");
    REQUIRE(hc);
    // (the season's record moves the tie too, either way: preseason games, Rob 2026-12-07, turned this seed's season
    // into a losing one, so the check is on the season together itself)
    int warm = 0, n = 0;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        ++n;
        double together = 0;
        if (const auto it = L.w.ties.find(p->id + "|" + hc->id); it != L.w.ties.end())
            for (const auto& r : it->second.lasting)
                if (r.kind == "played_for") together += r.size;
        warm += together > 0;
    }
    CHECK(warm > n / 2);
    // a well-liked coordinator fired: the players who liked him hold it against the decision-maker
    Staff* oc = L.holder(L.A, "Offensive coordinator");
    REQUIRE(oc);
    const Player* fan = nullptr;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) { fan = p; break; }
    REQUIRE(fan);
    tie_reason(L.w, fan->id, oc->id, "test", 80, "A test");
    const std::string dm = decision_maker(L.w, L.A);
    const double before = tie_score(L.w, fan->id, dm);
    fire_staff(L.w, L.A, oc->id, "a test");
    CHECK(tie_score(L.w, fan->id, dm) < before);
}
