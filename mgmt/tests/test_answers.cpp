// Rob's answers to the fog and scouting review (2026-11-20): the AI's risk quantile by GM type (#9 section 3), scouts
// funded by the scouting budget, the director's standing plan, play-calling by any coach, likelihood words.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/development.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/likelihood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/scoutjobs.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

Staff* role_of(World& w, const std::string& team, const char* role, int index = 0)
{
    int k = 0;
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

void set_rating(World& w, Staff& s, const char* key, int v) { s.ratings[static_cast<std::size_t>(w.sd.rating(key))] = v; }

const Player* other_player(const World& w, const std::string& team, const std::string& me)
{
    for (const auto& p : w.st.players)
        if (p.teamId == team && on_team(p, team) && p.status == Status::Roster && known_pct(w, me, p, TrFootball) < 50 && w.contracts.count(p.id)) return &p;
    return nullptr;
}

} // namespace

TEST_CASE("answers 2: the risk quantile - the normal's inverse; cautious 25th, balanced 32nd, aggressive 40th; own players unread")
{
    CHECK(normal_quantile(0.5) == doctest::Approx(0.0).epsilon(1e-9));
    CHECK(normal_quantile(0.25) == doctest::Approx(-0.6745).epsilon(1e-3));
    CHECK(normal_quantile(0.975) == doctest::Approx(1.95996).epsilon(1e-4));
    CHECK(normal_quantile(0.01) == doctest::Approx(-2.32635).epsilon(1e-4));
    Lab L;
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    ph["aggressive"] = 1;
    CHECK(risk_quantile(L.w, L.A) == doctest::Approx(L.w.policy.riskCautious));
    ph["aggressive"] = 10;
    CHECK(risk_quantile(L.w, L.A) == doctest::Approx(L.w.policy.riskBalanced));
    ph["aggressive"] = 20;
    CHECK(risk_quantile(L.w, L.A) == doctest::Approx(L.w.policy.riskAggressive));
    const Player* p = other_player(L.w, L.B, L.A);
    REQUIRE(p);
    const Belief c = believed(L.w, L.A, *p);
    REQUIRE(c.overallSd > 0);
    const double aggressiveRead = risk_read(L.w, L.A, *p).overall, aggressiveValue = L.w.value(*p, L.A);
    ph["aggressive"] = 1;
    const double cautiousRead = risk_read(L.w, L.A, *p).overall, cautiousValue = L.w.value(*p, L.A);
    CHECK(cautiousRead < aggressiveRead);
    CHECK(aggressiveRead < c.overall); // both below the centre (quantiles under 50 %)
    CHECK(cautiousValue < aggressiveValue);
    // your own player: an exact read, no discount
    for (const auto& q : L.w.st.players)
        if (q.teamId == L.A && on_team(q, L.A)) {
            const Belief b = believed(L.w, L.A, q), r = risk_read(L.w, L.A, q);
            CHECK(r.overall == doctest::Approx(b.overall));
            CHECK(r.potential == doctest::Approx(b.potential));
            break;
        }
}

TEST_CASE("answers 2: claims and trades are logged with the acquiring team's read; the report splits them by GM fifth")
{
    Lab L;
    const Player* p = other_player(L.w, L.B, L.A);
    REQUIRE(p);
    const std::size_t n0 = L.w.acquisitions.size();
    record_acquisition(L.w, L.A, *p, "claim");
    REQUIRE(L.w.acquisitions.size() == n0 + 1);
    const auto& a = L.w.acquisitions.back();
    CHECK(a.team == L.A);
    CHECK(a.kind == "claim");
    CHECK(a.truth == doctest::Approx(p->overall));
    CHECK(a.read == doctest::Approx(risk_read(L.w, L.A, *p).overall));
    CHECK(acquisition_report(L.w).value("seasons", -1) == 0); // no season-end records yet
}

TEST_CASE("answers 1 (#49 B1): scouting is a hard cap - 6 college + 2 pro scouts, the director always; a scout past it can't take a job")
{
    Lab L;
    CHECK(scouts_funded(L.w, L.A, true) == 6);
    CHECK(scouts_funded(L.w, L.A, false) == 2);
    L.w.teams.at(L.A).business.budget["staff"] = 1.0; // a short Staff area stops hires; it never unfunds a scout
    CHECK(scouts_funded(L.w, L.A, true) == 6);
    const auto cols = team_scouts(L.w, L.A, true);
    CHECK(cols.size() <= 7);
    CHECK(std::count_if(cols.begin(), cols.end(), [](const Staff* s) { return s->role == "Director of player personnel"; }) == 1);
    // a seventh college scout on the books is past the cap: he can't take a job
    int have = 0;
    for (const auto& s : L.w.st.staff) have += s.teamId == L.A && s.role == "College scout";
    Staff extra = *std::find_if(L.w.st.staff.begin(), L.w.st.staff.end(), [&](const Staff& s) { return s.teamId == L.A && s.role == "College scout"; });
    for (int i = have; i < 7; ++i) {
        extra.id = "test-scout-" + std::to_string(i);
        L.w.st.staff.push_back(extra);
    }
    const Staff* unfunded = nullptr;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.A && s.role == "College scout" && !scout_funded(L.w, s)) { unfunded = &s; break; }
    REQUIRE(unfunded);
    ScoutJob j;
    j.type = "gems";
    j.scoutId = unfunded->id;
    std::string err;
    CHECK(create_scout_job(L.w, L.A, j, &err) == 0);
}

TEST_CASE("answers 3: the director's standing plan - the default, edits validated, your own jobs go ahead of the plan's")
{
    Lab L;
    const ScoutPlan d = scout_plan_default(L.w);
    REQUIRE(d.tiers.size() == 3);
    CHECK(d.tiers[0].mix == 2);
    CHECK(d.tiers[1].mix == 2);
    CHECK(d.tiers[2].mix == 1);
    ScoutPlan bad = d;
    bad.tiers.clear();
    CHECK_FALSE(set_scout_plan(L.w, L.A, bad).empty());
    bad = d;
    bad.tiers[0].focus = "astrology";
    CHECK_FALSE(set_scout_plan(L.w, L.A, bad).empty());
    bad = d;
    for (auto& t : bad.tiers) t.mix = 0;
    CHECK_FALSE(set_scout_plan(L.w, L.A, bad).empty());
    ScoutPlan mine = d;
    mine.tiers.resize(1);
    mine.tiers[0].size = 30;
    mine.tiers[0].to = 90;
    mine.sweepEvery = 0;
    CHECK(set_scout_plan(L.w, L.A, mine).empty());
    CHECK(L.w.teams.at(L.A).scoutPlan.edited);
    // the plan fills the queues; every automatic job is a list from the one tier
    ai_scouting(L.w, L.A);
    const TeamFile& tf = L.w.teams.at(L.A);
    int lists = 0;
    for (const auto& j : tf.scoutJobs)
        if (j.automatic && j.type == "list") { ++lists; CHECK(j.focus == mine.tiers[0].focus); }
    CHECK(lists > 0);
    // a job you make yourself goes ahead of the plan's in that scout's queue
    const Staff* s = team_scouts(L.w, L.A, true).back();
    const Player* pr = nullptr;
    for (const Player* p : L.w.st.draft_class())
        if (!on_team(*p, L.A)) { pr = p; break; }
    REQUIRE(pr);
    ScoutJob j;
    j.type = "players";
    j.players = {pr->id};
    j.scoutId = s->id;
    const int id = create_scout_job(L.w, L.A, j);
    REQUIRE(id > 0);
    const auto& q = L.w.teams.at(L.A).scoutQueue.at(s->id);
    REQUIRE_FALSE(q.empty());
    CHECK(q.front().job == id);
    // plan off: Auto-assign leaves the college queues alone
    L.w.teams.at(L.A).scoutPlan.on = false;
    const std::size_t jobs = L.w.teams.at(L.A).scoutJobs.size();
    for (auto& [sid, qq] : L.w.teams.at(L.A).scoutQueue) qq.clear();
    ai_scouting(L.w, L.A);
    int newCollege = 0;
    for (std::size_t i = jobs; i < L.w.teams.at(L.A).scoutJobs.size(); ++i) newCollege += L.w.teams.at(L.A).scoutJobs[i].prospects;
    CHECK(newCollege == 0);
}

TEST_CASE("answers 4: calling plays - any coach; the AI gives each side its best caller; the head coach only when 3 better; your pick stays")
{
    Lab L;
    for (auto& s : L.w.st.staff)
        if (s.teamId == L.A) set_rating(L.w, s, "play_calling", 5);
    Staff* hc = role_of(L.w, L.A, "Head coach");
    Staff* oc = role_of(L.w, L.A, "Offensive coordinator");
    Staff* dc = role_of(L.w, L.A, "Defensive coordinator");
    Staff* pc0 = role_of(L.w, L.A, "Position coach", 0); // coaches the offence
    Staff* st = role_of(L.w, L.A, "Special teams coordinator");
    REQUIRE((hc && oc && dc && pc0 && st));
    set_rating(L.w, *oc, "play_calling", 12);
    set_rating(L.w, *dc, "play_calling", 12);
    set_rating(L.w, *pc0, "play_calling", 16); // an offensive position coach out-calls his coordinator
    set_rating(L.w, *hc, "play_calling", 17);  // only 1 better than him, 5 better than the defensive coordinator
    duties_ai_layout(L.w, L.A);
    auto caller = [&](const char* d) { const auto h = duty_holders(L.w, L.A, d); return h.empty() ? std::string() : h.front()->id; };
    CHECK(caller("calls_offence") == pc0->id);
    CHECK(caller("calls_defence") == hc->id);
    set_rating(L.w, *hc, "play_calling", 10); // not 3 better than anyone: he calls nothing
    duties_ai_layout(L.w, L.A);
    CHECK(caller("calls_offence") == pc0->id);
    CHECK(caller("calls_defence") == dc->id);
    // your pick: the special teams coordinator calls the defence, and the layout leaves it
    CHECK(user_set_duty(L.w, L.A, "calls_defence", {st->id}).empty());
    set_rating(L.w, *hc, "play_calling", 20);
    duties_ai_layout(L.w, L.A);
    CHECK(caller("calls_defence") == st->id);
    CHECK(caller("calls_offence") == hc->id); // 4 better than the position coach: he takes the other side
    clear_user_duty(L.w, L.A, "calls_defence");
    duties_ai_layout(L.w, L.A);
    CHECK(caller("calls_defence") != st->id);
}

TEST_CASE("answers 5: likelihood words - leaving falls as the offer rises; declaring falls down the board; words from ladder E")
{
    Lab L;
    const Player* mine = nullptr;
    for (const auto& p : L.w.st.players)
        if (p.teamId == L.A && p.status == Status::Roster && L.w.contracts.count(p.id)) {
            const Ask a = player_ask(L.w, p.id, L.A);
            if (a.willing && a.apy > 0) { mine = &p; break; }
        }
    REQUIRE(mine);
    const Ask a = player_ask(L.w, mine->id, L.A);
    const Offer low{a.years, a.apy * 8 / 10, {}}, high{a.years, a.apy * 11 / 10, {}};
    const Likelihood lo = leave_risk(L.w, L.A, *mine, &low), hi = leave_risk(L.w, L.A, *mine, &high);
    CHECK(lo.chance > hi.chance);
    CHECK(lo.chance > 0.5);
    CHECK(hi.chance < 0.15);
    CHECK_FALSE(lo.word.empty());
    CHECK(lo.meter >= 1);
    CHECK(lo.meter <= 4);
    // another team's player: a chance, a word and a meter
    const Player* other = other_player(L.w, L.B, L.A);
    REQUIRE(other);
    const Likelihood m = market_chance(L.w, L.A, *other);
    CHECK(m.chance >= 0);
    CHECK(m.chance <= 1);
    CHECK_FALSE(m.word.empty());
    // declaring: the truth's sum (known = 1) and down the board
    const Player* pr = L.w.st.draft_class().front();
    CHECK(declare_chance(L.w, *pr, 10, 0.0) > declare_chance(L.w, *pr, 240, 0.0));
    CHECK(declare_chance(L.w, *pr, 10, 0.0) == doctest::Approx(L.w.draftData.declareTop));
    const Json j = likelihood_json(L.w, L.A);
    CHECK(j.contains("own"));
    CHECK(j.contains("market"));
    CHECK(j.contains("declare"));
}

TEST_CASE("watch item: a healthy young starter (80+, 27 or under) rarely retires; older or lesser players as before")
{
    Lab L;
    const DevSettings& s = L.w.dev;
    Player p;
    for (const auto& q : L.w.st.players)
        if (q.status == Status::Roster && q.group == "CB") { p = q; break; }
    REQUIRE_FALSE(p.id.empty());
    p.overall = 70;
    p.age = 26;
    const double plain = retirement_chance(L.w.pd, s, p, false);
    p.overall = 85;
    const double star = retirement_chance(L.w.pd, s, p, false);
    CHECK(star == doctest::Approx(plain * s.retireHighMult * s.retireYoungHighMult));
    p.age = s.retireYoungHighAge + 1;
    p.overall = 70;
    const double olderPlain = retirement_chance(L.w.pd, s, p, false);
    p.overall = 85;
    CHECK(retirement_chance(L.w.pd, s, p, false) == doctest::Approx(olderPlain * s.retireHighMult)); // no extra cut past the age
}

TEST_CASE("cap fix: cash-floor blocks continue every 4 years after the listed starts; both floors settle")
{
    Lab L;
    World& w = L.w;
    CHECK(cap_floor_block(w, 2026) == std::pair<int, int>{2024, 2026});
    CHECK(cap_floor_block(w, 2030) == std::pair<int, int>{2027, 2030});
    CHECK(cap_floor_block(w, 2031) == std::pair<int, int>{2031, 2034});
    CHECK(cap_floor_block(w, 2036) == std::pair<int, int>{2035, 2038});
    CHECK(cap_floor_block(w, 2043) == std::pair<int, int>{2043, 2046});
    auto count = [&](const char* kind) {
        int n = 0;
        for (const auto& t : w.log) n += t.kind == kind;
        return n;
    };
    // the 2031-34 block (never settled before the fix): every team at half the cap pays the per-team floor
    for (auto& [id, t] : w.teams)
        for (int s = 2031; s <= 2034; ++s) t.cap.cash[s] = league_cap(w, s) / 2;
    w.year.season = 2035;
    contracts_new_league_year(w);
    CHECK(count("cash_floor") == static_cast<int>(w.teams.size()));
    CHECK(count("league_cash_floor") == static_cast<int>(w.teams.size())); // 90 % each is still under the league's 95 %
    // the 2035-38 block: every team at 92 % clears its own 90 % but the league misses 95 %: the league shortfall is paid
    std::map<std::string, Money> before;
    for (auto& [id, t] : w.teams) {
        for (int s = 2035; s <= 2038; ++s) t.cap.cash[s] = league_cap(w, s) * 92 / 100;
        before[id] = t.cap.cash[2039];
    }
    const int floorsBefore = count("cash_floor"), leagueBefore = count("league_cash_floor");
    w.year.season = 2039;
    contracts_new_league_year(w);
    CHECK(count("cash_floor") == floorsBefore);
    CHECK(count("league_cash_floor") - leagueBefore == static_cast<int>(w.teams.size()));
    Money caps = 0, paid = 0;
    for (int s = 2035; s <= 2038; ++s) caps += league_cap(w, s);
    for (auto& [id, t] : w.teams) paid += t.cap.cash[2039] - before[id];
    CHECK(static_cast<double>(paid) == doctest::Approx(0.03 * static_cast<double>(caps) * static_cast<double>(w.teams.size())).epsilon(0.01));
    // a mid-block year settles nothing
    const int all = count("cash_floor") + count("league_cash_floor");
    w.year.season = 2040;
    contracts_new_league_year(w);
    CHECK(count("cash_floor") + count("league_cash_floor") == all);
}

TEST_CASE("cap fix: a room-rich team extends young players early and front-loads the new money into this season")
{
    Lab L;
    World& w = L.w;
    const int s = cap_season(w);
    // plenty of carried-over room for every team
    for (auto& [id, t] : w.teams) t.cap.rollover[s] = league_cap(w, s);
    std::map<std::string, Money> roomBefore;
    for (const auto& t : w.L.teams) roomBefore[t.id] = cap_room(w, t.id, s);
    const int n = ai_room_extensions(w);
    MESSAGE("room extensions: " << n);
    CHECK(n > 0);
    int checked = 0;
    for (const auto& t : w.log) {
        if (t.kind != "room_extension") continue;
        const Contract& c = w.contracts.at(t.playerId);
        CHECK(c.kind == "extension");
        const Player* p = w.player(t.playerId);
        CHECK(seen_overall(w, t.teamId, *p) >= 70); // #40: the team's own read, never the truth
        CHECK(p->age <= 28);
        // front-loaded: money moved into this season
        bool moved = false;
        for (const auto& u : w.log) moved |= u.kind == "front_load" && u.playerId == t.playerId;
        CHECK(moved);
        ++checked;
    }
    CHECK(checked == n);
    // each team kept at least keepShare of the cap as room
    for (const auto& t : w.L.teams) CHECK(cap_room(w, t.id, s) >= std::min(roomBefore[t.id], static_cast<Money>(0.05 * static_cast<double>(league_cap(w, s)))) - 1000000);
}
