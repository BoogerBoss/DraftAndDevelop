// #133 Individual training review: the options as data (1-3 ratings each), offered by position use; the 20 % shift
// moved to the option's ratings, split among them and capped at 2x; extra work split the same way; leadership,
// the playbook, maintenance, rehab and position change; coaches' suggestions with a reason; apply to a group; the
// AI sets options from its coaches' suggestions; the Training tab's facts.
#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/weekly.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2525}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

std::size_t ri(const World& w, const char* k) { return static_cast<std::size_t>(w.pd.rating(k)); }

bool offered(const World& w, const Player& p, const char* id)
{
    for (const auto* o : training_offered(w, p))
        if (o->id == id) return true;
    return false;
}

Player* first_of(World& w, const std::string& team, const char* group, int maxAge = 99)
{
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == group && p->age <= maxAge && !w.injured(*p)) return p;
    return nullptr;
}

} // namespace

TEST_CASE("training (#133): the options are data - 1-3 ratings each, every key a real rating; traits never in them")
{
    Lab L;
    const auto& opts = training_options(L.w);
    CHECK(opts.size() >= 40);
    std::set<std::string> keys;
    for (const auto& o : opts) {
        if (o.kind != "ratings") { CHECK(o.ratings.empty()); continue; }
        CHECK(!o.ratings.empty());
        // 1-3 ratings each; Elusiveness is juke's five moves (the derived rating's parts)
        CHECK((o.ratings.size() <= 3 || o.id == "elusiveness"));
        for (const int i : o.ratings) {
            REQUIRE(i >= 0);
            REQUIRE(static_cast<std::size_t>(i) < L.w.pd.ratings.size());
            keys.insert(L.w.pd.ratings[static_cast<std::size_t>(i)].key);
        }
    }
    // personality traits (motor among them) and hidden traits (injury proneness, recovery ...) are never trained as ratings
    for (const auto& t : L.w.pd.traits) CHECK(keys.count(t.key) == 0);
    for (const auto& h : L.w.pd.hidden) CHECK(keys.count(h.key) == 0);
    REQUIRE(training_option(L.w, "weight"));
    CHECK(training_option(L.w, "weight")->enabled);            // #128: an offseason plan goal (never offered in season)
    CHECK(training_option(L.w, "weight")->offseasonOnly);
    CHECK(training_option(L.w, "maintenance")->minAge == 30);
    CHECK(training_option(L.w, "motor") == nullptr);
}

TEST_CASE("training (#133): options offered by position use; the Other options that fit him")
{
    Lab L;
    Player* ol = first_of(L.w, L.A, "OL");
    Player* qb = first_of(L.w, L.A, "QB");
    Player* cb = first_of(L.w, L.A, "CB");
    REQUIRE(ol);
    REQUIRE(qb);
    REQUIRE(cb);
    CHECK(offered(L.w, *ol, "pass_protection"));
    CHECK(offered(L.w, *ol, "run_blocking"));
    CHECK_FALSE(offered(L.w, *ol, "deep_ball"));
    CHECK_FALSE(offered(L.w, *ol, "hands"));
    CHECK_FALSE(offered(L.w, *ol, "man_coverage"));
    CHECK(offered(L.w, *qb, "deep_ball"));
    CHECK_FALSE(offered(L.w, *qb, "pass_protection"));
    CHECK(offered(L.w, *cb, "man_coverage"));
    CHECK_FALSE(offered(L.w, *cb, "run_blocking"));
    for (Player* p : {ol, qb, cb}) {
        CHECK(offered(L.w, *p, "leadership"));
        CHECK(offered(L.w, *p, "playbook"));
        CHECK_FALSE(offered(L.w, *p, "weight"));
        CHECK(offered(L.w, *p, "maintenance") == (p->age >= 30));
    }
    // setting one he isn't offered is refused; one he is works
    CHECK_FALSE(set_training(L.w, L.A, ol->id, "deep_ball").empty());
    CHECK_FALSE(set_training(L.w, L.A, ol->id, "weight").empty());
    CHECK(set_training(L.w, L.A, ol->id, "pass_protection").empty());
    CHECK(L.w.files.at(ol->id).trainFocus == "pass_protection");
    CHECK(L.w.files.at(ol->id).trainByUser);
    const auto tg = training_targets(L.w, *ol, "pass_protection");
    CHECK(tg[ri(L.w, "pass_block_power")]);
    CHECK_FALSE(tg[ri(L.w, "run_block_power")]);
}

TEST_CASE("training (#133): the shift - split among the option's ratings, capped at 2x, nothing extra in total")
{
    Lab L;
    const std::size_t n = L.w.pd.ratings.size();
    std::vector<bool> eligible(n, false);
    std::vector<double> base(n, 0.0);
    // ten trained ratings, one unit each
    std::vector<std::size_t> idx;
    for (std::size_t i = 0; i < n && idx.size() < 10; ++i) { eligible[i] = true; base[i] = 1.0; idx.push_back(i); }
    auto run = [&](int k) {
        std::vector<bool> tg(n, false);
        for (int j = 0; j < k; ++j) tg[idx[static_cast<std::size_t>(j)]] = true;
        std::vector<double> u = base;
        training_shift(L.w, u, tg, eligible);
        return u;
    };
    const auto one = run(1), three = run(3);
    const double total = std::accumulate(base.begin(), base.end(), 0.0);
    CHECK(std::accumulate(one.begin(), one.end(), 0.0) == doctest::Approx(total));
    CHECK(std::accumulate(three.begin(), three.end(), 0.0) == doctest::Approx(total));
    // a 1-rating option would take 0.8 + 2.0 = 2.8: capped at 2x its own units
    CHECK(one[idx[0]] == doctest::Approx(2.0));
    // a 3-rating option: 0.8 + 2 / 3 each, under the cap; smaller options more a rating
    CHECK(three[idx[0]] == doctest::Approx(0.8 + 2.0 / 3.0));
    CHECK(one[idx[0]] > three[idx[0]]);
    // the others give up their share (less than 20 % when the cap holds some back)
    CHECK(three[idx[9]] == doctest::Approx(0.8));
    CHECK(one[idx[9]] > 0.8);
    CHECK(one[idx[9]] < 1.0);
    // never past 2x, whatever the mix
    for (int k = 1; k <= 3; ++k) {
        const auto u = run(k);
        for (int j = 0; j < k; ++j) CHECK(u[idx[static_cast<std::size_t>(j)]] <= 2.0 + 1e-9);
    }
}

TEST_CASE("training (#133): maintenance slows a veteran's decline; rehab brings owed points back sooner")
{
    Lab L;
    // the oldest veteran with a real speed rating (the oldest on a roster is often a kicker or long snapper, whose speed
    // can be 0: nothing to decline)
    const std::size_t sp = ri(L.w, "speed");
    Player* vet = nullptr;
    for (Player* p : L.w.on_team(L.A, Status::Roster))
        if (p->age >= 31 && p->ratings[sp] >= 50 && (!vet || p->age > vet->age)) vet = p;
    REQUIRE(vet);
    Player a = *vet, b = *vet;
    a.age = b.age = std::max(vet->age, 33); // well past every column's peak end
    WeekInputs in;
    in.practice.assign(L.w.pd.ratings.size(), 0.0);
    in.game.assign(L.w.pd.ratings.size(), 0.0);
    WeekInputs inB = in;
    inB.declineMult = L.w.practiceData.at("training").at("maintenance").value("decline", 0.85);
    CHECK(inB.declineMult < 1.0);
    develop_weeks(L.w.pd, L.w.gen.prog, a, in, 26.0);
    develop_weeks(L.w.pd, L.w.gen.prog, b, inB, 26.0);
    MESSAGE("speed after 26 weeks at " << a.age << ": plain " << a.ratings[sp] << ", maintenance " << b.ratings[sp] << " (from " << vet->ratings[sp] << ")");
    CHECK(vet->ratings[sp] - a.ratings[sp] > 0);                           // he declines
    CHECK(b.ratings[sp] > a.ratings[sp]);                                   // a little slower
    CHECK(vet->ratings[sp] - b.ratings[sp] > 0.5 * (vet->ratings[sp] - a.ratings[sp])); // not stopped
    // rehab: owed points come back faster
    Player c = *vet, d = *vet;
    c.age = d.age = 26;
    c.mark.assign(c.ratings.size(), -1.0);
    c.ratings[sp] -= 6;
    c.mark[sp] = vet->ratings[sp];
    d.ratings = c.ratings;
    d.mark = c.mark;
    WeekInputs inR = in;
    inR.recoveryMult = L.w.practiceData.at("training").at("rehab").value("recovery", 1.25);
    develop_weeks(L.w.pd, L.w.gen.prog, c, in, 4.0);
    develop_weeks(L.w.pd, L.w.gen.prog, d, inR, 4.0);
    CHECK(d.ratings[sp] > c.ratings[sp]);
}

TEST_CASE("training (#133): coaches' suggestions with a reason; the AI sets options from them and leaves yours alone")
{
    Lab L;
    Player* mine = first_of(L.w, L.A, "OL");
    REQUIRE(mine);
    REQUIRE(set_training(L.w, L.A, mine->id, "leadership").empty());
    ai_individual_training(L.w);
    CHECK(L.w.files.at(mine->id).trainFocus == "leadership"); // yours: kept
    int set = 0, all = 0, rehab = 0, maint = 0, ratingOpts = 0;
    for (const auto& t : L.w.L.teams)
        for (const Player* p : L.w.on_team(t.id, Status::Roster)) {
            ++all;
            const PlayerFile& f = L.w.files.at(p->id);
            if (f.trainFocus.empty()) continue;
            ++set;
            const TrainingOption* o = training_option(L.w, f.trainFocus);
            REQUIRE(o); // every AI pick is an option of the list (no old whole groups)
            if (p->id != mine->id) {
                CHECK_FALSE(f.trainByUser);
                CHECK(offered(L.w, *p, o->id.c_str()));
            }
            rehab += o->kind == "rehab";
            maint += o->kind == "maintenance";
            ratingOpts += o->kind == "ratings";
            if (o->kind == "position") CHECK_FALSE(f.retrainRole.empty());
            if (o->kind == "maintenance") CHECK(p->age >= 30);
            const TrainingSuggestion s = training_suggestion(L.w, t.id, *p);
            if (p->id != mine->id) CHECK(s.option == f.trainFocus);
            CHECK_FALSE(s.reason.empty());
            CHECK_FALSE(s.coach.empty());
        }
    MESSAGE("AI options: " << set << " of " << all << " (rating options " << ratingOpts << ", maintenance " << maint << ", rehab " << rehab << ")");
    CHECK(set > all / 4);
    CHECK(ratingOpts > 0);
    CHECK(maint > 0);
    // "staff" hands him back to his coaches
    CHECK(set_training(L.w, L.A, mine->id, "staff").empty());
    CHECK_FALSE(L.w.files.at(mine->id).trainByUser);
    CHECK(L.w.files.at(mine->id).trainFocus == training_suggestion(L.w, L.A, *mine).option);
}

TEST_CASE("training (#133): apply to a group; a position change's stages; the Training tab; the monthly line")
{
    Lab L;
    int ol = 0;
    for (const Status st : {Status::Roster, Status::PracticeSquad})
        for (const Player* p : L.w.on_team(L.A, st)) ol += p->group == "OL";
    CHECK(apply_training(L.w, L.A, "OL", "pass_protection") == ol);
    for (const Player* p : L.w.on_team(L.A, Status::Roster))
        if (p->group == "OL") CHECK(L.w.files.at(p->id).trainFocus == "pass_protection");
    // a position change in stages (proficiency, a 1-100 number) with an estimate
    Player* lb = first_of(L.w, L.A, "LB");
    REQUIRE(lb);
    std::string to;
    for (const auto& r : L.w.pd.group(lb->group).roles)
        if (r != lb->position) { to = r; break; }
    REQUIRE(!to.empty());
    REQUIRE(set_training(L.w, L.A, lb->id, "position_change", to).empty());
    const PositionPath pp = training_position_path(L.w, L.A, *lb);
    CHECK(pp.role == to);
    if (pp.nextStage > 0) {
        CHECK(pp.nextStage > pp.proficiency);
        CHECK(pp.weeks >= 1);
    }
    MESSAGE("position path: " << pp.proficiency << " -> " << pp.nextStage << " at " << pp.role << " in about " << pp.weeks << " weeks");
    // the tab
    Player* o = first_of(L.w, L.A, "OL");
    const Json t = training_tab(L.w, L.A, *o);
    CHECK(t.at("option") == "pass_protection");
    CHECK(t.at("ratings").size() >= 1);
    CHECK(t.at("aimed").get<std::string>().find("20 %") != std::string::npos);
    CHECK(t.contains("line"));
    CHECK(t.at("offered").size() > 3);
    CHECK(t.at("drivers").contains("development"));
    CHECK(training_tab(L.w, L.A, *lb).contains("position"));
    // the monthly line on the first development step of a month
    const int today = L.w.today;
    const CivilDate c = civil(today);
    L.w.today = day_number(c.month == 12 ? c.year + 1 : c.year, c.month == 12 ? 1 : c.month + 1, 2);
    const std::size_t before = L.w.log.size();
    training_month(L.w);
    bool line = false;
    for (std::size_t k = before; k < L.w.log.size(); ++k) line = line || (L.w.log[k].teamId == L.A && L.w.log[k].kind == "training_progress");
    L.w.today = today;
    CHECK(line);
}

TEST_CASE("training (#133): a focused rating grows clearly faster; smaller options more a rating; hard potentials hold; motor untouched [slow]")
{
    // three identical leagues; one young receiver with no option, Hands (3 ratings) and Ball tracking (1 rating)
    Lab a, b, c;
    Player* wr = nullptr;
    for (Player* p : a.w.on_team(a.A, Status::Roster))
        if (p->group == "WR" && p->age <= 25 && !a.w.injured(*p) && offered(a.w, *p, "hands") && offered(a.w, *p, "ball_tracking")) { wr = p; break; }
    REQUIRE(wr);
    const std::string id = wr->id;
    Player* other = nullptr; // a second young player for the hard-potential check (Speed)
    for (Player* p : b.w.on_team(b.A, Status::Roster))
        if (p->id != id && p->age <= 25 && !b.w.injured(*p) && offered(b.w, *p, "speed")) { other = p; break; }
    REQUIRE(other);
    for (Lab* x : {&a, &b, &c})
        for (const char* k : {"work_ethic", "professionalism", "competitiveness"}) x->w.player(id)->personality[static_cast<std::size_t>(x->w.pd.trait(k))] = 20;
    REQUIRE(set_training(a.w, a.A, id, "").empty());
    REQUIRE(set_training(b.w, b.A, id, "hands").empty());
    REQUIRE(set_training(c.w, c.A, id, "ball_tracking").empty());
    // the hard potential: speed and acceleration at their ceilings, Speed trained
    const std::size_t spd = ri(b.w, "speed"), acc = ri(b.w, "acceleration");
    other->pot[spd] = other->ratings[spd];
    other->pot[acc] = other->ratings[acc];
    REQUIRE(set_training(b.w, b.A, other->id, "speed").empty());
    const int motorIdx = b.w.pd.trait("motor");
    const int motor0 = other->personality[static_cast<std::size_t>(motorIdx)];
    const std::size_t catching = ri(a.w, "catching"), tracking = ri(a.w, "ball_tracking"), routes = ri(a.w, "short_routes");
    const double c0 = a.w.player(id)->ratings[catching], t0 = a.w.player(id)->ratings[tracking], r0 = a.w.player(id)->ratings[routes];
    for (int wk = 1; wk <= 10; ++wk) {
        for (Lab* x : {&a, &b, &c}) {
            practice_week(x->w, x->A, wk);
            development_week(x->w);
        }
        // a practice injury to him in one league only would split the runs: stop all three there
        if (a.w.injured(*a.w.player(id)) || b.w.injured(*b.w.player(id)) || c.w.injured(*c.w.player(id))) { MESSAGE("he got hurt in week " << wk); break; }
    }
    CHECK(other->ratings[spd] <= other->pot[spd] + 1e-9);
    CHECK(other->ratings[acc] <= other->pot[acc] + 1e-9);
    CHECK(other->personality[static_cast<std::size_t>(motorIdx)] == motor0); // motor is never trained
    // extra work: a 1-rating option puts more a rating than a 3-rating one (units against the no-option run)
    const auto& ua = a.w.files.at(id).practiceRatingUnits;
    const auto& ub = b.w.files.at(id).practiceRatingUnits;
    const auto& uc = c.w.files.at(id).practiceRatingUnits;
    REQUIRE(ua.size() == a.w.pd.ratings.size());
    const double extraHands = ub[catching] - ua[catching], extraTracking = uc[tracking] - ua[tracking];
    MESSAGE("extra-work units: Hands (3) " << extraHands << " on catching, Ball tracking (1) " << extraTracking);
    CHECK(extraHands > 0);
    CHECK(extraTracking > extraHands);
    // growth against the same player with no option
    const double ga = a.w.player(id)->ratings[catching] - c0, gb = b.w.player(id)->ratings[catching] - c0;
    const double ta = a.w.player(id)->ratings[tracking] - t0, tc = c.w.player(id)->ratings[tracking] - t0;
    const double ra = a.w.player(id)->ratings[routes] - r0, rb = b.w.player(id)->ratings[routes] - r0;
    MESSAGE("10 weeks: catching " << ga << " -> " << gb << " with Hands (x" << (ga > 0 ? gb / ga : 0) << "); ball tracking " << ta << " -> " << tc
                                   << " with Ball tracking (x" << (ta > 0 ? tc / ta : 0) << "); short routes " << ra << " -> " << rb << " (unfocused)");
    MESSAGE("Hands tab: " << b.w.files.at(id).trainSeasonGain << " points a rating, " << b.w.files.at(id).trainFromTraining << " from training");
    CHECK(gb > ga);
    CHECK(tc > ta);
    CHECK(rb <= ra + 1e-6);
    CHECK(b.w.files.at(id).trainFromTraining > 0);
    // the proposal's target band (#133 5b: about 1.5-2x, up to 2.5x for a grinder): measured, reported, not tuned here
    if (ga > 0) WARN((gb / ga >= 1.5 && gb / ga <= 2.5));
}
