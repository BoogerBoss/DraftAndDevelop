// #128 Individual offseason plans: the plan step after the futures to-do; weight goals of 3 / 6 / 9 lb within the
// body group's limits (a cornerback only "a little"); the person Bible's rating effects per 3 lb; the weight option
// only as an offseason plan goal; AI plans for every team (size picks by fit and scheme); the phase-1 check-in, the
// plan's end and the camp results; weight moving only at the plan's end, in the offseason; the session API journalled.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/offseason_plan.h"
#include "footballmgmt/practice.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 1280}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

Player* first_of(World& w, const std::string& team, const char* group)
{
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == group && !w.injured(*p)) return p;
    return nullptr;
}

const BodyDef& limits(const World& w, const Player& p) { return w.pd.body(w.pd.body_group(p.group, p.position)); }

double moved(const std::map<int, double>& m, const World& w, const char* key)
{
    const auto it = m.find(w.pd.rating(key));
    return it == m.end() ? 0.0 : it->second;
}

} // namespace

TEST_CASE("offseason plans (#128): weight goals 3 / 6 / 9 lb inside the body group's limits; a cornerback only a little")
{
    Lab L;
    int nine = 0, players = 0;
    for (const auto& t : L.w.L.teams)
        for (const Player* p : L.w.on_team(t.id, Status::Roster)) {
            ++players;
            const BodyDef& b = limits(L.w, *p);
            for (const int g : plan_weight_goals(L.w, *p)) {
                CHECK(std::abs(g) % 3 == 0);
                CHECK(std::abs(g) <= 9);
                CHECK(p->body.weightLb + g >= b.weight.lo);
                CHECK(p->body.weightLb + g <= b.weight.hi);
                if (p->group == "CB") CHECK(std::abs(g) == 3); // only "a little" either way
                nine += std::abs(g) == 9;
            }
        }
    CHECK(players > 0);
    CHECK(nine > 0); // bigger positions open "a lot"
    CHECK(plan_goal_label(L.w, 3) == "a little weight");
    CHECK(plan_goal_label(L.w, 9) == "a lot of size");
    CHECK(plan_goal_label(L.w, -6) == "weight");
    CHECK(plan_goal_label(L.w, -9) == "a lot");
}

TEST_CASE("offseason plans (#128): the rating effects per 3 lb (person Bible: strength, anchor or leg drive, speed, quickness)")
{
    Lab L;
    Player* ol = first_of(L.w, L.A, "OL");
    Player* rb = first_of(L.w, L.A, "RB");
    Player* cb = first_of(L.w, L.A, "CB");
    REQUIRE(ol);
    REQUIRE(rb);
    REQUIRE(cb);
    const auto o3 = plan_weight_effects(L.w, *ol, 3);
    CHECK(moved(o3, L.w, "strength") == doctest::Approx(1.5));
    CHECK(moved(o3, L.w, "anchor") == doctest::Approx(1.0));  // linemen
    CHECK(moved(o3, L.w, "leg_drive") == doctest::Approx(0.0));
    CHECK(moved(o3, L.w, "speed") == doctest::Approx(-1.0));
    CHECK(moved(o3, L.w, "quickness") == doctest::Approx(-1.0)); // quickness, not "agility" (the Bible wins)
    const auto r9 = plan_weight_effects(L.w, *rb, 9);
    CHECK(moved(r9, L.w, "leg_drive") == doctest::Approx(3.0));  // carriers
    CHECK(moved(r9, L.w, "anchor") == doctest::Approx(0.0));
    CHECK(moved(r9, L.w, "speed") == doctest::Approx(-3.0));     // 9 lb is -3 speed, a real cost
    const auto c6 = plan_weight_effects(L.w, *cb, -6);           // a loss: the reverse
    CHECK(moved(c6, L.w, "strength") == doctest::Approx(-3.0));
    CHECK(moved(c6, L.w, "speed") == doctest::Approx(2.0));
    CHECK(moved(c6, L.w, "quickness") == doctest::Approx(2.0));
    CHECK(moved(c6, L.w, "anchor") == doctest::Approx(0.0));
    CHECK(moved(c6, L.w, "leg_drive") == doctest::Approx(0.0));
    CHECK(plan_weight_effects(L.w, *ol, 0).empty());
}

TEST_CASE("offseason plans (#128): weight is an offseason plan goal only - never an in-season option")
{
    Lab L;
    const TrainingOption* wt = training_option(L.w, "weight");
    REQUIRE(wt);
    CHECK(wt->enabled);
    CHECK(wt->offseasonOnly);
    Player* ol = first_of(L.w, L.A, "OL");
    REQUIRE(ol);
    for (const auto* o : training_offered(L.w, *ol)) CHECK(o->id != "weight");
    CHECK_FALSE(set_training(L.w, L.A, ol->id, "weight").empty());
    bool inPlan = false, position = false;
    for (const auto* o : plan_offered(L.w, *ol)) {
        inPlan = inPlan || o->id == "weight";
        position = position || o->kind == "position"; // a position change runs through camp and the season
    }
    CHECK(inPlan == !plan_weight_goals(L.w, *ol).empty());
    CHECK_FALSE(position);
}

TEST_CASE("offseason plans (#128): the plan step waits for the futures to-do; AI plans set by the coaches' suggestion; you edit")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.day_of("season_end");
    const int year = plan_year_now(w);
    CHECK(year == w.year.season + 1);
    // before the step: nothing can be set
    Player* ol = first_of(w, L.A, "OL");
    REQUIRE(ol);
    CHECK_FALSE(set_offseason_plan(w, L.A, ol->id, "strength").empty());
    // your futures to-do is open: your plans wait, everyone else's are set
    FuturesTodo td;
    td.team = L.A;
    w.futuresTodo = td;
    offseason_plans_daily(w);
    CHECK(w.teams.at(L.A).planYear != year);
    int aiPlans = 0, weightGoals = 0, teamsWithPlans = 0;
    for (const auto& t : w.L.teams) {
        if (t.id == L.A) continue;
        CHECK(w.teams.at(t.id).planYear == year);
        int n = 0;
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            const PlayerFile& f = w.files.at(p->id);
            if (f.planOption.empty()) continue;
            ++n;
            CHECK(f.planYear == year);
            CHECK_FALSE(f.planByUser);
            if (f.planOption == "weight") {
                ++weightGoals;
                const auto goals = plan_weight_goals(w, *p);
                CHECK(std::find(goals.begin(), goals.end(), f.planGoalLb) != goals.end());
            }
        }
        aiPlans += n;
        teamsWithPlans += n > 0;
    }
    CHECK(teamsWithPlans == static_cast<int>(w.L.teams.size()) - 1);
    CHECK(weightGoals > 0);
    WARN(weightGoals < aiPlans / 2); // most players' weight never changes (the soak's target; a placeholder)
    MESSAGE("AI plans " << aiPlans << ", weight goals " << weightGoals);
    // the futures answered: your step comes next
    w.futuresTodo.reset();
    offseason_plans_daily(w);
    REQUIRE(w.teams.at(L.A).planYear == year);
    bool logged = false;
    for (const auto& x : w.log) logged = logged || (x.teamId == L.A && x.kind == "offseason_plans");
    CHECK(logged);
    // you: one plan for a group, then one player changed; a cornerback can't take 6 lb; "staff" hands him back
    const int n = apply_offseason_plan(w, L.A, "OL", "strength");
    CHECK(n > 0);
    CHECK(w.files.at(ol->id).planOption == "strength");
    CHECK(w.files.at(ol->id).planByUser);
    const auto goals = plan_weight_goals(w, *ol);
    if (!goals.empty()) {
        CHECK(set_offseason_plan(w, L.A, ol->id, "weight", goals.front()).empty());
        CHECK(w.files.at(ol->id).planGoalLb == goals.front());
    }
    CHECK_FALSE(set_offseason_plan(w, L.A, ol->id, "weight", 4).empty()); // 3 lb steps only
    Player* cb = first_of(w, L.A, "CB");
    REQUIRE(cb);
    CHECK_FALSE(set_offseason_plan(w, L.A, cb->id, "weight", 6).empty());
    CHECK_FALSE(set_offseason_plan(w, L.A, cb->id, "weight", -6).empty());
    CHECK(set_offseason_plan(w, L.A, ol->id, "staff").empty());
    CHECK_FALSE(w.files.at(ol->id).planByUser);
    // the plan view
    const Json v = plans_view(w, L.A);
    CHECK(v.at("open").get<bool>());
    CHECK(v.at("part") == "own");
    CHECK(v.at("players").size() > 40);
    // a week on his own counts (the weekly step)
    const int own0 = w.files.at(ol->id).planOwnWeeks;
    offseason_plans_week(w);
    CHECK(w.files.at(ol->id).planOwnWeeks == own0 + (w.files.at(ol->id).planOption.empty() ? 0 : 1));
}

TEST_CASE("offseason plans (#128): a year on the calendar - phase 1 check-in, the plan's end, results at camp; weight moves only at "
          "the plan's end and stays inside the limits; fixed from camp to the season's end [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 1281});
    World& w = f.w();
    std::map<std::string, int> last;
    for (const auto& p : w.st.players) last[p.id] = p.body.weightLb;
    std::map<int, int> changesByDay;
    bool badChange = false;
    auto watch = [&](const World& x) {
        for (const auto& p : x.st.players) {
            auto it = last.find(p.id);
            if (it == last.end()) { last[p.id] = p.body.weightLb; continue; }
            if (it->second == p.body.weightLb) continue;
            ++changesByDay[x.today]; // the day just played (the hook runs before the date moves on)
            const auto pf = x.files.find(p.id);
            const int d = p.body.weightLb - it->second;
            badChange = badChange || pf == x.files.end() || pf->second.planOption != "weight" || d * pf->second.planGoalLb <= 0 ||
                        std::abs(d) > std::abs(pf->second.planGoalLb);
            it->second = p.body.weightLb;
        }
    };
    // a new league: the plan step comes at phase 1 (with the coaches' part only)
    const int camp = w.year.day_of("camp"), otasEnd = w.year.day_of("minicamp") - 1;
    f.run_until(w.year.day_of("offseason_phase1") + 1, watch);
    const int year = w.year.season;
    int teamsSet = 0, checkins = 0;
    for (const auto& t : w.L.teams) teamsSet += w.teams.at(t.id).planYear == year;
    CHECK(teamsSet == static_cast<int>(w.L.teams.size()));
    for (const auto& [id, pf] : w.files) checkins += pf.planYear == year && !pf.planCheckin.empty();
    CHECK(checkins > 0);
    f.run_until(camp + 1, watch);
    // weight moved only at the end of OTAs, only for a weight goal, toward it and no further
    CHECK_FALSE(badChange);
    for (const auto& [day, n] : changesByDay) CHECK(day == otasEnd);
    CHECK(changesByDay.count(otasEnd) == 1);
    // nobody outside his body group's limits
    int outside = 0;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        const PlayerFile& pf = w.files.at(p.id);
        if (pf.planWeightChange == 0) continue;
        const BodyDef& b = limits(w, p);
        outside += p.body.weightLb < b.weight.lo || p.body.weightLb > b.weight.hi;
        // the ratings it moved, per the Bible
        CHECK(pf.planMoved.at("strength") * pf.planWeightChange > 0);
    }
    CHECK(outside == 0);
    // the results: Met / Partly / Missed for the running plans, a line a team at camp
    const Json s = plans_summary(w);
    MESSAGE("plans " << s.dump());
    CHECK(s.at("plans").get<int>() > 0);
    CHECK(s.at("met").get<int>() + s.at("partly").get<int>() + s.at("missed").get<int>() > 0);
    // WARN-style report against the soak targets (placeholders: tuned at the batch end, not failed here)
    WARN(s.at("metPct").get<double>() >= 55.0);
    WARN(s.at("metPct").get<double>() <= 65.0);
    WARN(s.at("partlyPct").get<double>() >= 18.0);
    WARN(s.at("partlyPct").get<double>() <= 32.0);
    WARN(s.at("missedPct").get<double>() >= 10.0);
    WARN(s.at("missedPct").get<double>() <= 20.0);
    int lines = 0;
    for (const auto& x : w.log) lines += x.kind == "plan_results" && x.day == camp;
    CHECK(lines > 0);
    // fixed from camp to the season's end
    changesByDay.clear();
    f.run_until(w.year.day_of("season_end"), watch);
    CHECK(changesByDay.empty());
}

TEST_CASE("offseason plans (#128): the session API acts for your team, is journalled and a save replays it [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 1282;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string T = s.team();
    REQUIRE_FALSE(T.empty());
    const int phase1 = w.year.day_of("offseason_phase1");
    for (int i = 0; i < 200 && w.today <= phase1; ++i) s.fast_forward(phase1 + 1);
    REQUIRE(w.teams.at(T).planYear == plan_year_now(w));
    const Json v = s.offseason_plans();
    CHECK(v.at("open").get<bool>());
    REQUIRE(v.at("players").size() > 0);
    const std::size_t before = s.journal_size();
    // one plan for a group, one player's weight goal, a word
    CHECK(s.apply_offseason_plan("LB", "tackling").empty());
    std::string who;
    int goal = 0;
    for (const Player* p : w.on_team(T, Status::Roster)) {
        const auto g = plan_weight_goals(w, *p);
        if (!g.empty()) { who = p->id; goal = g.back(); break; }
    }
    REQUIRE_FALSE(who.empty());
    CHECK(s.set_offseason_plan(who, "weight", goal).empty());
    CHECK(w.files.at(who).planGoalLb == goal);
    CHECK(w.files.at(who).planByUser);
    CHECK_FALSE(s.offseason_plan_talk(who, "challenge").empty());
    CHECK(s.journal_size() == before + 3);
    // a save replays them
    const std::string path = (std::filesystem::temp_directory_path() / "fmgmt_offseason_plan_save.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE(l);
    const PlayerFile& a = w.files.at(who);
    const PlayerFile& b = l->w().files.at(who);
    CHECK(b.planOption == a.planOption);
    CHECK(b.planGoalLb == a.planGoalLb);
    CHECK(b.planTalk == doctest::Approx(a.planTalk));
    std::filesystem::remove(path);
}
