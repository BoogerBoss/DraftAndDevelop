// A whole game: downs, distance, field position, scoring, the clock and simple play callers.
// The plays themselves are the full 11-on-11 sim (PassPlay: passes and designed runs); kicks
// (punts, field goals, extra points, kickoffs) are resolved by rolls against data in Rules for
// now. Deterministic: one Pcg32 for the game's decisions, and every play's own seed drawn from it.
#include "footballsim/curve.h"
#include "footballsim/game.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <cstdio>

#include "footballsim/hash.h"

namespace fsim {

namespace {
int half_distance(int yards, int to_goal);
} // namespace

namespace {
const int kPersonnel[6] = {10, 11, 12, 21, 13, 22};
int pick_personnel(const std::array<Scalar, 6>& mix, Scalar u)
{
    Scalar total = 0;
    for (Scalar v : mix) total += v;
    Scalar acc = 0;
    for (int i = 0; i < 6; ++i) {
        acc += mix[std::size_t(i)] / total;
        if (u < acc) return kPersonnel[i];
    }
    return 11;
}
int personnel_slot(int personnel)
{
    return personnel == 10 ? 0 : personnel == 12 ? 2 : personnel == 21 ? 3 : personnel == 13 ? 4 : personnel == 22 ? 5 : 1;
}
bool heavy_personnel(int personnel) { return personnel == 12 || personnel == 21 || personnel == 13 || personnel == 22; }

// Consistency (docs/rulebook.md section 23): a value at trait 1, 10 and 20, straight lines between.
Scalar by_trait(int trait, const std::array<Scalar, 3>& at)
{
    const Scalar c = clamp(Scalar(trait), Scalar(1), Scalar(20));
    return c <= 10 ? at[0] + (at[1] - at[0]) * (c - 1) / 9 : at[1] + (at[2] - at[1]) * (c - 10) / 10;
}
int lower(int v, int d) { return v - d < 1 ? 1 : (v - d > 99 ? 99 : v - d); } // (d < 0 raises: clutch)
// Technical and mental ratings (design 02's groups). Physical (speed, strength, balance), body,
// tendencies and hidden ratings are untouched.
void take(SkillRatings& r, int d)
{
    for (int* v : {&r.route_running, &r.catching, &r.trigger, &r.reading_offense, &r.pursuit, &r.acrobatic_catch, &r.ball_tracking,
                   &r.elusiveness, &r.break_tackle, &r.leg_drive, &r.vision, &r.ball_security, &r.tackling, &r.block_shedding, &r.hit_power,
                   &r.man_coverage, &r.press, &r.release})
        *v = lower(*v, d);
    r.each_technical_split([&](int& v) { v = lower(v, d); });
    r.each_mental_split([&](int& v) { v = lower(v, d); });
    r.each_physical_split([&](int& v) { v = lower(v, d); });
    card_take(r.card, d); // (the card)
}
void take(LinemanRatings& r, int d)
{
    for (int* v : {&r.footwork, &r.technique, &r.trigger, &r.pursuit, &r.power_moves, &r.finesse_moves, &r.anchor}) *v = lower(*v, d);
    r.each_mental_split([&](int& v) { v = lower(v, d); });
    r.each_run_split([&](int& v) { v = lower(v, d); });
    card_take(r.card, d); // (the card)
}
void take(QbRatings& r, int d)
{
    r.each_accuracy([&](int& v) { v = lower(v, d); });
    r.each_mental([&](int& v) { v = lower(v, d); });
    r.pocket = lower(r.pocket, d);
    card_take(r.card, d); // (the card)
}
// A lapse on this snap: a late reaction - his reads down (a receiver's hands too).
void lapse(SkillRatings& r, int d, int hands)
{
    r.trigger = lower(r.trigger, d);
    r.reading_offense = lower(r.reading_offense, d);
    r.catching = lower(r.catching, hands);
    card_lapse(r.card, d); // (the card)
}
void lapse(LinemanRatings& r, int d, int)
{
    r.trigger = lower(r.trigger, d);
    r.each_mental_split([&](int& v) { v = lower(v, d); });
    card_lapse(r.card, d); // (the card)
}
void lapse(QbRatings& r, int d, int)
{
    r.each_mental([&](int& v) { v = lower(v, d); });
    r.pocket = lower(r.pocket, d);
    card_lapse(r.card, d); // (the card)
}
// Screens behind the line (QB realism follow-up, Rob 2026-11-22: toward the NFL's share of throws behind
// the line): the bubble on this share of early-down calls from 3+ to go, the back's slip screen on 1st or
// 2nd and 7+ (was 0.5 and 0.5, the slip screen 2nd down only).
constexpr Scalar kBubbleCall = Scalar(0.8);
constexpr Scalar kSlipCall = Scalar(0.8);
// The game plan's dials (#74 A5; tendencies step 5): each unit's tendencies moved dial points on 1..20.
void apply_plan(Team& t)
{
    const GamePlanDials& p = t.plan;
    auto clampd = [](int d) { return d < -3 ? -3 : (d > 3 ? 3 : d); };
    const int q = clampd(p.qb), d = clampd(p.defence), c = clampd(p.carriers), r = clampd(p.returners);
    // QB: Take shots - throws deep, aggression, scramble up; throw away down.
    t.qb.throws_deep = tendency_shift(t.qb.throws_deep, q);
    t.qb.aggression = tendency_shift(t.qb.aggression, q);
    t.qb.scramble = tendency_shift(t.qb.scramble, q);
    t.qb.throw_away = tendency_shift(t.qb.throw_away, -q);
    // Defence: Gamble - aggression, ball hawk, shoots gaps, goes for sack.
    auto gamble = [&](SkillRatings& s) {
        s.aggression = tendency_shift(s.aggression, d);
        s.ball_hawk = tendency_shift(s.ball_hawk, d);
        s.shoots_gaps = tendency_shift(s.shoots_gaps, d);
    };
    for (SkillRatings& s : t.defenders) gamble(s);
    for (SkillRatings& s : t.backers) gamble(s);
    for (LinemanRatings& l : t.rush) l.goes_for_sack = tendency_shift(l.goes_for_sack, d);
    // Carriers: Fight for yards - reach for it, seeks contact (the QB's own carries too).
    auto fight = [&](SkillRatings& s) {
        s.reach_for_it = tendency_shift(s.reach_for_it, c);
        s.seeks_contact = tendency_shift(s.seeks_contact, c);
    };
    for (SkillRatings& s : t.receivers) fight(s);
    fight(t.tight_end);
    t.qb.seeks_contact = tendency_shift(t.qb.seeks_contact, c);
    // Returners: Take chances - fewer fair catches.
    t.returner.fair_catch = tendency_shift(t.returner.fair_catch, -r);
}
} // namespace

namespace {

int to_int(Scalar v) { return static_cast<int>(std::lround(v)); }

const char* kRouteName[] = {"A", "B", "X", "Y", "RB"};

} // namespace

std::string person_name(int p)
{
    if (p == kPersonQB) return "qb";
    if (p < kPersonLine) return "receiver " + std::to_string(p - kPersonReceiver);
    if (p < kPersonRush) return "line " + std::to_string(p - kPersonLine);
    if (p < kPersonDefender) return "rush " + std::to_string(p - kPersonRush);
    if (p < kPersonBacker) return "defender " + std::to_string(p - kPersonDefender);
    if (p < kPersonBenchRB) return "backer " + std::to_string(p - kPersonBacker);
    switch (p) {
    case kPersonBenchRB: return "bench back";
    case kPersonBenchWR: return "bench receiver";
    case kPersonBenchEdge: return "bench edge";
    case kPersonBenchDT: return "bench tackle";
    case kPersonBenchDB: return "bench defensive back";
    case kPersonBenchLB: return "bench linebacker";
    case kPersonBenchOL: return "bench lineman";
    case kPersonTE: return "tight end";
    case kPersonRET: return "returner";
    case kPersonQB2: return "backup qb";
    default: return p >= kPersonST0 && p < kPeople ? "special teams " + std::to_string(p - kPersonST0) : "?";
    }
}

namespace {
void fill(int& v, int to)
{
    if (v < 0) v = to;
}
} // namespace

LinemanRatings slot_blocker(const SkillRatings& s)
{
    // His blocking set: a lineman's set at his blocking, then his own card's blocking ratings where it carries them (as
    // management's blocker() maps a tight end's), and everything else his own.
    LinemanRatings l = LinemanRatings::overall(std::clamp(s.blocking, 0, 99), s.weight);
    const RatingCard& c = s.card;
    l.strength = c.get(Rating::Strength, l.strength);
    l.footwork = c.get(Rating::PassBlockFootwork, l.footwork);
    l.technique = c.get(Rating::PassBlockTechnique, l.technique);
    l.run_footwork = c.get(Rating::RunBlockFootwork, -1);
    l.run_technique = c.get(Rating::RunBlockTechnique, -1);
    l.run_power = c.get(Rating::RunBlockPower, -1);
    l.power_moves = c.get(Rating::PassBlockPower, l.power_moves);
    l.anchor = c.get(Rating::Anchor, l.anchor);
    l.lead_block = c.get(Rating::LeadBlock, -1);
    l.finesse_moves = (l.footwork + l.technique) / 2;
    l.balance = s.balance;
    l.speed = s.speed;
    l.acceleration = s.acceleration;
    l.quickness = s.quickness;
    l.change_of_direction = s.change_of_direction;
    l.trigger = s.trigger;
    l.reading_offense = s.reading_offense;
    l.presnap = s.presnap;
    l.pursuit = s.pursuit;
    l.motor = s.motor;
    l.penalties = s.penalties;
    l.scheme = s.scheme;
    l.loaf = s.loaf;
    l.consistency = s.consistency;
    l.concentration = s.concentration;
    l.clutch = s.clutch;
    l.stamina = s.stamina;
    l.recovery = s.recovery;
    l.resilience = s.resilience;
    l.toughness = s.toughness;
    l.leadership = s.leadership;
    l.injury_risk = s.injury_risk;
    l.card = s.card;
    return l;
}

void fill_unsent(SkillRatings& r)
{
    // Fallbacks first (each reads the blank as it plays today), then the ones a blank switches off.
    fill(r.zone_coverage, r.zone_r());
    fill(r.coverage_footwork, r.footwork_r());
    fill(r.flip_hips, r.flip_r());
    fill(r.reading_defense, r.reading_defense_r());
    fill(r.scheme, r.scheme_r());
    fill(r.presnap, r.presnap_r());
    const int sr = r.routes_r(0), mr = r.routes_r(1), dr = r.routes_r(2);
    fill(r.short_routes, sr);
    fill(r.medium_routes, mr);
    fill(r.deep_routes, dr);
    fill(r.pass_breakups, r.pbu_r());
    fill(r.interceptions, r.int_r());
    fill(r.recovery, r.recovery_r());
    fill(r.catch_traffic, r.traffic_r());
    fill(r.jumping, r.jump_r());
    fill(r.returns, r.returns_r());
    fill(r.hand_fighting, r.hand_r());
    for (int* v : {&r.spin, &r.dead_leg, &r.jump_cut, &r.hurdle, &r.stop_go}) fill(*v, r.elusiveness);
    for (int* v : {&r.route_squeeze, &r.stiff_arm, &r.acceleration, &r.quickness, &r.change_of_direction}) fill(*v, 75);
}

void fill_unsent(QbRatings& r)
{
    fill(r.presnap, r.presnap_r());
    fill(r.reading_defense, r.reading_defense_r());
    fill(r.progressions, r.progressions_r());
    fill(r.trigger, r.trigger_r());
    fill(r.acc_short, r.acc_short_r());
    fill(r.acc_medium, r.acc_medium_r());
    fill(r.acc_deep, r.acc_deep_r());
    fill(r.under_pressure, r.under_pressure_r());
    fill(r.release_speed, r.release_r());
    fill(r.on_run, r.on_run_r());
    fill(r.play_fake, r.play_fake_r());
    fill(r.break_sack, r.break_sack_r());
    fill(r.recovery, r.recovery_r());
    for (int* v : {&r.acceleration, &r.quickness, &r.change_of_direction}) fill(*v, 75);
}

void fill_unsent(LinemanRatings& r)
{
    fill(r.presnap, r.presnap_r());
    fill(r.recovery, r.recovery_r());
    fill(r.run_footwork, r.footwork);
    fill(r.run_technique, r.technique);
    fill(r.run_power, r.power_moves);
    fill(r.scheme, r.scheme_r());
    fill(r.speed_rush, r.speed_rush_r());
    fill(r.lead_block, r.lead_r());
    fill(r.jumping, r.jump_r());
    fill(r.tackling, r.tackle_r());
    fill(r.block_shedding, r.shed_r());
    fill(r.reading_defense, r.reading_defense_r());
    fill(r.reading_offense, r.reading_offense_r());
    for (int* v : {&r.double_teams, &r.acceleration, &r.quickness, &r.change_of_direction}) fill(*v, 75);
}

void fill_unsent(Team& t)
{
    fill_unsent(t.qb);
    fill_unsent(t.backup_qb);
    for (SkillRatings& r : t.receivers) fill_unsent(r);
    fill_unsent(t.tight_end);
    for (SkillRatings& r : t.backers) fill_unsent(r);
    for (SkillRatings& r : t.defenders) fill_unsent(r);
    fill_unsent(t.returner);
    for (SkillRatings& r : t.st_core) fill_unsent(r);
    for (SkillRatings* r : {&t.bench.rb, &t.bench.wr, &t.bench.db, &t.bench.lb}) fill_unsent(*r);
    for (LinemanRatings& r : t.line) fill_unsent(r);
    for (LinemanRatings& r : t.rush) fill_unsent(r);
    for (LinemanRatings* r : {&t.te_block, &t.fb_block, &t.bench.ol, &t.bench.edge, &t.bench.tackle}) fill_unsent(*r);
    fill(t.long_snap, 75);
}

Game::Game(const GameSetup& setup)
    : setup_(setup), rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77), day_(setup.teams),
      lapse_rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77, 0x1a95e5ULL), coach_rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77, 0xc0ac4ULL),
      pace_rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77, 0x9ace5ULL), injury_rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77, 0x1a93ULL),
      mom_rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77, 0x90e1ULL)
{
    if (setup_.fill_unsent) { // the default teams carry every rating (rulebook 33)
        for (Team& t : setup_.teams) fill_unsent(t);
        day_ = setup_.teams;
    }
    roll_form();
    for (Team& t : day_) apply_plan(t); // the game plan's dials (#74)
    // Energy at kickoff (proposal #32 section 1): min(100 - 30 x fatigue, 100 - 20 x wear), the second
    // his cap all game.
    {
        const EnergyRules& er = setup_.rules.energy;
        for (int t = 0; t < 2; ++t)
            for (int p = 0; p < kPeople; ++p) {
                const Scalar f = clamp(setup_.teams[std::size_t(t)].fatigue[std::size_t(p)], 0, 1);
                const Scalar w = clamp(setup_.teams[std::size_t(t)].wear[std::size_t(p)], 0, 1);
                PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
                pl.cap = 100 - er.wear_cap * w;
                pl.energy = pl.kickoff = pl.low = min(100 - er.kickoff_fatigue * f, pl.cap);
            }
    }
    const Rules& r = setup_.rules;
    state_.clock = r.quarter_seconds;
    state_.timeouts = {r.timeouts_per_half, r.timeouts_per_half};
    first_half_receiver_ = static_cast<int>(rng_.next_below(2));
    kickoff(first_half_receiver_);
}

// Game form (Rob 2026-11-19; proposal #31; rulebook section 23): once per player per game, on its
// own seeded stream, consistency decides whether he has an off day - a drop to his technical and
// mental ratings for the whole game. His ratings are his ceiling: nobody plays above them.
void Game::roll_form()
{
    const Rules& r = setup_.rules;
    Pcg32 form(setup_.seed * 0x9E3779B97F4A7C15ULL + 77, 0xf02aULL);
    const std::array<Scalar, 3> lo{Scalar(r.off_day_min[0]), Scalar(r.off_day_min[1]), Scalar(r.off_day_min[2])};
    const std::array<Scalar, 3> hi{Scalar(r.off_day_max[0]), Scalar(r.off_day_max[1]), Scalar(r.off_day_max[2])};
    auto roll = [&](int team, const std::string& who, int consistency) {
        if (form.next_unit() >= by_trait(consistency, r.off_day_chance)) return 0;
        const int a = static_cast<int>(std::lround(by_trait(consistency, lo)));
        const int b = static_cast<int>(std::lround(by_trait(consistency, hi)));
        const int d = a + static_cast<int>(form.next_below(static_cast<std::uint32_t>(std::max(1, b - a + 1))));
        off_days_.push_back({team, who, d});
        ++stats_[std::size_t(team)].off_days;
        return d;
    };
    for (int t = 0; t < 2; ++t) {
        Team& tm = day_[std::size_t(t)];
        if (const int d = roll(t, "qb", tm.qb.consistency)) take(tm.qb, d);
        for (int i = 0; i < 5; ++i)
            if (const int d = roll(t, "receiver " + std::to_string(i), tm.receivers[std::size_t(i)].consistency)) take(tm.receivers[std::size_t(i)], d);
        if (const int d = roll(t, "te", tm.te_block.consistency)) take(tm.te_block, d);
        if (const int d = roll(t, "fb", tm.fb_block.consistency)) take(tm.fb_block, d);
        for (int i = 0; i < 5; ++i)
            if (const int d = roll(t, "line " + std::to_string(i), tm.line[std::size_t(i)].consistency)) take(tm.line[std::size_t(i)], d);
        for (int i = 0; i < 7; ++i)
            if (const int d = roll(t, "defender " + std::to_string(i), tm.defenders[std::size_t(i)].consistency)) take(tm.defenders[std::size_t(i)], d);
        for (int i = 0; i < 2; ++i)
            if (const int d = roll(t, "backer " + std::to_string(i), tm.backers[std::size_t(i)].consistency)) take(tm.backers[std::size_t(i)], d);
        for (int i = 0; i < 4; ++i)
            if (const int d = roll(t, "rush " + std::to_string(i), tm.rush[std::size_t(i)].consistency)) take(tm.rush[std::size_t(i)], d);
    }
    // The coaches (Rob 2026-11-20; section 26): an off game from consistency, on the same table, x
    // coach_scale on their dials - after the players, so their rolls don't move.
    for (int t = 0; t < 2; ++t) {
        const Team& tm = setup_.teams[std::size_t(t)];
        for (int h = 0; h < 3; ++h) {
            const int cons = h == 0 ? tm.hc.consistency : h == 1 ? tm.oc.consistency : tm.dc.consistency;
            if (form.next_unit() >= by_trait(cons, r.off_day_chance)) continue;
            const int a = static_cast<int>(std::lround(by_trait(cons, lo)));
            const int b = static_cast<int>(std::lround(by_trait(cons, hi)));
            const int d = a + static_cast<int>(form.next_below(static_cast<std::uint32_t>(std::max(1, b - a + 1))));
            coach_off_[std::size_t(t)][std::size_t(h)] = static_cast<int>(std::lround(Scalar(d) * r.coach_scale));
            if (h == 0) stats_[std::size_t(t)].coach_off = coach_off_[std::size_t(t)][std::size_t(h)];
        }
    }
    // The tight end (#34 step 2b; rolled last so the others' rolls don't move).
    for (int t = 0; t < 2; ++t) {
        Team& tm = day_[std::size_t(t)];
        if (const int d = roll(t, "tight end", tm.tight_end.consistency)) take(tm.tight_end, d);
    }
    // The returner and the special-teams core (backlog #48; rolled last for the same reason).
    for (int t = 0; t < 2; ++t) {
        Team& tm = day_[std::size_t(t)];
        if (const int d = roll(t, "returner", tm.returner.consistency)) take(tm.returner, d);
        for (int k = 0; k < 8; ++k)
            if (const int d = roll(t, "special teams " + std::to_string(k), tm.st_core[std::size_t(k)].consistency)) take(tm.st_core[std::size_t(k)], d);
    }
}

// This snap (rulebook section 23). Clutch in a big moment - the 4th quarter's last 5 minutes within
// 8 points, overtime, a playoff game - moves his technical and mental ratings by (clutch - 10.5) /
// 9.5 x Rules::clutch_shift points: up for the clutch, down for the rest (the one exception to
// "his ratings are his ceiling"). Then each player lapses with chance
// Rules::lapse_rate by concentration: a late reaction, his reads down. Lapses roll on their own
// stream, so the play calls don't move.
void Game::snap_conditions(PassSetup& s, int offense)
{
    const Rules& r = setup_.rules;
    const int lead = state_.score[std::size_t(offense)] - state_.score[std::size_t(1 - offense)];
    s.big_moment = setup_.playoff || state_.quarter >= 5 || (state_.quarter == 4 && state_.clock < 300 * setup_.rules.time_scale() && std::abs(lead) <= 8);
    // The drop (negative: a lift) for his clutch.
    auto comp = [&](int clutch) { return -static_cast<int>(std::lround(r.clutch_shift * (Scalar(std::clamp(clutch, 1, 20)) - Scalar(10.5)) / Scalar(9.5))); };
    int n = 0;
    // The game plan (section 28): busts (lapses) x (1 - plan_lapse x edge) for each side.
    const int d = 1 - offense;
    const Scalar edge_o = clamp((Scalar(plan_rating(offense, true)) - 50) / 50, -1, 1);
    const Scalar edge_d = clamp((Scalar(plan_rating(d, false)) - 50) / 50, -1, 1);
    // #90: against the momentum, lapses x(1 + lapse_k x level).
    const MomentumRules& mr = r.momentum;
    auto mom_k = [&](int t) { return mr.on ? 1 + mr.lapse_k * Scalar(std::max(0, -team_level(t))) : Scalar(1); };
    Scalar plan_k = (1 - r.plan_lapse * edge_o) * mom_k(offense);
    auto each = [&](auto& rr, int hands) {
        if (s.big_moment) take(rr, comp(rr.clutch));
        // #184 item 138 (concentration cut 2026-12-08): no per-snap lapse (the plan and momentum keep their other effects).
        (void)hands;
        (void)plan_k;
    };
    each(s.qb, 0);
    for (auto& x : s.receivers) each(x, r.lapse_hands_drop);
    for (auto& x : s.line) each(x, 0);
    each(s.te_block, 0);
    each(s.fb_block, 0);
    plan_k = (1 - r.plan_lapse * edge_d) * mom_k(d);
    for (auto& x : s.defenders) each(x, 0);
    for (auto& x : s.backers) each(x, 0);
    for (auto& x : s.rush) each(x, 0);
    // ... and the pre-snap read: the QB's chance to spot a disguise + plan_presnap x the offence's
    // edge; the defence's disguise quality 0.5 + 0.5 x its edge.
    s.plan_presnap = r.plan_presnap * edge_o;
    s.disguise_quality = Scalar(0.5) + Scalar(0.5) * edge_d;
    // Influence (section 28): each side's penalties x (1 - influence_fouls x edge), the edge from
    // 0.6 x the head coach + 0.4 x the position coach.
    auto inf_k = [&](int t, bool off_side) {
        const CoachingContext& c = setup_.teams[std::size_t(t)].coaching;
        const Scalar v = Scalar(0.6) * Scalar(c.influence_hc) + Scalar(0.4) * Scalar(off_side ? c.influence_off : c.influence_def);
        return 1 - r.influence_fouls * clamp((v - 50) / 50, -1, 1);
    };
    // #90: against the momentum, the side's fouls x(1 + foul_k x level) (never cleaner than he is).
    auto foul_m = [&](int t) { return mr.on ? 1 + mr.foul_k * Scalar(std::max(0, -team_level(t))) : Scalar(1); };
    const Scalar ko = inf_k(offense, true) * foul_m(offense), kd = inf_k(d, false) * foul_m(d);
    s.foul_rates.pass_holding_called *= ko;
    s.foul_rates.run_holding *= ko;
    s.foul_rates.opi *= ko;
    s.foul_rates.opi_rub *= ko;
    s.foul_rates.coverage_holding *= kd;
    s.foul_rates.dpi *= kd;
    s.lapses = n;
    stats_[std::size_t(offense)].lapses += n;
}

// ---------------------------------------------------------------------------------------------
// Energy (Rob 2026-11-20; proposal #32 section 1; energy.h; docs/rulebook.md section 25).

int Game::stamina_of(int t, int p) const
{
    const Team& tm = day_[std::size_t(t)];
    if (p == kPersonQB) return tm.qb.stamina;
    if (p == kPersonQB2) return tm.backup_qb.stamina;
    if (p < kPersonLine) return tm.receivers[std::size_t(p - kPersonReceiver)].stamina;
    if (p < kPersonRush) return tm.line[std::size_t(p - kPersonLine)].stamina;
    if (p < kPersonDefender) return tm.rush[std::size_t(p - kPersonRush)].stamina;
    if (p < kPersonBacker) return tm.defenders[std::size_t(p - kPersonDefender)].stamina;
    if (p < kPersonBenchRB) return tm.backers[std::size_t(p - kPersonBacker)].stamina;
    switch (p) {
    case kPersonBenchRB: return tm.bench.rb.stamina;
    case kPersonBenchWR: return tm.bench.wr.stamina;
    case kPersonBenchEdge: return tm.bench.edge.stamina;
    case kPersonBenchDT: return tm.bench.tackle.stamina;
    case kPersonBenchDB: return tm.bench.db.stamina;
    case kPersonBenchOL: return tm.bench.ol.stamina;
    case kPersonTE: return tm.tight_end.stamina;
    case kPersonRET: return tm.returner.stamina;
    default: return p >= kPersonST0 && p < kPeople ? tm.st_core[std::size_t(p - kPersonST0)].stamina : tm.bench.lb.stamina;
    }
}

// #89 C: energy back between plays reads recovery (stamina until supplied).
int Game::recovery_of(int t, int p) const
{
    const Team& tm = day_[std::size_t(t)];
    if (p == kPersonQB) return tm.qb.recovery_r();
    if (p == kPersonQB2) return tm.backup_qb.recovery_r();
    if (p < kPersonLine) return tm.receivers[std::size_t(p - kPersonReceiver)].recovery_r();
    if (p < kPersonRush) return tm.line[std::size_t(p - kPersonLine)].recovery_r();
    if (p < kPersonDefender) return tm.rush[std::size_t(p - kPersonRush)].recovery_r();
    if (p < kPersonBacker) return tm.defenders[std::size_t(p - kPersonDefender)].recovery_r();
    if (p < kPersonBenchRB) return tm.backers[std::size_t(p - kPersonBacker)].recovery_r();
    switch (p) {
    case kPersonBenchRB: return tm.bench.rb.recovery_r();
    case kPersonBenchWR: return tm.bench.wr.recovery_r();
    case kPersonBenchEdge: return tm.bench.edge.recovery_r();
    case kPersonBenchDT: return tm.bench.tackle.recovery_r();
    case kPersonBenchDB: return tm.bench.db.recovery_r();
    case kPersonBenchOL: return tm.bench.ol.recovery_r();
    case kPersonTE: return tm.tight_end.recovery_r();
    case kPersonRET: return tm.returner.recovery_r();
    default: return p >= kPersonST0 && p < kPeople ? tm.st_core[std::size_t(p - kPersonST0)].recovery_r() : tm.bench.lb.recovery_r();
    }
}

// Who plays this snap, and their ratings at their energy. Each backup takes at most one slot: the
// tiredest starter in his group who's below Rules::energy.out_at (or already out) if the backup is
// 10 fresher - the starter then stays out until he's back to back_at - else the starter furthest over
// his slot's planned share of the snaps, if the backup is fresh. The swing lineman comes in only for
// a lineman under ol_out_at, who stays out until ol_back_at. QBs don't rotate.
void Game::prepare_snap(PassSetup& s, int o)
{
    const int d = 1 - o;
    const EnergyRules& er = setup_.rules.energy;
    Lineup off, def;
    for (int i = 0; i < 5; ++i) {
        off.rec[std::size_t(i)] = kPersonReceiver + i;
        off.line[std::size_t(i)] = kPersonLine + i;
    }
    for (int k = 0; k < 4; ++k) def.rush[std::size_t(k)] = kPersonRush + k;
    for (int k = 0; k < 7; ++k) def.def[std::size_t(k)] = kPersonDefender + k;
    for (int k = 0; k < 2; ++k) def.backers[std::size_t(k)] = kPersonBacker + k;
    // #93: the tent's calls, then the hurt out of the lineup - the depth chart's next man in each spot: his group's
    // bench man, then the next group over or the special-teams core (receivers, backs, defensive backs, linebackers).
    // Nobody healthy left: the hurt man plays on (a stand-in would need a deeper roster than the sim keeps).
    tent_check();
    std::array<bool, 2> fill_wr{}, fill_rb{}, fill_ol{}, fill_edge{}, fill_dt{}, fill_db{}, fill_lb{}; // (a bench man went in for a hurt one)
    {
        const std::initializer_list<int> core{kPersonST0, kPersonST0 + 1, kPersonST0 + 2, kPersonST0 + 3,
                                              kPersonST0 + 4, kPersonST0 + 5, kPersonST0 + 6, kPersonST0 + 7};
        std::vector<int> wr{kPersonBenchWR, kPersonBenchRB}, rb{kPersonBenchRB, kPersonBenchWR}, db{kPersonBenchDB}, lb{kPersonBenchLB};
        for (int c : core) {
            wr.push_back(c);
            rb.push_back(c);
            db.push_back(c);
            lb.push_back(c);
        }
        db.push_back(kPersonBenchLB);
        lb.push_back(kPersonBenchDB);
        auto fill_v = [&](int t, std::initializer_list<int*> slots, const std::vector<int>& extra, bool& used) {
            std::vector<int> on;
            const Lineup& L = t == o ? off : def;
            for (int v : L.rec) on.push_back(v);
            for (int v : L.line) on.push_back(v);
            for (int v : L.rush) on.push_back(v);
            for (int v : L.def) on.push_back(v);
            for (int v : L.backers) on.push_back(v);
            for (int* sl : slots) {
                if (!unavailable(t, *sl)) continue;
                for (int c : extra) {
                    if (unavailable(t, c) || std::find(on.begin(), on.end(), c) != on.end()) continue;
                    *sl = c;
                    on.push_back(c);
                    used = true;
                    break;
                }
            }
        };
        if (unavailable(o, kPersonQB)) off.qb = kPersonQB2;
        fill_v(o, {&off.rec[0], &off.rec[1], &off.rec[2], &off.rec[3]}, wr, fill_wr[0]);
        fill_v(o, {&off.rec[4]}, rb, fill_rb[0]);
        fill_v(o, {&off.line[0], &off.line[1], &off.line[2], &off.line[3], &off.line[4]}, {kPersonBenchOL}, fill_ol[0]);
        fill_v(d, {&def.rush[0], &def.rush[3]}, {kPersonBenchEdge, kPersonBenchDT}, fill_edge[1]);
        fill_v(d, {&def.rush[1], &def.rush[2]}, {kPersonBenchDT, kPersonBenchEdge}, fill_dt[1]);
        fill_v(d, {&def.def[0], &def.def[1], &def.def[2], &def.def[3], &def.def[5], &def.def[6]}, db, fill_db[1]);
        fill_v(d, {&def.def[4], &def.backers[0], &def.backers[1]}, lb, fill_lb[1]);
    }
    if (er.on) {
        for (auto& team : load_)
            for (int p = 0; p < kPeople; ++p) {
                PlayerLoad& pl = team[std::size_t(p)];
                const bool ol = p >= kPersonLine && p < kPersonRush;
                if (pl.out && pl.energy >= (ol ? er.ol_back_at : er.back_at)) pl.out = false;
            }
        auto rotate = [&](std::array<PlayerLoad, kPeople>& L, int snaps, int backup, std::initializer_list<int*> slots, Scalar share,
                          Scalar out_at) {
            int* pick = nullptr;
            Scalar lowest = 1e9;
            for (int* sl : slots) {
                const PlayerLoad& pl = L[std::size_t(*sl)];
                if ((pl.out || pl.energy < out_at) && pl.energy < lowest) {
                    lowest = pl.energy;
                    pick = sl;
                }
            }
            // #93: a backup who's hurt, or already in for a hurt man, doesn't rotate in.
            for (int v : off.rec) if (v == backup) return;
            for (int v : off.line) if (v == backup) return;
            for (int v : def.rush) if (v == backup) return;
            for (int v : def.def) if (v == backup) return;
            for (int v : def.backers) if (v == backup) return;
            if (unavailable(&L == &load_[std::size_t(o)] ? o : d, backup)) return;
            if (pick && L[std::size_t(backup)].energy > lowest + 10) {
                L[std::size_t(*pick)].out = true;
                *pick = backup;
                return;
            }
            if (share >= 1) return; // no planned rotation (the line)
            Scalar over = 0;
            pick = nullptr;
            for (int* sl : slots) {
                const Scalar have = snaps > 0 ? Scalar(L[std::size_t(*sl)].snaps) / Scalar(snaps) : Scalar(0);
                if (have - share > over) {
                    over = have - share;
                    pick = sl;
                }
            }
            if (pick && L[std::size_t(backup)].energy >= er.fresh) *pick = backup;
        };
        auto& lo = load_[std::size_t(o)];
        auto& ld = load_[std::size_t(d)];
        const int os = unit_snaps_[std::size_t(o)][0], ds = unit_snaps_[std::size_t(d)][1];
        // The backs (#34 the back): a passing-down back on 3rd and 5+, else the starter's share from his
        // stamina (or management's), and the usual tired-man swap.
        const Team& OT = day_[std::size_t(o)];
        auto pass_down = [](const SkillRatings& r) { return Scalar(0.4) * Scalar(r.catching) + Scalar(0.3) * Scalar(r.route_running) + Scalar(0.3) * Scalar(r.blocking); };
        const bool passing_down = state_.down >= 3 && state_.distance >= 5;
        const bool bench_third = OT.third_down_back == 1 || (OT.third_down_back < 0 && pass_down(OT.bench.rb) > pass_down(OT.receivers[4]) + 3);
        const bool rb_free = !unavailable(o, kPersonBenchRB) && std::find(off.rec.begin(), off.rec.end(), int(kPersonBenchRB)) == off.rec.end();
        if (passing_down && bench_third && rb_free && !unavailable(o, kPersonReceiver + 4) && lo[std::size_t(kPersonBenchRB)].energy >= er.out_at)
            off.rec[4] = kPersonBenchRB;
        else {
            const Scalar share_rb = OT.rb_share >= 0 ? clamp(Scalar(OT.rb_share) / 100, Scalar(0), Scalar(1))
                                                     : clamp(er.share_rb + Scalar(0.012) * Scalar(OT.receivers[4].stamina - 75), Scalar(0.35), Scalar(0.95));
            rotate(lo, os, kPersonBenchRB, {&off.rec[4]}, share_rb, er.out_at);
        }
        rotate(lo, os, kPersonBenchWR, {&off.rec[0], &off.rec[1], &off.rec[2], &off.rec[3]}, er.share_wr, er.out_at);
        rotate(lo, os, kPersonBenchOL, {&off.line[0], &off.line[1], &off.line[2], &off.line[3], &off.line[4]}, 1, er.ol_out_at);
        rotate(ld, ds, kPersonBenchEdge, {&def.rush[0], &def.rush[3]}, er.share_edge, er.out_at);
        rotate(ld, ds, kPersonBenchDT, {&def.rush[1], &def.rush[2]}, er.share_dt, er.out_at);
        rotate(ld, ds, kPersonBenchDB, {&def.def[0], &def.def[1], &def.def[2], &def.def[3], &def.def[5], &def.def[6]}, er.share_db, er.out_at);
        rotate(ld, ds, kPersonBenchLB, {&def.def[4], &def.backers[0], &def.backers[1]}, er.share_lb, er.out_at);
    }
    // The tight end (#34 step 2b) takes the tight end's slot whenever one is on the field (no bench
    // tight end: he doesn't rotate).
    const bool te_out = unavailable(o, kPersonTE); // #93: hurt - the receiver in his slot plays it, on his own blocking (F21)
    if (s.personnel != 10 && !te_out) off.rec[s.te_side > 0 ? 1 : 2] = kPersonTE;
    const Team& T = day_[std::size_t(o)];
    const Team& D = day_[std::size_t(d)];
    auto skill = [](const Team& tm, int p) -> SkillRatings {
        if (p < kPersonLine) return tm.receivers[std::size_t(p - kPersonReceiver)];
        if (p >= kPersonDefender && p < kPersonBacker) return tm.defenders[std::size_t(p - kPersonDefender)];
        if (p >= kPersonBacker && p < kPersonBenchRB) return tm.backers[std::size_t(p - kPersonBacker)];
        switch (p) {
        case kPersonBenchRB: return tm.bench.rb;
        case kPersonBenchWR: return tm.bench.wr;
        case kPersonBenchDB: return tm.bench.db;
        case kPersonTE: return tm.tight_end;
        case kPersonBenchLB: return tm.bench.lb;
        default: return p >= kPersonST0 && p < kPeople ? tm.st_core[std::size_t(p - kPersonST0)] : tm.bench.lb;
        }
    };
    auto energy = [&](int t, int p) { return load_[std::size_t(t)][std::size_t(p)].energy; };
    s.qb = off.qb == kPersonQB2 ? T.backup_qb : T.qb;
    if (er.on) tire(s.qb, energy(o, off.qb), er);
    for (int i = 0; i < 5; ++i) {
        s.receivers[std::size_t(i)] = skill(T, off.rec[std::size_t(i)]);
        s.line[std::size_t(i)] = off.line[std::size_t(i)] == kPersonBenchOL ? T.bench.ol : T.line[std::size_t(i)];
        if (!er.on) continue;
        tire(s.receivers[std::size_t(i)], energy(o, off.rec[std::size_t(i)]), er);
        tire(s.line[std::size_t(i)], energy(o, off.line[std::size_t(i)]), er);
    }
    // The tight end and fullback block with their own ratings, at the energy of the man in their slot.
    // (Audit F21, 2026-12-09: with the tight end hurt, the man in his slot blocks with his own ratings - it was the
    // tight end's less 10.)
    s.te_block = te_out ? slot_blocker(skill(T, off.rec[s.te_side > 0 ? 1 : 2])) : T.te_block;
    s.fb_block = T.fb_block;
    if (er.on) {
        tire(s.te_block, energy(o, off.rec[s.te_side > 0 ? 1 : 2]), er);
        tire(s.fb_block, energy(o, off.rec[s.te_side > 0 ? 2 : 1]), er);
    }
    for (int k = 0; k < 4; ++k) {
        const int p = def.rush[std::size_t(k)];
        s.rush[std::size_t(k)] = p == kPersonBenchEdge ? D.bench.edge : p == kPersonBenchDT ? D.bench.tackle : D.rush[std::size_t(k)];
        if (er.on) tire(s.rush[std::size_t(k)], energy(d, p), er);
    }
    for (int k = 0; k < 7; ++k) {
        s.defenders[std::size_t(k)] = skill(D, def.def[std::size_t(k)]);
        if (er.on) tire(s.defenders[std::size_t(k)], energy(d, def.def[std::size_t(k)]), er);
    }
    for (int k = 0; k < 2; ++k) {
        s.backers[std::size_t(k)] = skill(D, def.backers[std::size_t(k)]);
        if (er.on) tire(s.backers[std::size_t(k)], energy(d, def.backers[std::size_t(k)]), er);
    }
    // #93: playing hurt - the ratings his injury touches.
    hurt_dip(o, off.qb, s.qb);
    for (int i = 0; i < 5; ++i) {
        hurt_dip(o, off.rec[std::size_t(i)], s.receivers[std::size_t(i)]);
        hurt_dip(o, off.line[std::size_t(i)], s.line[std::size_t(i)]);
    }
    for (int k = 0; k < 4; ++k) hurt_dip(d, def.rush[std::size_t(k)], s.rush[std::size_t(k)]);
    for (int k = 0; k < 7; ++k) hurt_dip(d, def.def[std::size_t(k)], s.defenders[std::size_t(k)]);
    for (int k = 0; k < 2; ++k) hurt_dip(d, def.backers[std::size_t(k)], s.backers[std::size_t(k)]);
    // Resilience: a dip still running takes his technical and mental ratings down.
    {
        auto pts = [&](int p) { return dip_snaps_[std::size_t(o)][std::size_t(p)] > 0 ? dip_pts_[std::size_t(o)][std::size_t(p)] : 0; };
        if (const int dq = pts(off.qb)) take(s.qb, dq);
        for (int i = 0; i < 5; ++i)
            if (const int dr = pts(off.rec[std::size_t(i)])) take(s.receivers[std::size_t(i)], dr);
    }
    off_lineup_ = off;
    def_lineup_ = def;
    lineup_offense_ = o;
}

// After a play: each man on the field pays what he did (play_cost), then everyone gets some back -
// the 22 on the field the between-snaps amount (less in a hurry-up), everyone else the sideline's.
void Game::energy_play(const PassReport& rep, bool hurry)
{
    const EnergyRules& er = setup_.rules.energy;
    if (!er.on) return;
    const int o = lineup_offense_, d = 1 - o;
    std::array<std::array<bool, kPeople>, 2> on{};
    auto charge = [&](int t, int p, const BodyEffort& e) {
        PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
        const Scalar c = play_cost(e, stamina_of(t, p), er);
        pl.energy = max(Scalar(0), pl.energy - c);
        pl.workload += c;
        pl.low = min(pl.low, pl.energy);
        pl.engagements += e.engagements;
        pl.falls += e.falls;
        on[std::size_t(t)][std::size_t(p)] = true;
    };
    charge(o, off_lineup_.qb, rep.effort[0]);
    for (int i = 0; i < 5; ++i) charge(o, off_lineup_.rec[std::size_t(i)], rep.effort[std::size_t(1 + i)]);
    for (int i = 0; i < 5; ++i) charge(o, off_lineup_.line[std::size_t(i)], rep.effort[std::size_t(6 + i)]);
    for (int k = 0; k < 4; ++k) charge(d, def_lineup_.rush[std::size_t(k)], rep.effort[std::size_t(11 + k)]);
    for (int k = 0; k < 7; ++k) charge(d, def_person(rep, k), rep.effort[std::size_t(15 + k)]);
    for (int t = 0; t < 2; ++t)
        for (int p = 0; p < kPeople; ++p) {
            PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
            const Scalar amount = on[std::size_t(t)][std::size_t(p)] ? (hurry ? er.hurry_recovery : er.field_recovery) : er.bench_recovery;
            pl.energy = min(pl.cap, pl.energy + amount * recovery_scale(stamina_of(t, p), recovery_of(t, p), pl.workload, er));
        }
}

// Who played defender slot k (section 30): a linebacker (base, the nickel's 3), the big nickel's third
// safety (the sixth defensive back, in 2) or the slot's own man.
int Game::def_person(const PassReport& rep, int k) const
{
    const bool nickel = rep.package == DefPackage::Nickel || rep.package == DefPackage::BigNickel;
    if (nickel && rep.nickel_lb_left && (k == 2 || k == 3)) {
        // The linebacker on the left (#34 step 2b): backer 1 in slot 2, the nickel (or the third
        // safety) in slot 3.
        if (k == 2) return def_lineup_.backers[1];
        return rep.package == DefPackage::BigNickel ? def_lineup_.def[3] : def_lineup_.def[2];
    }
    if ((k == 2 || k == 3) && rep.linebackers[std::size_t(k)]) return def_lineup_.backers[std::size_t(k - 2)];
    if (k == 2 && rep.package == DefPackage::BigNickel) return def_lineup_.def[3];
    return def_lineup_.def[std::size_t(k)];
}

// Snaps (Rob 2026-11-20; proposal #26): each man on the field a snap, and a snap in the role he lined
// up in; each unit a snap.
// Style stats (#74 A6): what each man's choices showed on this play.
void Game::style_play(const PassReport& rep)
{
    const int o = lineup_offense_, d = 1 - o;
    auto& off = style_[std::size_t(o)];
    auto& def = style_[std::size_t(d)];
    if (!rep.run || rep.scramble) {
        StyleLine& q = off[std::size_t(off_lineup_.qb)];
        ++q.dropbacks;
        q.scrambles += rep.scramble;
        q.throwaways += rep.thrown_away;
        if (!rep.thrown_away && !rep.scramble && rep.target >= 0 && rep.time_to_throw > 0) {
            ++q.throws;
            q.throw_depth += rep.throw_depth;
            q.time_to_throw += rep.time_to_throw;
        }
        if (rep.target >= 0 && !rep.thrown_away && rep.covered_by >= 0 && rep.covered_by < 7) {
            StyleLine& c = def[std::size_t(def_person(rep, rep.covered_by))];
            ++c.targets_allowed;
            c.big_plays_allowed += rep.outcome == PassOutcome::Complete && rep.yards >= 20;
        }
    } else if (!rep.qb_keep) {
        StyleLine& b = off[std::size_t(off_lineup_.rec[4])];
        ++b.carries;
        b.outside_runs += rep.bounced;
        if (rep.contact_yards > -1e-9) b.before_contact += rep.contact_yards;
    }
    // (Interceptions are credited where the game counts one: not on a two-point try, nor on a play a
    // penalty wipes out - the interception branch of apply.)
    for (int k = 0; k < 7; ++k) def[std::size_t(def_person(rep, k))].missed_tackles += rep.def_missed[std::size_t(k)];
    if (rep.fumbled && rep.ff_by >= 0 && rep.ff_by < 7) ++def[std::size_t(def_person(rep, rep.ff_by))].forced_fumbles;
}

// ---------------------------------------------------------------------------------------------
// The play record (#14 A1).
const char* to_string(PlayKind k)
{
    static const char* const names[] = {"pass", "run", "scramble", "sack", "kneel", "spike", "punt", "field goal", "extra point",
                                        "two-point try", "kickoff", "onside kick", "fake", "no play"};
    return names[static_cast<int>(k)];
}

std::size_t Game::begin_record(PlayKind kind, int offense)
{
    PlayRecord p;
    const int o = offense >= 0 ? offense : state_.offense, d = 1 - o;
    p.kind = kind;
    p.momentum = std::int8_t(momentum_level()); // #90
    p.meter = std::int8_t(std::lround(meter_));
    p.quarter = std::uint8_t(state_.quarter);
    p.offense = std::uint8_t(o);
    p.down = std::uint8_t(state_.down);
    p.distance = std::uint8_t(std::clamp(state_.distance, 0, 255));
    p.yardline = std::uint8_t(std::clamp(state_.yardline, 0, 100));
    p.timeouts_off = std::uint8_t(state_.timeouts[std::size_t(o)]);
    p.timeouts_def = std::uint8_t(state_.timeouts[std::size_t(d)]);
    p.score_off = std::uint8_t(std::clamp(state_.score[std::size_t(o)], 0, 255));
    p.score_def = std::uint8_t(std::clamp(state_.score[std::size_t(d)], 0, 255));
    p.clock = std::int16_t(std::clamp(to_int(state_.clock * 10), 0, 32767));
    if (!plays_.empty()) {
        PlayRecord& prev = plays_.back();
        prev.next_offense = p.offense;
        prev.next_down = p.down;
        prev.next_distance = p.distance;
        prev.next_yardline = p.yardline;
    }
    plays_.push_back(p);
    return plays_.size() - 1;
}

// A scrimmage snap's detail from its report (the people through this snap's lineups).
void Game::record_snap(PlayRecord& p, const PassReport& rep, const PassSetup& s, int g)
{
    auto dp = [&](int who) -> std::int8_t {
        if (who < 0) return -1;
        return std::int8_t(who < 7 ? def_person(rep, who) : def_lineup_.rush[std::size_t(who - 7)]);
    };
    auto rp = [&](int who) -> std::int8_t { // pressure_by / sacked_by: 0-3 a down lineman, 4-10 a defender
        if (who < 0) return -1;
        return std::int8_t(who < 4 ? def_lineup_.rush[std::size_t(who)] : def_person(rep, who - 4));
    };
    auto tenths = [](Scalar v) { return std::int16_t(std::clamp(to_int(v * 10), -32000, 32000)); };
    const Coverage c = s.coverage;
    p.personnel = std::uint8_t(s.personnel);
    p.play_id = std::int8_t(s.run >= 0 ? -1 : s.play);
    p.run_id = std::int8_t(s.run);
    p.box = std::uint8_t(rep.box_count);
    p.rushers = std::uint8_t(rep.rushers);
    p.blitz = rep.rushers >= 5;
    p.coverage = std::uint8_t(c);
    p.man = c == Coverage::Cover1 || c == Coverage::Man2 || c == Coverage::Cover0;
    p.shell = std::uint8_t(c == Coverage::Cover0 ? 0
                           : (c == Coverage::Cover1 || c == Coverage::Cover3 || c == Coverage::Cover3Match || c == Coverage::FireZone) ? 1
                                                                                                                                   : 2);
    p.under_center = rep.under_center;
    p.play_action = s.run < 0 && playbook()[std::size_t(s.play) % playbook().size()].fake > 0;
    p.motion = rep.motion;
    for (int i = 0; i < 5; ++i) p.eligible[std::size_t(i)] = std::int8_t(off_lineup_.rec[std::size_t(i)]);
    p.routes = rep.route_mask;
    const std::int8_t qb = std::int8_t(off_lineup_.qb);
    const bool dropback = rep.outcome != PassOutcome::Run || rep.scramble;
    const bool thrown = rep.outcome == PassOutcome::Complete || rep.outcome == PassOutcome::Incomplete || rep.outcome == PassOutcome::Interception;
    if (dropback) p.passer = qb;
    if (thrown && rep.target >= 0 && rep.target < 5 && !rep.thrown_away) p.target = p.eligible[std::size_t(rep.target)];
    if (rep.outcome == PassOutcome::Run) p.carrier = (rep.scramble || rep.qb_keep || rep.sneak) ? qb : p.eligible[4];
    else if (rep.outcome == PassOutcome::Complete) p.carrier = p.target;
    else if (rep.outcome == PassOutcome::Sack) p.carrier = qb;
    p.tackler = dp(rep.tackle_by);
    // #90: a big hit - the tackle jolted the ball carrier (any of the offence's skill players) over big_hit_jolt.
    if (p.tackler >= 0 && !rep.touchdown) {
        Scalar j = 0;
        for (int k = 0; k < 6; ++k) j = max(j, rep.effort[std::size_t(k)].jolt);
        p.big_hit = j >= setup_.rules.momentum.big_hit_jolt;
    }
    p.assist = dp(rep.assist_by);
    p.covered_by = thrown && rep.covered_by >= 0 ? dp(rep.covered_by) : std::int8_t(-1);
    p.pressurer = rep.pressured ? rp(rep.pressure_by) : std::int8_t(-1);
    p.sacker = rep.outcome == PassOutcome::Sack ? rp(rep.sacked_by) : std::int8_t(-1);
    p.interceptor = rep.outcome == PassOutcome::Interception ? dp(rep.intercepted_by) : std::int8_t(-1);
    p.forced_fumble = rep.fumbled && rep.ff_by >= 0 && rep.ff_by < 7 ? dp(rep.ff_by) : std::int8_t(-1);
    p.breakup = dp(rep.pbu_by);
    // Pass detail.
    if (thrown) {
        p.air_yards = tenths(rep.outcome == PassOutcome::Complete ? rep.air_yards : rep.throw_depth);
        p.time_to_throw = rep.time_to_throw >= 0 ? tenths(rep.time_to_throw) : std::int16_t(-1);
        p.sep_throw = rep.separation_now >= 0 ? tenths(rep.separation_now / kMetresPerYard) : std::int16_t(-1);
        p.sep_catch = rep.separation_catch >= 0 ? tenths(rep.separation_catch / kMetresPerYard) : std::int16_t(-1);
        p.read_step = std::int8_t(rep.read_step);
        p.contested = rep.contested;
        p.dropped = rep.dropped;
        p.throwaway = rep.thrown_away;
        p.blind = rep.blind;
        p.completed = rep.outcome == PassOutcome::Complete;
        if (p.completed) p.yac = std::int16_t(g * 10 - p.air_yards);
        // #110 layer B: the route, the throw, where it was caught or came down.
        p.route = std::int8_t(rep.route);
        if (rep.intended >= 0 && rep.intended < 5) p.intended = p.eligible[std::size_t(rep.intended)];
        p.throw_type = std::int8_t(rep.throw_type);
        p.throw_reason = std::uint8_t(rep.throw_reason);
        p.catch_y = tenths(rep.catch_y / kMetresPerYard);
    }
    if (rep.crossed) {
        p.crossed = true;
        p.cross_y = tenths(rep.cross_y / kMetresPerYard);
    }
    p.first_down_at = rep.first_down_at >= 0 ? tenths(rep.first_down_at / kMetresPerYard) : std::int16_t(-1);
    p.moves = rep.moves;
    for (int m = 0; m < 3; ++m)
        if (rep.moves_won[std::size_t(m)]) p.moves_won = std::uint8_t(p.moves_won | (1u << m));
    p.pressured = rep.pressured;
    // Run detail.
    if (rep.outcome == PassOutcome::Run) {
        p.before_contact = tenths(rep.contact_yards);
        p.after_contact = std::int16_t(g * 10 - p.before_contact);
        p.bounced = rep.bounced;
        p.stuffed = g <= 0;
    }
    int missed = 0;
    for (int k = 0; k < 7; ++k) {
        const int n = rep.def_missed[std::size_t(k)];
        missed += n;
        for (int j = 0; j < n; ++j)
            for (auto& m : p.missed_by)
                if (m < 0) {
                    m = dp(k);
                    break;
                }
    }
    p.missed = std::uint8_t(std::min(missed, 255));
    // The line at 2.5 s (a dropback still going then).
    if (dropback && rep.rush_depth_25[0] > -98) {
        p.line_25 = true;
        for (int k = 0; k < 4; ++k) {
            p.rush_blocker[std::size_t(k)] = rep.rush_held_25[std::size_t(k)] ? rep.rush_blocker_25[std::size_t(k)] : std::int8_t(-1);
            const Scalar at = rep.shed_at[std::size_t(k)];
            if (at >= 0 && at <= Scalar(2.5)) p.rush_beat = std::uint8_t(p.rush_beat | (1u << k));
            const int b = p.rush_blocker[std::size_t(k)];
            if (b >= 0 && b < 5) p.line_held = std::uint8_t(p.line_held | (1u << b));
        }
    }
    p.yards = std::int16_t(g);
    p.touchdown = rep.touchdown;
    p.turnover = rep.outcome == PassOutcome::Interception || (rep.fumbled && rep.defense_recovered);
}

// #89 T2-16: a field goal or extra point block's leap - the block rate x (1 + 3 x (the mean of the defence's two best
// jumpers on the line, against their position - 0.75)), between x0.4 and x2 (x1 at 75).
Scalar kick_block_factor(const std::array<LinemanRatings, 4>& rush)
{
    // #184 item 27: by geometry - the two best top reaches on the line (0.82 x height + arm + jump, inches) against an
    // average lineman's (76.5 in, 34 in arm, a 75 jump: about 130 in), x0.06 an inch, between x0.4 and x2.
    std::array<Scalar, 4> j{};
    for (int k = 0; k < 4; ++k) {
        const LinemanRatings& r = rush[std::size_t(k)];
        const Scalar h = r.body.height > 0 ? r.body.height : Scalar(76.5);
        const Scalar arm = r.body.arm > 0 ? r.body.arm : r.body.arm_avg > 0 ? r.body.arm_avg : Scalar(34);
        j[std::size_t(k)] = Scalar(0.82) * h + arm + jump_inches(r.jump_r());
    }
    std::sort(j.begin(), j.end());
    const Scalar m = (j[2] + j[3]) / 2;
    const Scalar avg = Scalar(0.82) * Scalar(76.5) + 34 + jump_inches(75);
    return clamp(1 + Scalar(0.06) * (m - avg), Scalar(0.4), Scalar(2));
}

// Per-player stats: the play's lines, credited where the team's stats are (apply, after a flag that wipes it out), so
// they add up to the team's totals. The QB: attempts, completions, yards and touchdowns, interceptions, sacks; the
// carrier (the QB on a scramble, keep or sneak, else the back): rushing; the target: receiving; the defence: the
// tackle and the assist, the sack, the pressure, the breakup, the pick, missed tackles and forced fumbles.
void Game::credit_players(const PassReport& rep, int g)
{
    const int o = lineup_offense_, d = 1 - o;
    auto& off = line_[std::size_t(o)];
    auto& def = line_[std::size_t(d)];
    // A defender's slot (0-6) or a rusher (7-10) to his person.
    auto dp = [&](int who) { return who < 7 ? def_person(rep, who) : def_lineup_.rush[std::size_t(who - 7)]; };
    StatLine& qb = off[std::size_t(off_lineup_.qb)];
    const bool lost = rep.fumbled && rep.defense_recovered;
    switch (rep.outcome) {
    case PassOutcome::Sack:
        ++qb.sacked;
        qb.sack_yards += -g;
        if (rep.sacked_by >= 0) ++def[std::size_t(rep.sacked_by < 4 ? def_lineup_.rush[std::size_t(rep.sacked_by)] : def_person(rep, rep.sacked_by - 4))].sacks;
        if (lost) ++qb.fumbles_lost;
        break;
    case PassOutcome::Run: {
        StatLine& c = off[std::size_t(rep.scramble || rep.qb_keep || rep.sneak ? off_lineup_.qb : off_lineup_.rec[4])];
        ++c.rush_att;
        c.rush_yards += g;
        c.rush_td += rep.touchdown;
        c.fumbles_lost += lost;
        break;
    }
    case PassOutcome::Complete:
    case PassOutcome::Incomplete:
    case PassOutcome::Interception: {
        ++qb.pass_att;
        if (rep.outcome == PassOutcome::Interception) ++qb.ints_thrown;
        if (rep.target >= 0 && rep.target < 5 && !rep.thrown_away) {
            StatLine& r = off[std::size_t(off_lineup_.rec[std::size_t(rep.target)])];
            ++r.targets;
            if (rep.outcome == PassOutcome::Complete) {
                ++r.receptions;
                r.rec_yards += g;
                r.rec_td += rep.touchdown;
                r.fumbles_lost += lost;
            }
        }
        if (rep.outcome == PassOutcome::Complete) {
            ++qb.completions;
            qb.pass_yards += g;
            qb.pass_td += rep.touchdown;
        }
        if (rep.outcome == PassOutcome::Interception && rep.intercepted_by >= 0) ++def[std::size_t(dp(rep.intercepted_by))].interceptions;
        break;
    }
    default: break;
    }
    if (rep.tackle_by >= 0) ++def[std::size_t(dp(rep.tackle_by))].tackles;
    if (rep.assist_by >= 0) ++def[std::size_t(dp(rep.assist_by))].assists;
    if (rep.pbu_by >= 0) ++def[std::size_t(dp(rep.pbu_by))].pass_breakups;
    stats_[std::size_t(d)].batted += rep.batted; // #89 T2-16
    if (rep.pressured && rep.pressure_by >= 0)
        ++def[std::size_t(rep.pressure_by < 4 ? def_lineup_.rush[std::size_t(rep.pressure_by)] : def_person(rep, rep.pressure_by - 4))].pressures;
    for (int k = 0; k < 7; ++k) def[std::size_t(def_person(rep, k))].missed_tackles += rep.def_missed[std::size_t(k)];
    if (rep.fumbled && rep.ff_by >= 0 && rep.ff_by < 7) ++def[std::size_t(def_person(rep, rep.ff_by))].forced_fumbles;
}

void Game::count_snaps(const PassReport& rep)
{
    const int o = lineup_offense_, d = 1 - o;
    auto add = [&](int t, int p, int slot) {
        PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
        ++pl.snaps;
        ++pl.role_snaps[std::size_t(rep.roles[std::size_t(slot)])];
        ++line_[std::size_t(t)][std::size_t(p)].snaps; // (per-player stats)
    };
    add(o, off_lineup_.qb, 0);
    for (int i = 0; i < 5; ++i) add(o, off_lineup_.rec[std::size_t(i)], 1 + i);
    // Touches (#34 the back): the back's designed carries (not the QB's keep), every caught pass.
    if (rep.run && !rep.scramble && !rep.qb_keep) ++load_[std::size_t(o)][std::size_t(off_lineup_.rec[4])].carries;
    if (rep.outcome == PassOutcome::Complete && rep.target >= 0 && rep.target < 5)
        ++load_[std::size_t(o)][std::size_t(off_lineup_.rec[std::size_t(rep.target)])].catches;
    for (int i = 0; i < 5; ++i) add(o, off_lineup_.line[std::size_t(i)], 6 + i);
    for (int k = 0; k < 4; ++k) add(d, def_lineup_.rush[std::size_t(k)], 11 + k);
    for (int k = 0; k < 7; ++k) add(d, def_person(rep, k), 15 + k);
    ++unit_snaps_[std::size_t(o)][0];
    ++unit_snaps_[std::size_t(d)][1];
}

// A break with everyone off the field (a kick: the units on it aren't tracked yet), a timeout or the
// two-minute warning, the end of a quarter.
void Game::energy_rest(Scalar amount)
{
    const EnergyRules& er = setup_.rules.energy;
    if (!er.on) return;
    for (int t = 0; t < 2; ++t)
        for (int p = 0; p < kPeople; ++p) {
            PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
            pl.energy = min(pl.cap, pl.energy + amount * recovery_scale(stamina_of(t, p), recovery_of(t, p), pl.workload, er));
        }
}

// Halftime: most of the way back to his kickoff level, and a third of his workload cleared.
void Game::energy_halftime()
{
    const EnergyRules& er = setup_.rules.energy;
    if (!er.on) return;
    for (auto& team : load_)
        for (PlayerLoad& pl : team) {
            if (pl.energy < pl.kickoff) pl.energy = min(pl.cap, pl.energy + (pl.kickoff - pl.energy) * er.halftime_back);
            pl.workload *= 1 - er.halftime_clear;
        }
}

// ---------------------------------------------------------------------------------------------
// Resilience (Rob 2026-11-20; proposal #27; docs/rulebook.md section 26).

int Game::resilience_of(int t, int p) const
{
    const Team& tm = day_[std::size_t(t)];
    if (p == kPersonQB) return tm.qb.resilience;
    if (p == kPersonQB2) return tm.backup_qb.resilience;
    if (p >= kPersonReceiver && p < kPersonLine) return tm.receivers[std::size_t(p - kPersonReceiver)].resilience;
    if (p == kPersonBenchRB) return tm.bench.rb.resilience;
    if (p == kPersonBenchWR) return tm.bench.wr.resilience;
    if (p == kPersonTE) return tm.tight_end.resilience;
    if (p == kPersonRET) return tm.returner.resilience;
    if (p >= kPersonST0 && p < kPeople) return tm.st_core[std::size_t(p - kPersonST0)].resilience;
    return 10;
}

// After a play: the dips running count down a snap for those who played it; then his own mistake -
// an interception (the QB), a drop (the target), a fumble (whoever had it) - starts one; a costly call
// - his offence turned it over, his defence gave up a touchdown or 20+ yards - starts the play-caller's.
void Game::resilience_after(const PassReport& rep)
{
    const Rules& r = setup_.rules;
    const int o = lineup_offense_, d = 1 - o;
    auto& ds = dip_snaps_[std::size_t(o)];
    for (int p : {off_lineup_.qb, off_lineup_.rec[0], off_lineup_.rec[1], off_lineup_.rec[2], off_lineup_.rec[3], off_lineup_.rec[4]})
        if (ds[std::size_t(p)] > 0) --ds[std::size_t(p)];
    int who = -1;
    const int tgt = rep.target >= 0 && rep.target < 5 ? off_lineup_.rec[std::size_t(rep.target)] : -1;
    if (rep.outcome == PassOutcome::Interception) who = off_lineup_.qb;
    else if (rep.dropped && tgt >= 0) who = tgt;
    else if (rep.fumbled) {
        const bool qb_had_it = rep.outcome == PassOutcome::Sack || rep.scramble || rep.sneak || rep.qb_keep;
        who = qb_had_it ? off_lineup_.qb : (rep.outcome == PassOutcome::Complete && tgt >= 0 ? tgt : off_lineup_.rec[4]);
    }
    if (who >= 0) {
        const int pts = static_cast<int>(std::lround(by_trait(resilience_of(o, who), r.resilience_dip)));
        if (pts > 0) {
            dip_snaps_[std::size_t(o)][std::size_t(who)] = r.resilience_snaps;
            dip_pts_[std::size_t(o)][std::size_t(who)] = pts;
            ++stats_[std::size_t(o)].dips;
        }
    }
    auto coach_dip = [&](int t, int side, int resilience) {
        const int pts = static_cast<int>(std::lround(by_trait(resilience, r.resilience_dip) * r.coach_scale));
        if (pts <= 0) return;
        coach_dip_calls_[std::size_t(t)][std::size_t(side)] = r.coach_dip_calls;
        coach_dip_pts_[std::size_t(t)][std::size_t(side)] = pts;
        ++stats_[std::size_t(t)].coach_dips;
    };
    auto caller_res = [&](int t, bool offense) {
        const Team& tm = setup_.teams[std::size_t(t)];
        const int seat = caller_seat(t, offense);
        return seat == 0 ? tm.hc.resilience : seat == 1 ? tm.oc.resilience : tm.dc.resilience;
    };
    if (rep.outcome == PassOutcome::Interception || (rep.fumbled && rep.defense_recovered)) coach_dip(o, 0, caller_res(o, true));
    if (rep.touchdown || rep.yards >= 20) coach_dip(d, 1, caller_res(d, false));
}

// A call that ignores the situation (Rob 2026-11-20): only a play-caller below 50 makes them - the
// league's tables already hold an average one's - 0.25 x (1 - pc)^1.5 - 0.25 x 0.5^1.5 per call, pc his
// play-calling (0..1) less a running resilience dip. Its own stream.
// The play-caller's play calling today (section 28): his rating x his scheme knowledge's factor
// (0.7 + 0.3 x P / 17), then coach_today (workload, off game, clutch).
static int caller_rating(const Team& tm, int seat, bool offense)
{
    const int pc = seat == 0 ? tm.hc.play_calling : seat == 1 ? tm.oc.play_calling : tm.dc.play_calling;
    const int p = offense ? tm.coaching.scheme_off : tm.coaching.scheme_def;
    return static_cast<int>(std::lround(Scalar(pc) * (Scalar(0.7) + Scalar(0.3) * Scalar(std::clamp(p, 1, 20)) / 17)));
}

int Game::caller_seat(int team, bool offense) const
{
    const CoachingContext& c = setup_.teams[std::size_t(team)].coaching;
    if (offense) return c.hc_calls_offence ? 0 : 1;
    return c.hc_calls_defence ? 0 : 2;
}

// The tendencies of whoever calls a side (#95): the head coach's when he takes it.
const CoachTendencies& Game::caller_tend(int team, bool offense) const
{
    const Team& tm = setup_.teams[std::size_t(team)];
    const int seat = caller_seat(team, offense);
    return seat == 0 ? tm.hc.tend : seat == 1 ? tm.oc.tend : tm.dc.tend;
}

// The play-caller's neutral pace (#95, rulebook 28): tempo 10 always normal (no roll); above 10 the
// hurry-up on 0.4 x (tempo - 10) / 10 of snaps, below 10 burning the clock on 0.4 x (10 - tempo) / 9.
// Once a play (the clock and energy read the same roll), its own stream.
int Game::neutral_pace(int team)
{
    const int t = std::clamp(caller_tend(team, true).tempo, 1, 20);
    if (t == 10) return 0;
    const long key = long(play_count_) * 2 + team;
    if (key == pace_key_) return pace_now_;
    pace_key_ = key;
    const Scalar share = t > 10 ? Scalar(0.4) * Scalar(t - 10) / 10 : Scalar(0.4) * Scalar(10 - t) / 9;
    pace_now_ = pace_rng_.next_unit() < share ? (t > 10 ? 1 : -1) : 0;
    return pace_now_;
}

bool Game::poor_call(int t, bool offense)
{
    const int side = offense ? 0 : 1;
    const int seat = caller_seat(t, offense);
    int pc = coach_today(t, seat, caller_rating(setup_.teams[std::size_t(t)], seat, offense));
    int& calls = coach_dip_calls_[std::size_t(t)][std::size_t(side)];
    if (calls > 0) {
        pc -= coach_dip_pts_[std::size_t(t)][std::size_t(side)];
        --calls;
    }
    const Scalar e = clamp(Scalar(pc) / 100, 0, 1);
    const Scalar p = Scalar(0.25) * std::pow(1 - e, Scalar(1.5)) - Scalar(0.25) * std::pow(Scalar(0.5), Scalar(1.5));
    if (p <= 0 || coach_rng_.next_unit() >= p) return false;
    ++stats_[std::size_t(t)].poor_calls;
    return true;
}

// A good call (Rob 2026-11-20; section 28): a play-caller above 50 goes at the opponent's weakness or
// the situation's best calls with chance Rules::good_call x (rating - 50) / 50. Its own stream.
bool Game::good_call(int t, bool offense)
{
    const int seat = caller_seat(t, offense);
    const int pc = coach_today(t, seat, caller_rating(setup_.teams[std::size_t(t)], seat, offense));
    const Scalar p = setup_.rules.good_call * clamp((Scalar(pc) - 50) / 50, 0, 1);
    if (p <= 0 || coach_rng_.next_unit() >= p) return false;
    ++stats_[std::size_t(t)].good_calls;
    return true;
}

// The situational plan's downs (section 28): 3rd or 4th down, 3rd / 4th and 2 or less, the red zone.
bool Game::situational() const
{
    return state_.down >= 3 || state_.yardline >= 80;
}

// The game plan's rating for a side now: the plan holder's, or in situational downs the situational
// holder's (nobody: the plan holder's x Rules::situational_cover).
int Game::plan_rating(int team, bool offense) const
{
    const CoachingContext& c = setup_.teams[std::size_t(team)].coaching;
    const int plan = offense ? c.plan_off : c.plan_def;
    if (!situational()) return plan;
    const int sit = offense ? c.situational_off : c.situational_def;
    return sit >= 0 ? sit : static_cast<int>(std::lround(Scalar(plan) * setup_.rules.situational_cover));
}

// A big moment (the players' clutch test, section 23): a playoff game, overtime, or the 4th
// quarter's last 5 minutes within 8 points.
bool Game::big_moment(int team) const
{
    const int lead = state_.score[std::size_t(team)] - state_.score[std::size_t(1 - team)];
    return setup_.playoff || state_.quarter >= 5 || (state_.quarter == 4 && state_.clock < 300 * setup_.rules.time_scale() && std::abs(lead) <= 8);
}

// A coach's rating today: stretched by his workload (x (0.6 + 0.4 x effectiveness), section 28), less
// his off game; in a big moment, his clutch both ways.
int Game::coach_today(int team, int seat, int rating) const
{
    const Rules& r = setup_.rules;
    const Team& tm = setup_.teams[std::size_t(team)];
    const CoachingContext& c = tm.coaching;
    const Scalar eff = clamp(seat == 0 ? c.effect_hc : seat == 1 ? c.effect_oc : c.effect_dc, 0, 1);
    int v = static_cast<int>(std::lround(Scalar(rating) * (Scalar(0.6) + Scalar(0.4) * eff))) - coach_off_[std::size_t(team)][std::size_t(seat)];
    if (big_moment(team)) {
        const int clutch = seat == 0 ? tm.hc.clutch : seat == 1 ? tm.oc.clutch : tm.dc.clutch;
        v += static_cast<int>(std::lround(r.clutch_shift * r.coach_scale * (Scalar(std::clamp(clutch, 1, 20)) - Scalar(10.5)) / Scalar(9.5)));
    }
    return v;
}

// A blunder at a key moment (concentration, section 26): only in a big moment; its own stream.
bool Game::blunder(int team, const char* what)
{
    if (!big_moment(team)) return false;
    const Scalar p = by_trait(setup_.teams[std::size_t(team)].hc.concentration, setup_.rules.coach_blunder);
    if (coach_rng_.next_unit() >= p) return false;
    ++stats_[std::size_t(team)].blunders;
    note(setup_.teams[std::size_t(team)].name + " " + what);
    return true;
}

void Game::note(const std::string& s)
{
    log_.push_back({state_.quarter, state_.clock, state_.offense, state_.down, state_.distance, state_.yardline, s});
}

void Game::record_kick(const KickSetup& ks, int kicking)
{
    energy_rest(setup_.rules.energy.bench_recovery); // a kick: the offence and defence rest
    KickRecord k;
    k.setup = ks;
    k.kicking = kicking;
    k.before = state_;
    k.log_begin = log_.size();
    kicks_.push_back(k);
}

void Game::set_live_kick(const LiveKick& k)
{
    auto& v = setup_.live_kicks;
    v.erase(std::remove_if(v.begin(), v.end(), [&](const LiveKick& o) { return o.index == k.index; }), v.end());
    v.push_back(k);
}

KickReport Game::run_kick(const KickSetup& ks)
{
    const std::size_t index = kicks_.size() - 1;
    for (const LiveKick& lk : setup_.live_kicks)
        if (lk.index == index && lk.seed == ks.seed) {
            kicks_.back().live = true;
            kicks_.back().human = lk.inputs;
            return lk.report;
        }
    return KickPlay(ks).run();
}

// ---------------------------------------------------------------------------------------------
// Special teams (backlog #48; docs/rulebook.md section 24).

namespace {

// A skill player's ratings by Person (the receivers, the tight end, defenders, backers, the bench, the
// returner, the core). Linemen and the QB aren't on the units.
SkillRatings team_skill(const Team& tm, int p)
{
    if (p >= kPersonReceiver && p < kPersonLine) return tm.receivers[std::size_t(p - kPersonReceiver)];
    if (p >= kPersonDefender && p < kPersonBacker) return tm.defenders[std::size_t(p - kPersonDefender)];
    if (p >= kPersonBacker && p < kPersonBenchRB) return tm.backers[std::size_t(p - kPersonBacker)];
    if (p >= kPersonST0 && p < kPeople) return tm.st_core[std::size_t(p - kPersonST0)];
    switch (p) {
    case kPersonBenchRB: return tm.bench.rb;
    case kPersonBenchWR: return tm.bench.wr;
    case kPersonBenchDB: return tm.bench.db;
    case kPersonBenchLB: return tm.bench.lb;
    case kPersonTE: return tm.tight_end;
    case kPersonRET: return tm.returner;
    default: return st_ratings();
    }
}

Scalar u(int v) { return clamp(Scalar(v) / 100, Scalar(0), Scalar(1)); }
constexpr Scalar kAceBonus = Scalar(0.1); // an ace's head start in the default chart (10 rating points)
Scalar cover_score(const SkillRatings& r) { return Scalar(0.35) * u(r.speed) + Scalar(0.3) * u(r.tackling) + Scalar(0.2) * u(r.pursuit) + Scalar(0.15) * u(r.block_shedding); }
Scalar gunner_score(const SkillRatings& r) { return Scalar(0.55) * u(r.speed) + Scalar(0.25) * u(r.tackling) + Scalar(0.2) * u(r.block_shedding); }
Scalar block_score(const SkillRatings& r) { return Scalar(0.6) * u(r.blocking) + Scalar(0.25) * u(r.speed) + Scalar(0.15) * u(r.block_shedding); }
Scalar vise_score(const SkillRatings& r) { return Scalar(0.4) * u(r.blocking) + Scalar(0.4) * u(r.speed) + Scalar(0.2) * u(r.press); }

} // namespace

SpecialTeamsDepth default_st_depth(const Team& t, int max_starters)
{
    // The pool, backups first: the core, the bench, the base linebackers, the sixth defensive back,
    // the slot receivers; then the starters who play special teams too (the tight end, the safeties,
    // the nickel, the corners, the Mike, the outside receivers, the back).
    std::vector<std::pair<int, bool>> pool; // person, starter
    for (int k = 0; k < 8; ++k) pool.push_back({kPersonST0 + k, false});
    for (int p : {int(kPersonBenchDB), int(kPersonBenchLB), int(kPersonBenchWR), int(kPersonBenchRB), int(kPersonBacker), kPersonBacker + 1,
                  int(kPersonDefender) + 3, kPersonReceiver + 1, kPersonReceiver + 2})
        pool.push_back({p, false});
    for (int p : {int(kPersonTE), int(kPersonDefender) + 5, kPersonDefender + 6, kPersonDefender + 2, kPersonDefender + 0, kPersonDefender + 1,
                  kPersonDefender + 4, kPersonReceiver + 0, kPersonReceiver + 3, kPersonReceiver + 4})
        pool.push_back({p, true});
    // Fill slots [from, to) with the best by score among those not on this unit, starters capped.
    auto fill = [&](std::array<int, 10>& unit, int from, int to, Scalar (*score)(const SkillRatings&), std::vector<int>& used, int& starters) {
        for (int s = from; s < to; ++s) {
            int best = -1;
            Scalar bs = -1;
            for (std::size_t k = 0; k < pool.size(); ++k) {
                const int p = pool[k].first;
                if (std::find(used.begin(), used.end(), p) != used.end()) continue;
                if (pool[k].second && starters >= max_starters) continue;
                // An ace (overnight queue Q4) goes first: + kAceBonus on his score.
                const bool ace = p >= kPersonST0 && p < kPersonST0 + t.st_aces;
                const Scalar sc = score(team_skill(t, p)) + (ace ? kAceBonus : Scalar(0));
                if (sc > bs + Scalar(1e-9)) {
                    bs = sc;
                    best = static_cast<int>(k);
                }
            }
            if (best < 0) break;
            unit[std::size_t(s)] = pool[std::size_t(best)].first;
            used.push_back(pool[std::size_t(best)].first);
            starters += pool[std::size_t(best)].second ? 1 : 0;
        }
    };
    SpecialTeamsDepth d;
    {
        std::vector<int> used;
        int st = 0;
        fill(d.kickoff, 0, 10, cover_score, used, st);
    }
    {
        std::vector<int> used;
        int st = 0;
        fill(d.kick_return, 0, 10, block_score, used, st);
    }
    {
        std::vector<int> used;
        int st = 0;
        fill(d.punt, 0, 2, gunner_score, used, st);
        fill(d.punt, 2, 9, cover_score, used, st);
        fill(d.punt, 9, 10, block_score, used, st); // the personal protector
    }
    {
        std::vector<int> used;
        int st = 0;
        fill(d.punt_return, 0, 2, vise_score, used, st);
        fill(d.punt_return, 2, 10, block_score, used, st);
    }
    d.kick_returner = d.punt_returner = kPersonRET;
    d.set = true;
    return d;
}

SkillRatings Game::person_skill(int team, int person) const
{
    return team_skill(day_[std::size_t(team)], person);
}

// The units into a kick: the kicking team's coverage (kickoff or punt list), the return team's blockers
// and returner, each at his energy; the coordinators. Remembered for st_after_kick.
void Game::st_units(KickSetup& ks, int kicking)
{
    const int receiving = 1 - kicking;
    const EnergyRules& er = setup_.rules.energy;
    const bool punt = ks.type == KickType::Punt;
    const Team& kt = day_[std::size_t(kicking)];
    const Team& rt = day_[std::size_t(receiving)];
    const SpecialTeamsDepth kd = kt.st_depth.set ? kt.st_depth : default_st_depth(kt, setup_.rules.st_starters);
    const SpecialTeamsDepth rd = rt.st_depth.set ? rt.st_depth : default_st_depth(rt, setup_.rules.st_starters);
    st_cover_ = punt ? kd.punt : kd.kickoff;
    st_block_ = punt ? rd.punt_return : rd.kick_return;
    st_returner_ = punt ? rd.punt_returner : rd.kick_returner;
    st_kicking_ = kicking;
    st_punt_ = punt;
    // The rotation (overnight queue Q4): a core man who isn't an ace, tired below energy.out_at, gives
    // his place to the freshest core man not on this unit (and fresher by 5).
    if (er.on) {
        auto rotate = [&](std::array<int, 10>& unit, int t) {
            const Team& tm = day_[std::size_t(t)];
            for (int& p : unit) {
                if (p < kPersonST0 + tm.st_aces || p >= kPeople) continue;
                const Scalar e = load_[std::size_t(t)][std::size_t(p)].energy;
                if (e >= er.out_at) continue;
                int best = -1;
                Scalar be = e + 5;
                for (int q = kPersonST0 + tm.st_aces; q < kPeople; ++q) {
                    if (std::find(unit.begin(), unit.end(), q) != unit.end()) continue;
                    const Scalar eq = load_[std::size_t(t)][std::size_t(q)].energy;
                    if (eq > be) {
                        be = eq;
                        best = q;
                    }
                }
                if (best >= 0) p = best;
            }
        };
        rotate(st_cover_, kicking);
        rotate(st_block_, receiving);
    }
    // #93: nobody hurt on a unit - the freshest healthy man not on it takes his place (the core first, then the bench).
    auto heal = [&](std::array<int, 10>& unit, int t) {
        for (int& p : unit) {
            if (!unavailable(t, p)) continue;
            int best = -1;
            Scalar be = -1;
            for (int q : {int(kPersonST0), kPersonST0 + 1, kPersonST0 + 2, kPersonST0 + 3, kPersonST0 + 4, kPersonST0 + 5, kPersonST0 + 6,
                          kPersonST0 + 7, int(kPersonBenchWR), int(kPersonBenchDB), int(kPersonBenchLB), int(kPersonBenchRB)}) {
                if (unavailable(t, q) || std::find(unit.begin(), unit.end(), q) != unit.end()) continue;
                const Scalar eq = load_[std::size_t(t)][std::size_t(q)].energy;
                if (eq > be) {
                    be = eq;
                    best = q;
                }
            }
            if (best >= 0) p = best;
        }
    };
    heal(st_cover_, kicking);
    heal(st_block_, receiving);
    if (unavailable(receiving, st_returner_)) {
        for (int q : {int(kPersonRET), int(kPersonBenchWR), int(kPersonBenchDB), int(kPersonBenchRB), int(kPersonReceiver)})
            if (!unavailable(receiving, q) && std::find(st_block_.begin(), st_block_.end(), q) == st_block_.end()) {
                st_returner_ = q;
                break;
            }
    }
    auto rated = [&](int t, int p) {
        SkillRatings s = person_skill(t, p);
        if (er.on) tire(s, load_[std::size_t(t)][std::size_t(p)].energy, er);
        return s;
    };
    for (int i = 0; i < 10; ++i) {
        ks.coverage[std::size_t(i)] = rated(kicking, st_cover_[std::size_t(i)]);
        ks.blockers[std::size_t(i)] = rated(receiving, st_block_[std::size_t(i)]);
    }
    ks.returner = rated(receiving, st_returner_);
    ks.cover_coach = clamp(Scalar(kt.coaching.st_coach) / 100, Scalar(0), Scalar(1));
    ks.return_coach = clamp(Scalar(rt.coaching.st_coach) / 100, Scalar(0), Scalar(1));
}

// A return team's foul (backlog #48): holding or a block in the back, with chance Rules::st_return_foul x
// (1.5 - its coordinator / 100); 10 yards back from where the return ended, at least the 5.
int Game::st_return_foul(int receiving, int start)
{
    const Rules& r = setup_.rules;
    const Scalar p = r.st_return_foul * (Scalar(1.5) - Scalar(setup_.teams[std::size_t(receiving)].coaching.st_coach) / 100);
    if (u01() >= p) return start;
    ++stats_[std::size_t(receiving)].st_fouls;
    note(setup_.teams[std::size_t(receiving)].name + " penalty on the return: holding, 10 yards");
    return std::max(5, start - 10);
}

// After the kick (backlog #48): a snap for each man on the units, in his unit role, and what it cost
// him (Rules::st_effort_cover / st_effort_block: a coverer's 40-yard sprint, a blocker's shorter run
// and a block). Everyone else rested in record_kick.
void Game::st_after_kick()
{
    const EnergyRules& er = setup_.rules.energy;
    const Rules& r = setup_.rules;
    const int k = st_kicking_, rcv = 1 - k;
    auto play = [&](int t, int p, SnapRole role, const BodyEffort& e) {
        if (p < 0 || p >= kPeople) return;
        PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
        ++pl.snaps;
        ++pl.role_snaps[std::size_t(role)];
        if (!er.on) return;
        const Scalar c = play_cost(e, stamina_of(t, p), er);
        pl.energy = max(Scalar(0), pl.energy - c);
        pl.workload += c;
        pl.low = min(pl.low, pl.energy);
        pl.engagements += e.engagements;
    };
    for (int i = 0; i < 10; ++i) {
        const SnapRole cr = !st_punt_ ? SnapRole::KickCover : i < 2 ? SnapRole::Gunner : i == 9 ? SnapRole::PersonalProtector : SnapRole::PuntCover;
        const SnapRole br = !st_punt_ ? SnapRole::KickReturnBlock : i < 2 ? SnapRole::Vise : SnapRole::PuntReturnBlock;
        play(k, st_cover_[std::size_t(i)], cr, r.st_effort_cover);
        play(rcv, st_block_[std::size_t(i)], br, r.st_effort_block);
    }
    play(rcv, st_returner_, st_punt_ ? SnapRole::PuntReturner : SnapRole::KickReturner, r.st_effort_cover);
    ++stats_[std::size_t(k)].st_snaps;
    ++stats_[std::size_t(rcv)].st_snaps;
}

int fg_band(int distance)
{
    return distance < 20 ? 0 : distance < 30 ? 1 : distance < 40 ? 2 : distance < 50 ? 3 : 4;
}

// Per-player stats: a field goal or extra point on the kicker's line.
void Game::credit_field_goal(int team, const FieldGoalResult& fg, int distance, bool extra_point)
{
    StatLine& k = spec_line_[std::size_t(team)][0];
    if (extra_point) {
        ++k.xp_att;
        k.xp_made += fg.good;
        return;
    }
    const int b = fg_band(distance);
    ++k.fg_att;
    ++k.fg_att_by[std::size_t(b)];
    if (fg.good) {
        ++k.fg_made;
        ++k.fg_made_by[std::size_t(b)];
        k.fg_long = std::max(k.fg_long, distance);
    }
}

// Per-player stats: a kickoff or punt the returner fielded and ran back (or fair-caught), on his line.
void Game::credit_return(int receiving, const KickReport& kr, bool punt)
{
    const int who = st_returner_ >= 0 && st_returner_ < kPeople ? st_returner_ : int(kPersonRET);
    StatLine& l = line_[std::size_t(receiving)][std::size_t(who)];
    if (kr.result == KickResult::FairCatch) {
        ++l.fair_catches;
        return;
    }
    if (kr.result != KickResult::Returned && kr.result != KickResult::ReturnTD) return;
    const bool td = kr.result == KickResult::ReturnTD;
    const int yd = to_int(kr.return_yards);
    if (punt) {
        ++l.punt_ret;
        l.punt_ret_yards += yd;
        l.punt_ret_td += td;
    } else {
        ++l.kick_ret;
        l.kick_ret_yards += yd;
        l.kick_ret_td += td;
    }
}

void Game::record_field_goal(const FieldGoalResult& fg, Scalar distance, Scalar hash, bool extra_point)
{
    energy_rest(setup_.rules.energy.bench_recovery);
    KickRecord k;
    k.field_goal = true;
    k.extra_point = extra_point;
    k.fg = fg;
    k.fg_distance = distance;
    k.fg_hash = hash;
    k.kicking = state_.offense;
    k.before = state_;
    k.log_begin = log_.size();
    kicks_.push_back(k);
}

// ---------------------------------------------------------------------------------------------
// Possession changes.
// A kickoff, played live (kickplay.h; the dynamic kickoff). Late in the 4th quarter a team down 1-16
// declares an onside kick (still a roll).
void Game::kickoff(int receiving)
{
    const Rules& r = setup_.rules;
    const int kicking = 1 - receiving;
    const std::string& recv = setup_.teams[std::size_t(receiving)].name;
    const std::string& kick = setup_.teams[std::size_t(kicking)].name;
    const int down_by = state_.score[std::size_t(receiving)] - state_.score[std::size_t(kicking)];
    if (state_.quarter == 4 && state_.clock < 180 * setup_.rules.time_scale() && down_by >= 1 && down_by <= 16) {
        const std::size_t oi = begin_record(PlayKind::Onside, kicking); // (#14 A1: the record's offense is the kicking team)
        plays_[oi].kicker = kKickerPerson;
        ++stats_[std::size_t(kicking)].onside_att;
        // (Backlog #48: x (0.7 + 0.6 x the kicking team's special teams coordinator / 100) - x1 at 50.)
        if (u01() < r.onside_recovery * (Scalar(0.7) + Scalar(0.6) * Scalar(setup_.teams[std::size_t(kicking)].coaching.st_coach) / 100)) {
            ++stats_[std::size_t(kicking)].onside_rec;
            plays_[oi].made = true;
            turnover(kicking, 55);
            note(kick + " onside kick RECOVERED at the opponent 45");
        } else {
            turnover(receiving, 55);
            note(recv + " recover the onside kick at the opponent 45");
        }
        return;
    }
    // The kickoff, played live (Rob 2026-11-19; kickplay.h).
    const Team& kt = setup_.teams[std::size_t(kicking)];
    KickSetup ks;
    fast_step(ks);
    ks.type = KickType::Kickoff;
    ks.seed = (static_cast<std::uint64_t>(rng_.next_u32()) << 32) | rng_.next_u32();
    ks.spot = 65;
    ks.deep = u01() < r.kickoff_deep_rate;
    ks.kicker = kt.kicker;
    st_units(ks, kicking); // the units from the depth charts (backlog #48)
    ks.kickoff_touchback = static_cast<Scalar>(r.kickoff_touchback);
    ks.kickoff_short_spot = static_cast<Scalar>(r.kickoff_short_start);
    const std::size_t ki = begin_record(PlayKind::Kickoff, kicking); // (#14 A1: the record's offense is the kicking team)
    record_kick(ks, kicking);
    const KickReport kr = run_kick(ks);
    st_after_kick();
    credit_return(receiving, kr, false);
    {
        PlayRecord& rec = plays_[ki];
        rec.kicker = kKickerPerson;
        rec.kick_result = std::uint8_t(kr.result);
        rec.touchback = kr.result == KickResult::Touchback;
        rec.turnover = kr.result == KickResult::MuffLost;
        rec.touchdown = kr.result == KickResult::ReturnTD;
        if (kr.result == KickResult::Returned || kr.result == KickResult::ReturnTD || kr.result == KickResult::MuffLost)
            rec.returner = std::int8_t(st_returner_ >= 0 ? st_returner_ : int(kPersonRET));
        if (kr.result == KickResult::Returned || kr.result == KickResult::ReturnTD) rec.return_yards = std::int16_t(to_int(kr.return_yards));
    }
    kicks_.back().result = kr.result;
    kicks_.back().spot = kr.spot;
    int start = std::clamp(to_int(kr.spot), 1, 99);
    if (kr.result == KickResult::Returned) start = st_return_foul(receiving, start);
    switch (kr.result) {
    case KickResult::ReturnTD:
        ++stats_[std::size_t(receiving)].kick_returns;
        stats_[std::size_t(receiving)].kick_return_start_sum += 100;
        state_.offense = receiving;
        note(recv + " kickoff return TOUCHDOWN");
        score_touchdown();
        if (!state_.over) kickoff(kicking);
        return;
    case KickResult::MuffLost:
        turnover(kicking, 100 - start);
        note(recv + " MUFF the kickoff, " + kick + " recover at the " + std::to_string(start));
        return;
    case KickResult::Returned:
        ++stats_[std::size_t(receiving)].kick_returns;
        stats_[std::size_t(receiving)].kick_return_start_sum += start;
        turnover(receiving, start);
        note(recv + " return the kickoff to their " + std::to_string(start));
        return;
    default:
        turnover(receiving, start);
        note(std::string("Kickoff ") + to_string(kr.result) + ", " + recv + " ball at their " + std::to_string(start));
        return;
    }
}

void Game::turnover(int new_offense, int new_yardline)
{
    state_.offense = new_offense;
    state_.yardline = std::clamp(new_yardline, 1, 99);
    state_.down = 1;
    state_.distance = std::min(setup_.rules.first_down_yards, 100 - state_.yardline);
    state_.clock_running = false;
    ++stats_[std::size_t(new_offense)].drives;
    if (state_.quarter >= 5) {
        // Overtime: both teams get the ball once; after that the next score wins.
        if (ot_possessed_[0] && ot_possessed_[1] && state_.score[0] != state_.score[1]) state_.over = true;
        ot_possessed_[std::size_t(new_offense)] = true;
    }
}

void Game::score_touchdown()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense;
    state_.score[std::size_t(o)] += r.touchdown_points;
    stats_[std::size_t(o)].touchdowns++;
    note("TOUCHDOWN " + setup_.teams[std::size_t(o)].name);
    try_after_touchdown();
}

// The try: kick (a roll) or go for two (a real goal-line play from the 2, so the run game, the
// coverage and the rush decide it). 4th quarter: the standard chart by margin after the touchdown;
// earlier, a few attempts scaled by the head coach's aggression.
void Game::try_after_touchdown()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const int margin = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const Scalar a = aggression(o);
    const Scalar mult = a >= 0 ? 1 + Scalar(1.5) * a : 1 - Scalar(0.7) * (-a);
    Scalar p_two = Scalar(0.06) * mult;
    if (state_.quarter >= 4) {
        if (margin == -2 || margin == -5 || margin == 1 || margin == 5 || margin == 12) p_two = Scalar(0.92);
        else if (margin == -8) p_two = clamp(Scalar(0.45) + Scalar(0.35) * a, Scalar(0.1), Scalar(0.85));
        else p_two = Scalar(0.04) * mult;
        if (coach_errs(o)) p_two = 1 - p_two; // a misread of the chart
    }
    const std::string& name = setup_.teams[std::size_t(o)].name;
    if (u01() >= p_two) {
        const Scalar xp_hash = u01() < Scalar(0.5) ? 0 : yards(3.1);
        const FieldGoalResult xp = kick_field_goal(kicker_now(o), Scalar(33), xp_hash, r.fg_block_rate * kick_block_factor(setup_.teams[std::size_t(1 - o)].rush), rng_, setup_.teams[std::size_t(o)].long_snap);
        {
            const std::size_t xi = begin_record(PlayKind::ExtraPoint); // (#14 A1)
            plays_[xi].kicker = kKickerPerson;
            plays_[xi].kick_distance = 33;
            plays_[xi].made = xp.good;
            plays_[xi].blocked = xp.blocked;
        }
        record_field_goal(xp, Scalar(33), xp_hash, true);
        credit_field_goal(o, xp, 33, true);
        if (xp.good) {
            state_.score[std::size_t(o)] += r.extra_point_points;
            note(name + " extra point good");
        } else {
            note(name + " extra point no good");
        }
        return;
    }
    // Two-point try: a goal-line call (pass about 73%), played out by the sim.
    ++stats_[std::size_t(o)].two_pt_att;
    PassSetup s;
    fast_step(s);
    const Team& off = day_[std::size_t(o)]; // game-day ratings (consistency: off days)
    const Team& def = day_[std::size_t(d)];
    s.qb = off.qb;
    s.receivers = off.receivers;
    s.line = off.line;
    s.defenders = def.defenders;
    s.rush = def.rush;
    s.full_line = true;
    s.yards_to_goal = r.two_point_from;
    s.down = 4;
    s.to_go = to_int(r.two_point_from);
    s.seed = (static_cast<std::uint64_t>(rng_.next_u32()) << 32) | rng_.next_u32();
    if (u01() < Scalar(0.27)) s.run = pick_run(u01());
    else {
        static const int short_game[] = {1, 4, 5, 2}; // slant-flat, curl-flat, mesh, smash
        s.play = short_game[rng_.next_below(4)];
    }
    s.personnel = pick_personnel(r.personnel_short, u01());
    s.te_side = u01() < Scalar(0.5) ? 1 : -1;
    s.te_block = off.te_block;
    s.fb_block = off.fb_block;
    s.backers = def.backers;
    s.coverage = u01() < Scalar(0.6) ? Coverage::Cover1 : (u01() < Scalar(0.5) ? Coverage::Cover0 : Coverage::Cover3Match);
    prepare_snap(s, o);
    snap_conditions(s, o);
    momentum_snap(s, o); // #90
    const PassReport rep = PassPlay(s).run();
    {
        const std::size_t ti = begin_record(PlayKind::TwoPoint); // (#14 A1): the try's detail; not in the stats
        plays_[ti].down = 0;
        plays_[ti].yardline = std::uint8_t(100 - to_int(r.two_point_from));
        plays_[ti].distance = std::uint8_t(to_int(r.two_point_from));
        if (ti > 0) { // the scoring play's next situation: this try
            plays_[ti - 1].next_down = 0;
            plays_[ti - 1].next_yardline = plays_[ti].yardline;
            plays_[ti - 1].next_distance = plays_[ti].distance;
        }
        record_snap(plays_[ti], rep, s, to_int(rep.yards));
        plays_[ti].made = rep.touchdown;
        plays_[ti].counted = false;
    }
    count_snaps(rep);
    style_play(rep);
    energy_play(rep, false);
    resilience_after(rep);
    injuries_after(rep); // #93
    const bool good = rep.touchdown;
    if (good) {
        state_.score[std::size_t(o)] += r.two_point_points;
        ++stats_[std::size_t(o)].two_pt_made;
    }
    note(name + " two-point try (" + (s.run >= 0 ? "run" : "pass") + ") " + (good ? "GOOD" : "no good"));
}

bool Game::coach_errs(int team)
{
    // The league tables already include an average coach's mistakes, so only the gap below an
    // average rating (50) adds errors: about 9% at 0, none at 50 and above.
    const Scalar gm = clamp(Scalar(coach_today(team, 0, setup_.teams[std::size_t(team)].hc.game_management)) / 100, 0, 1);
    const Scalar p_err = Scalar(0.25) * std::pow(1 - gm, Scalar(1.5)) - Scalar(0.25) * std::pow(Scalar(0.5), Scalar(1.5));
    return p_err > 0 && u01() < p_err;
}

// ---------------------------------------------------------------------------------------------
// Fourth down: punt, kick, or go for it. Returns true if it kicked (and resolved the kick).
bool Game::fourth_down_kick()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const bool late = (state_.quarter == 4 && state_.clock < 300 * setup_.rules.time_scale()) || state_.quarter >= 5;
    const Scalar fg_dist = static_cast<Scalar>(100 - state_.yardline + 17);

    // Go for it? The league go grid by field position and distance (08-calling-situations.md 12.3),
    // its odds scaled by the head coach's aggression; late-game overrides; a game-management error
    // sometimes picks the conventional kick instead.
    auto& st = stats_[std::size_t(o)];
    ++st.fourth_faced;
    const int togo = state_.distance, yl = state_.yardline;
    if (togo <= 1) {
        ++st.fourth1_faced;
        if (yl > 50) ++st.fourth1_opp_faced;
    }
    // The user's call (rulebook 45): no chart, no fake.
    const FourthCall user = o == fourth_call_team_ ? fourth_call_ : FourthCall::Auto;
    if (user == FourthCall::Go) {
        ++st.fourth_go;
        if (togo <= 1) {
            ++st.fourth1_go;
            if (yl > 50) ++st.fourth1_opp_go;
        }
        return false;
    }
    if (user == FourthCall::Punt) {
        punt();
        return true;
    }
    if (user == FourthCall::FieldGoal) return kick_fourth_down_field_goal(fg_dist);
    static const Scalar grid[7][6] = {
        //  1      2      3      4-5    6-9    10+
        {0.10, 0.03, 0.02, 0.01, 0.00, 0.00},  // own 1-20
        {0.45, 0.20, 0.10, 0.04, 0.01, 0.00},  // own 21-34
        {0.70, 0.45, 0.25, 0.10, 0.03, 0.01},  // own 35-49
        {0.88, 0.70, 0.50, 0.30, 0.10, 0.03},  // opp 50-40
        {0.88, 0.70, 0.55, 0.35, 0.15, 0.05},  // opp 39-30
        {0.75, 0.50, 0.30, 0.12, 0.03, 0.01},  // opp 29-10
        {0.78, 0.45, 0.30, 0.15, 0.05, 0.02},  // opp 9-1 (4th and goal at the 1: most teams go)
    };
    const int row = yl <= 20 ? 0 : yl <= 34 ? 1 : yl <= 49 ? 2 : yl <= 60 ? 3 : yl <= 70 ? 4 : yl <= 90 ? 5 : 6;
    const int col = togo <= 1 ? 0 : togo == 2 ? 1 : togo == 3 ? 2 : togo <= 5 ? 3 : togo <= 9 ? 4 : 5;
    Scalar p_go = grid[row][col];
    const Scalar a = aggression(o);
    const Scalar odds_mult = a >= 0 ? std::pow(Scalar(2.0), a) : std::pow(Scalar(0.45), -a);
    if (p_go > 0 && p_go < 1) {
        const Scalar odds = p_go / (1 - p_go) * odds_mult;
        p_go = odds / (1 + odds);
    }
    if (late && lead > 0 && !(togo <= 1 && yl >= 40 && yl <= 60)) p_go *= Scalar(0.5);
    if (late && lead < -3) p_go = 1;                                                    // a field goal won't do
    if (state_.quarter == 4 && state_.clock < 120 * setup_.rules.time_scale() && lead < 0 && fg_dist > 55) p_go = 1;
    bool go = u01() < p_go;
    if (go && p_go < 1 && coach_errs(o)) go = false;                                    // plays it safe when he shouldn't
    // A blunder (section 26): the call the chart says not to make.
    if (p_go > 0 && p_go < 1 && blunder(o, p_go < Scalar(0.5) ? "goes for it (a blunder)" : "kicks it away (a blunder)")) go = p_go < Scalar(0.5);
    if (go) {
        ++st.fourth_go;
        if (togo <= 1) {
            ++st.fourth1_go;
            if (yl > 50) ++st.fourth1_opp_go;
        }
        return false;
    }

    // A called fake (backlog #48): a rare play by situation - short yardage, not leading late; the
    // head coach's aggression scales the odds, the coordinator the success. Resolved as a roll (the
    // fake's own play isn't built): made - the first down and a few yards; not - the ball at the spot.
    {
        const bool fg_try = fg_dist <= 57;
        const bool spot_ok = fg_try ? fg_dist <= 40 : (yl >= 30 && yl <= 65);
        const Scalar base = fg_try ? r.st_fake_fg : r.st_fake_punt;
        if (togo <= 5 && spot_ok && !(late && lead > 0)) {
            const Scalar odds = base / (1 - base) * odds_mult;
            if (u01() < odds / (1 + odds)) {
                const Team& tm = setup_.teams[std::size_t(o)];
                ++st.fakes;
                ++st.plays;
                const bool made = u01() < r.st_fake_success * (Scalar(0.8) + Scalar(0.4) * Scalar(tm.coaching.st_coach) / 100);
                const int gain = made ? togo + static_cast<int>(rng_.next_below(8)) : static_cast<int>(rng_.next_below(3));
                {
                    const std::size_t fi = begin_record(PlayKind::Fake); // (#14 A1)
                    plays_[fi].yards = std::int16_t(gain);
                    plays_[fi].first_down = made;
                    plays_[fi].made = made;
                    plays_[fi].kicker = fg_try ? kKickerPerson : kPunterPerson;
                }
                note(tm.name + (fg_try ? " FAKE field goal" : " FAKE punt") + (made ? " - first down, " : " - stopped, ") + std::to_string(gain) + " yards");
                if (made) {
                    ++st.fakes_made;
                    ++st.first_downs;
                    state_.yardline = std::min(99, state_.yardline + gain);
                    state_.down = 1;
                    state_.distance = std::min(10, 100 - state_.yardline);
                    end_play(6, false);
                } else {
                    const int at = std::min(99, state_.yardline + gain);
                    end_play(6, true);
                    if (!state_.over) turnover(d, 100 - at);
                }
                return true;
            }
        }
    }
    if (fg_dist <= 57) return kick_fourth_down_field_goal(fg_dist);

    punt();
    return true;
}

// A fourth-down field goal from fg_dist yards (the chart's, or the user's call from anywhere): the kick is played live.
bool Game::kick_fourth_down_field_goal(Scalar fg_dist)
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    // (The kick is live: kick_field_goal. The old make-rate table, fg_make, was read by nothing and is gone - audit Part 3.)
    stats_[std::size_t(o)].fg_att++;
    ++stats_[std::size_t(o)].plays;
    const Scalar hash = (u01() < Scalar(0.35) ? 0 : (u01() < Scalar(0.5) ? 1 : -1)) * yards(3.1);
    const FieldGoalResult fg = kick_field_goal(kicker_now(o), fg_dist, hash, r.fg_block_rate * kick_block_factor(setup_.teams[std::size_t(1 - o)].rush), rng_, setup_.teams[std::size_t(o)].long_snap);
    if (fg.bad_snap) note(setup_.teams[std::size_t(o)].name + (fg.no_kick ? " BAD SNAP, the hold never gets down" : " bad snap, the hold is bobbled"));
    {
        const std::size_t gi = begin_record(PlayKind::FieldGoal); // (#14 A1)
        plays_[gi].kicker = kKickerPerson;
        plays_[gi].kick_distance = std::uint8_t(to_int(fg_dist));
        plays_[gi].made = fg.good;
        plays_[gi].blocked = fg.blocked;
    }
    record_field_goal(fg, fg_dist, hash, false);
    credit_field_goal(o, fg, to_int(fg_dist), false);
    if (fg.good) {
        state_.score[std::size_t(o)] += r.field_goal_points;
        stats_[std::size_t(o)].fg_made++;
        note(setup_.teams[std::size_t(o)].name + " field goal from " + std::to_string(to_int(fg_dist)) + " is GOOD");
        end_play(5, true);
        if (!state_.over) kickoff(d);
    } else {
        note(setup_.teams[std::size_t(o)].name + " field goal from " + std::to_string(to_int(fg_dist)) + " is no good");
        const int spot = std::max(20, 100 - (state_.yardline - 7));
        end_play(5, true);
        if (!state_.over) turnover(d, spot);
    }
    return true;
}

// A punt, played live (kickplay.h): the punter's distance and hang, the gunners and the coverage,
// the return team's jams and wall, the returner's choice (field it, fair-catch it, let it go). From
// his own 42 on he aims inside the 10 instead of kicking it through the end zone.
void Game::punt()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const std::string& kick = setup_.teams[std::size_t(o)].name;
    const std::string& recv = setup_.teams[std::size_t(d)].name;
    stats_[std::size_t(o)].punts++;
    ++stats_[std::size_t(o)].plays;
    const int los = state_.yardline;
    // The punt, played live (Rob 2026-11-19; kickplay.h).
    {
        const Team& kt = setup_.teams[std::size_t(o)];
        KickSetup ks;
    fast_step(ks);
        ks.type = KickType::Punt;
        ks.seed = (static_cast<std::uint64_t>(rng_.next_u32()) << 32) | rng_.next_u32();
        ks.spot = static_cast<Scalar>(100 - los);
        ks.pin = los >= r.punt_pin_from;
        ks.kicker = kt.punter;
        st_units(ks, o); // the units from the depth charts (backlog #48)
        ks.punt_touchback = static_cast<Scalar>(r.punt_touchback);
        ks.punt_block_rate = r.punt_blocked;
        ks.long_snap = kt.long_snap;
        plays_[begin_record(PlayKind::Punt)].kicker = kPunterPerson; // (#14 A1; filled after the kick)
        record_kick(ks, o);
        const KickReport kr = run_kick(ks);
        st_after_kick();
        credit_return(d, kr, true);
        kicks_.back().result = kr.result;
        kicks_.back().spot = kr.spot;
        if (kr.bad_snap) note(kick + " BAD SNAP on the punt");
        // Style stats (#74): a punt the returner fielded or fair-caught.
        if (kr.result == KickResult::FairCatch || kr.result == KickResult::Returned || kr.result == KickResult::ReturnTD || kr.result == KickResult::MuffLost) {
            StyleLine& rs = style_[std::size_t(d)][std::size_t(st_returner_ >= 0 ? st_returner_ : int(kPersonRET))];
            ++rs.punts_fielded;
            rs.fair_catches += kr.result == KickResult::FairCatch;
        }
        int spot = std::clamp(to_int(kr.spot), 1, 99);
        if (kr.result == KickResult::Returned) spot = st_return_foul(d, spot);
        // Per-player stats: the punter's line (net as the team's punt_net_sum, below).
        StatLine& pl = spec_line_[std::size_t(o)][1];
        ++pl.punts;
        const int gross = kr.result == KickResult::Blocked ? 0 : to_int(kr.gross);
        pl.punt_yards += gross;
        pl.punt_long = std::max(pl.punt_long, gross);
        pl.punts_blocked += kr.result == KickResult::Blocked;
        pl.punt_touchbacks += kr.result == KickResult::Touchback;
        pl.punts_in20 += kr.result != KickResult::ReturnTD && kr.result != KickResult::MuffLost && kr.result != KickResult::Touchback && spot < 20;
        pl.punt_net += kr.result == KickResult::ReturnTD ? los - 100 : (100 - spot) - los;
        {
            const std::size_t pi = plays_.size() - 1; // begun before the kick (below, kick_record_)
            PlayRecord& rec = plays_[pi];
            rec.kick_distance = std::uint8_t(std::clamp(gross, 0, 255));
            rec.kick_net = std::int8_t(std::clamp(kr.result == KickResult::ReturnTD ? los - 100 : (100 - spot) - los, -127, 127));
            rec.kick_result = std::uint8_t(kr.result);
            rec.blocked = kr.result == KickResult::Blocked;
            rec.touchback = kr.result == KickResult::Touchback;
            rec.inside20 = kr.result != KickResult::ReturnTD && kr.result != KickResult::MuffLost && kr.result != KickResult::Touchback && spot < 20;
            rec.turnover = kr.result == KickResult::MuffLost;
            rec.touchdown = kr.result == KickResult::ReturnTD;
            if (kr.result == KickResult::Returned || kr.result == KickResult::ReturnTD || kr.result == KickResult::FairCatch || kr.result == KickResult::MuffLost)
                rec.returner = std::int8_t(st_returner_ >= 0 ? st_returner_ : int(kPersonRET));
            if (kr.result == KickResult::Returned || kr.result == KickResult::ReturnTD) rec.return_yards = std::int16_t(to_int(kr.return_yards));
        }
        if (kr.result == KickResult::ReturnTD) {
            note(kick + " punt, " + recv + " return it for a TOUCHDOWN");
            stats_[std::size_t(o)].punt_net_sum += los - 100;
            end_play(10, true);
            if (state_.over) return;
            turnover(d, 50);
            score_touchdown();
            if (!state_.over) kickoff(o);
            return;
        }
        if (kr.result == KickResult::MuffLost) {
            note(kick + " punt MUFFED, " + kick + " recover at the " + std::to_string(spot));
            stats_[std::size_t(o)].punt_net_sum += (100 - spot) - los;
            end_play(8, true);
            if (!state_.over) turnover(o, 100 - spot);
            return;
        }
        stats_[std::size_t(o)].punt_net_sum += (100 - spot) - los;
        note(kick + " punt (" + to_string(kr.result) + "), " + recv + " ball at their " + std::to_string(spot));
        end_play(8, true);
        if (!state_.over) turnover(d, spot);
        return;
    }
}

// ---------------------------------------------------------------------------------------------
// The play callers.
PassSetup Game::setup_for_next()
{
    const Rules& r = setup_.rules;
    // Fourth-down kicks and kneel-downs are resolved here without a play.
    while (!state_.over) {
        if (state_.down == 4 && fourth_down_kick()) continue;
        const int o = state_.offense, d = 1 - o;
        const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
        // Victory formation: leading, and the defence can't stop the clock enough to get it back.
        // (40 s a down: the play clock, as the time between snaps runs it - an accelerated clock's milking runoff in
        // proportion, rulebook 45.)
        const Scalar per_down = Scalar(40) * setup_.rules.milk_runoff / Scalar(39);
        const Scalar can_burn = static_cast<Scalar>(5 - state_.down) * per_down - static_cast<Scalar>(state_.timeouts[std::size_t(d)]) * per_down;
        if (state_.quarter == 4 && lead > 0 && state_.clock_running && state_.clock <= can_burn && state_.down < 4) {
            ++stats_[std::size_t(o)].plays;
            ++stats_[std::size_t(o)].rush_att;
            stats_[std::size_t(o)].rush_yards -= 1;
            {
                const std::size_t ki = begin_record(PlayKind::Kneel); // (#14 A1)
                plays_[ki].passer = plays_[ki].carrier = std::int8_t(unavailable(o, kPersonQB) ? kPersonQB2 : kPersonQB);
                plays_[ki].yards = -1;
            }
            const std::size_t kq = std::size_t(unavailable(o, kPersonQB) ? kPersonQB2 : kPersonQB); // (#93: the backup if he's in)
            ++line_[std::size_t(o)][kq].rush_att; // (the QB's kneel is a carry for -1, as in the NFL's books)
            --line_[std::size_t(o)][kq].rush_yards;
            note(setup_.teams[std::size_t(o)].name + " kneel");
            state_.yardline = std::max(1, state_.yardline - 1);
            ++state_.down;
            ++state_.distance;
            end_play(2, false);
            continue;
        }
        if (presnap_foul()) continue;
        // A blunder (section 26): a timeout burned for nothing (confusion at the line).
        if (state_.timeouts[std::size_t(state_.offense)] > 0 && blunder(state_.offense, "timeout (wasted)")) {
            --state_.timeouts[std::size_t(state_.offense)];
            state_.clock_running = false;
            energy_rest(r.energy.timeout_recovery);
        }
        break;
    }
    fourth_call_ = FourthCall::Auto; // (the user's call is for this snap only)

    const int o = state_.offense, d = 1 - o;
    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const int dist = state_.distance;
    const bool late = state_.quarter >= 4 && state_.clock < 300 * setup_.rules.time_scale();

    // Run or pass: the league call table by down, distance, field zone, score and clock
    // (08-calling-situations.md 12.1-12.2); in neutral situations shifted by the play-caller's run <-> pass
    // tendency (#95).
    const int dn = state_.down, yl = state_.yardline;
    const bool early = dn <= 2;
    Scalar p_pass = 0.50;
    if (dn == 1) p_pass = dist >= 15 ? Scalar(0.62) : (yl <= 10 ? Scalar(0.42) : Scalar(0.50));
    else if (dn == 2) p_pass = dist <= 3 ? Scalar(0.40) : (dist <= 6 ? Scalar(0.52) : (dist <= 10 ? Scalar(0.61) : Scalar(0.68)));
    else if (dn == 3) p_pass = dist <= 1 ? Scalar(0.35) : (dist == 2 ? Scalar(0.55) : (dist <= 6 ? Scalar(0.87) : (dist <= 10 ? Scalar(0.93) : Scalar(0.88))));
    else p_pass = dist <= 1 ? Scalar(0.40) : (dist <= 3 ? Scalar(0.70) : Scalar(0.92));
    if (early && yl >= 80) p_pass = yl >= 95 ? Scalar(0.45) : (yl >= 90 ? Scalar(0.50) : Scalar(0.53));
    const bool second_half = state_.quarter >= 3;
    const bool q4 = state_.quarter >= 4;
    bool neutral = early;
    if (early) {
        const Scalar table = p_pass;
        if (q4 && lead <= -9) p_pass = Scalar(0.85);
        else if (late && lead < 0) p_pass = Scalar(0.80);
        if (state_.clock < 120 * setup_.rules.time_scale() && lead <= 0 && (state_.quarter == 2 || q4)) p_pass = state_.quarter == 2 ? Scalar(0.75) : Scalar(0.90);
        if (late && lead >= 1 && lead <= 8) p_pass = Scalar(0.30);            // four-minute offense
        else if (q4 && lead >= 9) p_pass = Scalar(0.35);
        neutral = p_pass == table;
    }
    if (second_half && lead >= 17) p_pass -= Scalar(0.10), neutral = false;
    if (second_half && lead <= -17) p_pass += Scalar(0.12), neutral = false;
    // The play-caller's run <-> pass tendency (#95, rulebook 28): neutral situations only (1st and 2nd down,
    // no score-and-clock override), 0.08 x (t - 10) / 10 above 10 and / 9 below (1: 8 points more runs).
    if (neutral) {
        const int pf = std::clamp(caller_tend(o, true).pass_first, 1, 20);
        if (pf != 10) p_pass += Scalar(0.08) * Scalar(pf - 10) / Scalar(pf > 10 ? 10 : 9);
    }
    // A poor call (play-calling, section 26): run or pass at even odds, the concept from the whole
    // menu - whatever the down and distance.
    const bool poor_offense = poor_call(o, true);
    if (poor_offense) p_pass = Scalar(0.5);
    Scalar p_run = 1 - clamp(p_pass, Scalar(0.05), Scalar(0.97));

    PassSetup s;
    fast_step(s);
    const Team& off = day_[std::size_t(o)]; // game-day ratings (consistency: off days)
    const Team& def = day_[std::size_t(d)];
    s.qb = off.qb;
    s.receivers = off.receivers;
    s.line = off.line;
    s.defenders = def.defenders;
    s.rush = def.rush;
    s.full_line = true;
    s.protection_menu = r.protection_menu; // the offense calls its protection from the whole menu (Rob 2026-11-20)
    s.width_by_group = r.width_by_group;
    s.yards_to_goal = static_cast<Scalar>(100 - state_.yardline);
    s.down = state_.down;
    s.to_go = dist;
    s.fouls = r.penalties;
    s.foul_rates = r.fouls;
    s.seed = (static_cast<std::uint64_t>(rng_.next_u32()) << 32) | rng_.next_u32();

    // Personnel (Rob 2026-11-18; T): mostly 11, two tight ends (12) or a fullback (21) in short
    // yardage and at the goal line, four wide (10) on 3rd and long (Rules::personnel_*). Heavy sets
    // run more: the run chance scales by personnel (Rules::personnel_run).
    const bool short_yardage = (state_.down >= 3 && dist <= 2) || s.yards_to_goal <= 3;
    s.personnel = pick_personnel(short_yardage ? r.personnel_short : state_.down >= 3 && dist >= 7 ? r.personnel_long : r.personnel_mix, u01());
    s.te_side = u01() < Scalar(0.5) ? 1 : -1;
    s.te_block = off.te_block;
    s.fb_block = off.fb_block;
    s.backers = def.backers;
    p_run = clamp(p_run * r.personnel_run[std::size_t(personnel_slot(s.personnel))], Scalar(0.03), Scalar(0.95));
    if (u01() < p_run) {
        s.run = pick_run(u01());
        // Options on inside zone (Rob 2026-11-19; T): from 10 and 11 personnel, an RPO (the bubble
        // tag) on 30% of them, a zone read on 25% of the rest.
        if (run_book()[std::size_t(s.run)].scheme == RunScheme::InsideZone && (s.personnel == 10 || s.personnel == 11)) {
            if (u01() < Scalar(0.3)) s.rpo = true;
            else if (u01() < Scalar(0.25)) s.zone_read = true;
        }
    } else {
        // Concepts that fit the distance: quick game when it's short, shots and intermediate
        // routes when it's long. With a tight end the tight-end concepts join in: Y-option on
        // short and medium downs, stick-nod as a shot, PA cross on early downs (6, 7, 8).
        const bool te = s.personnel != 10;
        std::vector<int> pool;
        // (#34 step 2b: four verticals only on long distances, curl-flat joins them there. T: verticals
        // in every pool were 18% of throws and their outside go routes 2% each.)
        // The concepts whose first reads are the outside receivers - slant-flat, smash, outs - twice
        // (T: the outside receivers drew 22% of targets, NFL ~36%).
        if (dist <= 3) pool = {1, 1, 4, 5, 2, 2};
        else if (dist >= 7) pool = {0, 2, 2, 3, 5, 4, 12, 12};
        else pool = {1, 1, 2, 2, 3, 4, 5, 12, 12};
        if (te && dist <= 6) pool.push_back(6);
        if (te && state_.down <= 2 && dist >= 4) pool.push_back(8); // play-action: early downs (NFL ~25% of early-down dropbacks)
        if (te && state_.down <= 2 && dist >= 3) pool.push_back(9); // the bootleg (Rob 2026-11-19)
        // Screens (Rob 2026-11-19; NFL: about a tenth of passes): the bubble on half the early-down
        // calls from three or more to go, the back's slip screen on half the 2nd-and-longs (T: in
        // every eligible pool, and on 3rd and long too, they cost 1.9 points a game and 3rd-and-7-10
        // fell to 30.5%).
        if (state_.down <= 2 && dist >= 3 && u01() < kBubbleCall) pool.push_back(10);
        if (state_.down <= 2 && dist >= 7 && u01() < kSlipCall) pool.push_back(11);
        if (te && dist >= 4 && u01() < Scalar(0.3)) pool.push_back(7); // a shot: now and then (T: every time it was eligible, 7.8 yards a pass attempt)
        if (heavy_personnel(s.personnel)) {
            // Heavy sets (Rob 2026-11-18; T): no concepts built on a slot receiver - smash, curl-flat
            // and mesh need him, and from 12 / 21 he's a blocker (T: 2.2-3.9 yards a dropback). Verticals
            // with the tight ends up the seams, dagger, slant-flat, Y-option, and play-action twice
            // over on early downs and in short yardage (NFL: play-action is heaviest from 12 and 21).
            pool = {0, 1, 3, 12};
            if (dist <= 6) pool.push_back(6);
            if (state_.down <= 2 || dist <= 3) pool.insert(pool.end(), {8, 8, 9});
            if (dist >= 4 && u01() < Scalar(0.3)) pool.push_back(7);
        }
        if (poor_offense) pool = {0, 1, 2, 3, 4, 5};
        // A good call (section 28): at the defence's lean - its coordinator's man dial 55+ (man
        // beaters: slant-flat, mesh, Y-option) or 45- (zone beaters: smash, dagger, curl-flat,
        // stick-nod) - from the concepts that fit the down. A neutral defence: no change.
        if (!poor_offense && good_call(o, true)) {
            const int lean = def.dc.man_lean >= 55 ? 1 : def.dc.man_lean <= 45 ? -1 : 0;
            std::vector<int> fit;
            for (int c : pool) {
                const bool man_beater = c == 1 || c == 5 || c == 6;
                const bool zone_beater = c == 2 || c == 3 || c == 4 || c == 7;
                if ((lean > 0 && man_beater) || (lean < 0 && zone_beater)) fit.push_back(c);
            }
            if (!fit.empty()) pool = fit;
        }
        s.play = pool[rng_.next_below(static_cast<std::uint32_t>(pool.size()))];
        s.motion = (s.personnel == 10 || s.personnel == 11) && u01() < r.motion_rate; // pre-snap motion (Rob 2026-11-19)
    }
    // The flexed tight end (section 30): from 11 personnel, more on passing downs.
    if (s.personnel == 11) s.te_flex = u01() < (state_.down >= 3 && dist >= 4 ? r.te_flex_rate_passing : r.te_flex_rate);
    // Under centre (QB realism step 2): passes only, never with a flexed tight end or a concept with its
    // own set time (the bubble, the RB screen); heavier sets, play-action and short yardage more.
    if (s.run < 0 && s.play >= 0 && !s.te_flex && playbook()[std::size_t(s.play)].set_time <= 0) {
        Scalar p = r.under_center_rate[std::size_t(personnel_slot(s.personnel))];
        if (playbook()[std::size_t(s.play)].fake > 0) p = min(Scalar(0.85), p * 3);
        if (state_.down >= 3 && dist >= 4) p *= Scalar(0.25);
        else if (dist <= 2) p *= Scalar(1.5);
        if ((state_.quarter == 2 || state_.quarter >= 4) && state_.clock < 120 * setup_.rules.time_scale()) p *= Scalar(0.15);
        s.under_center = u01() < p;
    }

    // The defensive call sheet (docs/coverage-next.md item 4): the NFL mix, shifted by situation
    // (more man on 3rd and short and in the red zone, more two-high and fire zones on 3rd and long,
    // Cover 0 on 3rd and short and at the goal line) and scaled by the coordinator's dials. It only
    // uses what a coordinator can know: down, distance, field position, the clock, the personnel.
    const Coordinator& dc = def.dc;
    // Base mix: about a quarter of snaps bring five or more (NFL ~26%): fire zones, Cover 0 and
    // the Cover 1 robber blitz.
    // Cover 6 / 8 (docs/defensive-variants.md 4.6; NFL ~8% of dropbacks) took 0.07 from quarters and palms
    // (the quarters family was 0.23 against the NFL's 14-16%).
    std::array<Scalar, kCoverageCount> w{Scalar(0.21), Scalar(0.08), Scalar(0.18), Scalar(0.08), Scalar(0.04),
                                         Scalar(0.11), Scalar(0.05), Scalar(0.03), Scalar(0.04), Scalar(0.11), Scalar(0.07)};
    auto scale = [&](Coverage c, Scalar f) { w[static_cast<std::size_t>(c)] *= f; };
    // 3rd and medium: the pressure down.
    const bool third_medium = state_.down >= 3 && dist >= 3 && dist <= 10;
    if (third_medium) {
        scale(Coverage::Cover0, Scalar(1.5));
        scale(Coverage::FireZone, Scalar(1.5));
        scale(Coverage::Cover1, Scalar(1.2));
    }
    if (state_.down >= 3 && dist <= 3) {
        scale(Coverage::Cover1, Scalar(1.8));
        scale(Coverage::Man2, Scalar(1.5));
        scale(Coverage::Cover0, Scalar(2.0));
    }
    if (state_.down >= 3 && dist >= 7) {
        scale(Coverage::Cover1, Scalar(0.8));
        scale(Coverage::Cover0, Scalar(0.5));
        scale(Coverage::FireZone, Scalar(1.5));
        for (Coverage c : {Coverage::Cover2, Coverage::Cover4, Coverage::Palms, Coverage::Man2, Coverage::Tampa2, Coverage::Cover6}) scale(c, Scalar(1.5));
    }
    if (state_.yardline >= 80) {
        scale(Coverage::Cover1, Scalar(1.6));
        scale(Coverage::Man2, Scalar(1.4));
        scale(Coverage::Cover0, Scalar(state_.yardline >= 95 ? 2.5 : 1.5));
    }
    // Personnel (T; Rob 2026-11-18): an in-line tight end draws a safety down (single-high), four
    // wide spreads the defence into two-high shells.
    // Two tight ends or a fullback (12, 21) more so: base defence, a safety down.
    const bool heavy = heavy_personnel(s.personnel);
    for (Coverage c : {Coverage::Cover2, Coverage::Tampa2, Coverage::Cover4, Coverage::Palms, Coverage::Man2, Coverage::Cover6})
        scale(c, heavy ? Scalar(0.7) : s.personnel == 11 ? Scalar(0.85) : Scalar(1.3));
    for (Coverage c : {Coverage::Cover1, Coverage::Cover3, Coverage::Cover3Match})
        scale(c, heavy ? Scalar(1.2) : s.personnel == 11 ? Scalar(1.1) : Scalar(0.9));
    // The run threat (#34 the back, Rob 2026-11-21; T): a strong run game draws a safety into the box -
    // single-high (Cover 1, 3, 3 Match) x(1 + 0.8 k), two-high x(1 - 0.5 k), k = the threat x the
    // situation x his coordinator. The threat: 0.6 x (the starting back's running ratings - 75) / 20 and,
    // after 8 carries, 0.4 x (this game's yards a carry - 4.3) / 2 (each -1..1). The situation: 1 on
    // 1st / 2nd and 10 or less and 3rd and 2 or less, 0.3 on 3rd and 5+, else 0.6. The coordinator: 0.5 +
    // play calling / 100 (1 at 50). A weak run game lets him play two-high more.
    Scalar run_k = 0; // the run threat as the coordinator weighs it (below; Cover 3's variant reads it too)
    {
        const SkillRatings& rb = off.receivers[4];
        const Scalar back_q = Scalar(rb.speed + rb.elusiveness + rb.break_tackle + rb.leg_drive + rb.vision) / 5;
        Scalar threat = Scalar(0.6) * clamp((back_q - 75) / 20, Scalar(-1), Scalar(1));
        const TeamStats& ts = stats_[std::size_t(o)];
        if (ts.rush_att >= 8) threat += Scalar(0.4) * clamp((Scalar(ts.rush_yards) / Scalar(ts.rush_att) - Scalar(4.3)) / 2, Scalar(-1), Scalar(1));
        const bool run_down = (state_.down <= 2 && dist <= 10) || (state_.down >= 3 && dist <= 2);
        const Scalar sit = run_down ? Scalar(1) : (state_.down >= 3 && dist >= 5) ? Scalar(0.3) : Scalar(0.6);
        Scalar k = threat * sit * (Scalar(0.5) + clamp(Scalar(dc.play_calling) / 100, Scalar(0), Scalar(1)));
        // The defensive play-caller's run <-> pass tendency (#95, rulebook 28): built to stop the run (1)
        // plays as if the run threat were 0.6 higher (the box safety down more), built to stop the pass
        // (20) 0.6 lower.
        const int dpf = std::clamp(caller_tend(d, false).pass_first, 1, 20);
        if (dpf != 10) k -= Scalar(0.6) * Scalar(dpf - 10) / Scalar(dpf > 10 ? 10 : 9);
        run_k = k;
        for (Coverage c : {Coverage::Cover1, Coverage::Cover3, Coverage::Cover3Match}) scale(c, max(Scalar(0.2), 1 + Scalar(0.8) * k));
        for (Coverage c : {Coverage::Cover2, Coverage::Tampa2, Coverage::Cover4, Coverage::Palms, Coverage::Man2, Coverage::Cover6}) scale(c, max(Scalar(0.2), 1 - Scalar(0.5) * k));
    }
    // Two-minute defense: no blitzing, keep everything in front.
    const bool two_minute = (state_.quarter == 2 || state_.quarter >= 4) && state_.clock < 120 * setup_.rules.time_scale() && lead < 0;
    // The package (Rob 2026-11-20; section 30): matched to the personnel, the dime on passing downs.
    {
        std::array<Scalar, 4> pw = r.package_mix[std::size_t(personnel_slot(s.personnel))];
        if (state_.down >= 3 && dist >= 7) pw[2] *= r.package_dime_long;
        if (two_minute) pw[2] *= r.package_dime_two_minute;
        if (s.te_flex) pw[3] *= r.package_flex_big;
        Scalar tot = 0;
        for (Scalar v : pw) tot += v;
        const DefPackage order[4] = {DefPackage::Base, DefPackage::Nickel, DefPackage::Dime, DefPackage::BigNickel};
        s.package = heavy_personnel(s.personnel) ? DefPackage::Base : DefPackage::Nickel;
        if (tot > 0) {
            Scalar u = u01() * tot;
            for (int k = 0; k < 4; ++k) {
                if (u < pw[std::size_t(k)]) {
                    s.package = order[k];
                    break;
                }
                u -= pw[std::size_t(k)];
            }
        }
    }
    if (two_minute) {
        scale(Coverage::Cover0, Scalar(0.2));
        scale(Coverage::FireZone, Scalar(0.5));
        for (Coverage c : {Coverage::Cover2, Coverage::Cover4, Coverage::Tampa2, Coverage::Cover6}) scale(c, Scalar(1.6));
    }
    const Scalar aggressive = Scalar(0.3) + Scalar(1.4) * clamp(Scalar(dc.aggression) / 100, 0, 1); // 1.0 at 50
    const Scalar man = Scalar(0.5) + clamp(Scalar(dc.man_lean) / 100, 0, 1);                          // 1.0 at 50
    for (Coverage c : {Coverage::Cover0, Coverage::FireZone}) scale(c, aggressive);
    for (Coverage c : {Coverage::Cover1, Coverage::Man2, Coverage::Cover0}) scale(c, man);
    // A poor call (section 26): the league's base mix, whatever the situation. A good call (section
    // 28): the situation's favourites more so - every weight to the power 1.5.
    if (poor_call(d, false))
        w = {Scalar(0.21), Scalar(0.08), Scalar(0.18), Scalar(0.08), Scalar(0.04), Scalar(0.11), Scalar(0.05), Scalar(0.03), Scalar(0.04), Scalar(0.11), Scalar(0.07)};
    else if (good_call(d, false))
        for (Scalar& v : w) v = std::pow(v, Scalar(1.5));
    Scalar total = 0;
    for (Scalar v : w) total += v;
    Scalar pick = u01() * total;
    s.coverage = Coverage::Cover3;
    for (int c = 0; c < kCoverageCount; ++c) {
        if ((pick -= w[std::size_t(c)]) < 0) {
            s.coverage = static_cast<Coverage>(c);
            break;
        }
    }
    s.disguise = clamp(Scalar(dc.disguise) / 100, 0, 1);
    // More disguise (Rob 2026-11-20; R: 13 10, T): the mug look on 10% of Cover 0 and fire-zone calls
    // and 5% of the other zone calls (T: at 15% / 8%, 21.2 points and 2.88 sacks a team a game) (not the robber blitz or 2-Man / Cover 1), press-bail on 10% of
    // Cover 3 / 3 Match - all x the disguise dial / 30 (its league average). Not inside the 5.
    {
        const Scalar dk = clamp(Scalar(dc.disguise) / 30, 0, Scalar(3));
        const bool pressure = s.coverage == Coverage::Cover0 || s.coverage == Coverage::FireZone;
        const bool zone = s.coverage == Coverage::Cover2 || s.coverage == Coverage::Tampa2 || s.coverage == Coverage::Cover3 ||
                          s.coverage == Coverage::Cover3Match || s.coverage == Coverage::Cover4 || s.coverage == Coverage::Palms ||
                          s.coverage == Coverage::Cover6;
        const Scalar um = u01(), up = u01();
        const Scalar mug_rate = (pressure ? Scalar(0.10) : Scalar(0.05)) * dk;
        // Double or single (Rob 2026-11-20): the double mug on 70% of the pressure looks and half the
        // Cover 3 / 3 Match ones; the two-high calls mug single only. (One roll: um below the double
        // share of the rate is a double mug.)
        const bool c3 = s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match;
        const Scalar dbl = pressure ? Scalar(0.7) : c3 ? Scalar(0.5) : Scalar(0);
        if ((pressure || zone) && state_.yardline < 95 && um < mug_rate) s.mug = um < mug_rate * dbl ? MugLook::Double : MugLook::Single;
        s.press_bail = (s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match) && up < Scalar(0.10) * dk;
    }
    // Cover 1 with the robber sent: about 45% of Cover 1 calls at league average, 60% on 3rd and medium.
    s.blitz = s.coverage == Coverage::Cover1 && !two_minute && u01() < Scalar(third_medium ? 0.6 : 0.45) * aggressive;
    // Simulated pressure (13 10): a Mike creeper on Cover 3 / 3 Match calls - 26% sims x 40%
    // creepers, x1.5 on 2nd down and 3rd-and-3-to-7, scaled by the aggression dial.
    if ((s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match) && !two_minute) {
        const bool sim_down = state_.down == 2 || (state_.down == 3 && dist >= 3 && dist <= 7);
        s.creeper = u01() < Scalar(0.26 * 0.4) * (sim_down ? Scalar(1.5) : Scalar(1)) * aggressive;
    }
    // Four-man games (13 7.3): a Tex stunt on 18% of four-man rushes, x1.5 on 3rd and 7+, x1.3 in the
    // two-minute drill, x0.5 on 1st and 10.
    if (!s.blitz && !s.creeper && s.coverage != Coverage::Cover0 && s.coverage != Coverage::FireZone) {
        Scalar rate = Scalar(0.18);
        if (state_.down == 3 && dist >= 7) rate *= Scalar(1.5);
        if (two_minute) rate *= Scalar(1.3);
        if (state_.down == 1 && dist >= 10) rate *= Scalar(0.5);
        s.stunt = u01() < rate;
        // E-T games on 40% of them (T: the research lists Tex and E-T as the two common two-man games).
        // Twists (the two tackles) on 15% (Rob 2026-11-20; T: on 20%, 2.80 sacks a team a game).
        if (s.stunt) {
            const Scalar k = u01();
            s.stunt_kind = k < Scalar(0.35) ? StuntKind::ET : k < Scalar(0.5) ? StuntKind::Twist : StuntKind::Tex;
        }
    }
    // The front (Rob 2026-11-19; section 16, *Fronts*; mix T): inside the 3, or 3rd / 4th and 1,
    // the goal-line front on 70%; 3rd / 4th and 7+ and the two-minute drill a pass-rush mix (wide
    // 9 45%, even 35%, over and under 10% each); otherwise even 30%, over 35%, under 25%, wide 9
    // 10%. A slant on 15% of other early-down snaps (8% later), either way.
    {
        const bool goal_line = state_.yardline >= 97 || (state_.down >= 3 && dist <= 1);
        const bool passing = (state_.down >= 3 && dist >= 7) || two_minute;
        const Scalar fr = u01();
        if (goal_line && fr < Scalar(0.7)) s.front = Front::GoalLine;
        else if (passing) s.front = fr < Scalar(0.3) ? Front::Wide : fr < Scalar(0.8) ? Front::Even : fr < Scalar(0.9) ? Front::Over : Front::Under;
        else s.front = fr < Scalar(0.3) ? Front::Even : fr < Scalar(0.65) ? Front::Over : fr < Scalar(0.9) ? Front::Under : Front::Wide;
        // The coordinator's dials (Rob 2026-11-20): the odd front (a 3-4 look) on 15% of the other
        // snaps at 50 (0-30%), 6% on passing downs; the slant rate x (slant / 50).
        const Scalar odd = (passing ? Scalar(0.06) : Scalar(0.15)) * clamp(Scalar(dc.odd_front) / 50, 0, 2);
        const Scalar fo = u01();
        if (s.front != Front::GoalLine && fo < odd) s.front = Front::Odd;
        const Scalar slant_k = clamp(Scalar(dc.slant) / 50, 0, 2);
        if (s.front != Front::GoalLine && u01() < (state_.down <= 2 ? Scalar(0.15) : Scalar(0.08)) * slant_k) s.slant = u01() < Scalar(0.5) ? 1 : -1;
    }
    // Rushers in coverage (Rob 2026-11-20; placeholders until checked against real rates): the zone
    // exchange on 15% of odd-front snaps (the outside linebacker drops), 10% of fire zones and 3% of
    // Cover 3 / 3 Match (a sim pressure) - the last two x the aggression dial. Not with a creeper,
    // not in the two-minute drill; on a run the call is off. (T: at 20% / 6%, 2.96 sacks a team a game.)
    {
        const bool c3 = s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match;
        const bool eligible = c3 || s.coverage == Coverage::FireZone || s.coverage == Coverage::Cover2 || s.coverage == Coverage::Tampa2;
        Scalar rate = s.front == Front::Odd ? Scalar(0.15) : 0;
        if (s.coverage == Coverage::FireZone) rate = max(rate, Scalar(0.10) * aggressive);
        else if (c3) rate = max(rate, Scalar(0.03) * aggressive);
        const Scalar ux = u01();
        if (eligible && !s.creeper && !two_minute && ux < rate) s.exotic = Exotic::ZoneExchange;
    }
    // Bracket the offense's clear best receiver (by speed, routes and hands) in man.
    if ((s.coverage == Coverage::Cover1 && !s.blitz) || s.coverage == Coverage::Man2) {
        int best = -1;
        Scalar best_r = 0, sum = 0;
        for (int k = 0; k < 4; ++k) {
            const SkillRatings& rr = off.receivers[std::size_t(k)];
            const Scalar v = Scalar(rr.speed + rr.route_running + rr.catching) / 3;
            sum += v;
            if (v > best_r) {
                best_r = v;
                best = k;
            }
        }
        const Scalar margin = best_r - (sum - best_r) / 3;
        if (best >= 0 && margin >= 4 && u01() < Scalar(0.8) * clamp(Scalar(dc.bracket) / 100, 0, 1)) s.bracket = best;
    }
    // Cover 1's variant (#34 round 4, Rob 2026-11-21; T): Rat on 35% of Cover 1 calls (not the robber blitz),
    // leaning on the matchup - who the linebacker would cover (the in-line tight end, else the back) against
    // the linebacker, each's speed, routes / coverage and hands / reads averaged, compared with the same
    // matchup between two average teams: x(1 + 1.5 x tilt x (0.5 + play calling / 100)), tilt = that edge /
    // 15 (-1..1), 10-90%. A star tight end draws the safety; a weak one leaves the robber.
    if (s.coverage == Coverage::Cover1 && !s.blitz) {
        const bool te_in = s.personnel >= 11 && !s.te_flex;
        auto threat = [&](const Team& t) {
            const SkillRatings& r = te_in ? t.tight_end : t.receivers[4];
            return Scalar(r.speed + r.route_running + r.catching) / 3;
        };
        auto cover = [&](const Team& t) {
            const SkillRatings& r = te_in ? t.backers[0] : t.defenders[4];
            return Scalar(r.speed + r.man_coverage + r.reading_offense) / 3;
        };
        static const Team avg{};
        const Scalar tilt = clamp(((threat(off) - cover(def)) - (threat(avg) - cover(avg))) / 15, Scalar(-1), Scalar(1));
        const Scalar p_rat = clamp(Scalar(0.35) * (1 + Scalar(1.5) * tilt * (Scalar(0.5) + clamp(Scalar(dc.play_calling) / 100, Scalar(0), Scalar(1)))),
                                   Scalar(0.1), Scalar(0.9));
        s.cover1 = u01() < p_rat ? Cover1Call::Rat : Cover1Call::Robber;
    }
    // Cover 3's variant and side (docs/defensive-variants.md 4.3, Rob 2026-11-21; T): Buzz 40%, Sky 35%,
    // Cloud 25% of Cover 3 / 3 Match calls, rotated to the strength on 75% of Buzz and Sky calls and away on
    // 25%. Cloud keeps the box safety high (a seven-man box: T, inside runs at its side made 9 yards a
    // carry against Buzz's 4.2), so it's a passing-down call: x0.5 on run downs (1st and 2nd and 10 or
    // less, 3rd and 2 or less). A run threat (run_k above, 0 when it's weak) brings the box safety down
    // to the strength: Sky x(1 + 0.6 k), Cloud x(1 - 0.5 k), weak calls x(1 - 0.5 k). A star outside receiver (4+ better than
    // the other three, as the bracket reads him) draws Cloud to his side - the corner jams him, a safety
    // is over the top - x(1 + 0.5 x (0.5 + play calling / 100)). Strength: the tight end's side; with
    // none, the better pair of receivers (as the play reads it).
    const Scalar pc = Scalar(0.5) + clamp(Scalar(dc.play_calling) / 100, Scalar(0), Scalar(1));
    auto recv_q = [&](int k) {
        const SkillRatings& rr = off.receivers[std::size_t(k)];
        return Scalar(rr.speed + rr.route_running + rr.catching) / 3;
    };
    if (s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match) {
        const Scalar kr = max(run_k, Scalar(0));
        const bool run_down3 = (state_.down <= 2 && dist <= 10) || (state_.down >= 3 && dist <= 2);
        int strong = s.personnel >= 11 ? (s.te_side > 0 ? 1 : -1) : (recv_q(0) + recv_q(1) >= recv_q(2) + recv_q(3) ? 1 : -1);
        int star = 0;
        {
            const Scalar a = recv_q(0), y = recv_q(3);
            const Scalar best = max(a, y);
            Scalar others = 0;
            for (int k = 0; k < 4; ++k) others += recv_q(k);
            others = (others - best) / 3;
            if (best - others >= 4) star = a >= y ? 1 : -1;
        }
        const Scalar w_buzz = Scalar(0.40), w_sky = Scalar(0.35) * (1 + Scalar(0.6) * kr),
                     w_cloud = Scalar(0.25) * max(Scalar(0.1), 1 - Scalar(0.5) * kr) * (star != 0 ? 1 + Scalar(0.5) * pc : Scalar(1)) *
                               (run_down3 ? Scalar(0.5) : Scalar(1));
        const Scalar u = u01() * (w_buzz + w_sky + w_cloud);
        s.cover3 = u < w_buzz ? Cover3Call::Buzz : u < w_buzz + w_sky ? Cover3Call::Sky : Cover3Call::Cloud;
        const Scalar uw = u01();
        if (s.cover3 == Cover3Call::Cloud && star != 0) s.side = star == strong ? CallSide::Strong : CallSide::Weak;
        else s.side = uw < Scalar(0.25) * max(Scalar(0.1), 1 - Scalar(0.5) * kr) ? CallSide::Weak : CallSide::Strong;
    }
    // Cover 6 or 8 (docs/defensive-variants.md 4.6; T): quarters to the strength (Cover 6) on 65%, away
    // (Cover 8) on 35% x(1 - 0.5 k) - a run threat keeps the run-first quarters safety on the tight end's
    // side. A star outside receiver gets the quarters side (the corner and safety both on him) with
    // chance 0.2 + 0.6 x play calling / 100 (0.5 at an average caller).
    if (s.coverage == Coverage::Cover6) {
        const Scalar kr = max(run_k, Scalar(0));
        const int strong = s.personnel >= 11 ? (s.te_side > 0 ? 1 : -1) : (recv_q(0) + recv_q(1) >= recv_q(2) + recv_q(3) ? 1 : -1);
        int star = 0;
        {
            const Scalar a = recv_q(0), y = recv_q(3);
            const Scalar best = max(a, y);
            Scalar others = 0;
            for (int k = 0; k < 4; ++k) others += recv_q(k);
            others = (others - best) / 3;
            if (best - others >= 4) star = a >= y ? 1 : -1;
        }
        const Scalar u = u01();
        if (star != 0 && u01() < clamp(Scalar(0.2) + Scalar(0.6) * clamp(Scalar(dc.play_calling) / 100, Scalar(0), Scalar(1)), Scalar(0.2), Scalar(0.8)))
            s.side = star == strong ? CallSide::Strong : CallSide::Weak;
        else
            s.side = u < Scalar(0.35) * max(Scalar(0.1), 1 - Scalar(0.5) * kr) ? CallSide::Weak : CallSide::Strong;
    }
    // Cover 0's variant (docs/defensive-variants.md 4.1; T): safeties 50%, double A 25%, nickel edge 25%.
    // A weak centre draws the double A: x(1 + tilt x (0.5 + play calling / 100)), tilt = (an
    // average centre - his) / 15, -1..1 (pass blocking: strength, technique, anticipation, footwork). A
    // weak tackle the nickel edge the same way, from his side.
    if (s.coverage == Coverage::Cover0) {
        static const Team avg{};
        auto block_q = [](const LinemanRatings& l) { return Scalar(l.strength + l.technique + l.trigger + l.footwork) / 4; };
        const Scalar tc = clamp((block_q(avg.line[2]) - block_q(off.line[2])) / 15, Scalar(-1), Scalar(1));
        const Scalar ql = block_q(off.line[0]), qr = block_q(off.line[4]);
        const Scalar tt = clamp((block_q(avg.line[0]) - min(ql, qr)) / 15, Scalar(-1), Scalar(1));
        const Scalar w_saf = Scalar(0.50), w_a = Scalar(0.25) * max(Scalar(0.1), 1 + tc * pc), w_edge = Scalar(0.25) * max(Scalar(0.1), 1 + tt * pc);
        const Scalar u = u01() * (w_saf + w_a + w_edge);
        s.cover0 = u < w_saf ? Cover0Call::Safeties : u < w_saf + w_a ? Cover0Call::DoubleA : Cover0Call::NickelEdge;
        if (s.cover0 == Cover0Call::NickelEdge) {
            // At the weaker tackle when there's a gap of 3+; otherwise from the weak side (the nickel's).
            const int strong = s.personnel >= 11 ? (s.te_side > 0 ? 1 : -1) : (recv_q(0) + recv_q(1) >= recv_q(2) + recv_q(3) ? 1 : -1);
            const int at = abs(ql - qr) >= 3 ? (ql < qr ? 1 : -1) : -strong;
            s.side = at == strong ? CallSide::Strong : CallSide::Weak;
        }
    }
    // The run check at the line (Rob 2026-11-18; T): on a called run the QB looks for defenders
    // walked up into the box beyond the Mike (passplay.h LineLook) and sees them with chance 0.5 +
    // 0.45 x decisions (0.84 at 75). Against Cover 0 (nobody deep) he bounces it to the outside zone
    // away from the overload: past the first level there's nobody behind (T: 7.5 a carry, toward the
    // edge blitzer 0.9). Otherwise, if the run goes at the overload, he flips it to the other side
    // (T: robber blitz 1.85 toward him, 2.8 away). Checking to a pass doesn't pay yet: the quick
    // game makes 1-5 yards a pass attempt against these blitzes.
    if (s.run >= 0) {
        const LineLook look = PassPlay(s).line_look();
        // #184 items 53, 54: he sees it 90 / 75 / 55 / 35% (a drawn pass check) or 95 / 85 / 65 / 45% (the run flip).
        const Scalar roll_c = u01();
        if (look.extra > 0 && look.side != 0 && roll_c < rating_curve(s.qb.presnap_r(), Scalar(0.95), Scalar(0.85), Scalar(0.65), Scalar(0.45))) {
            const bool toward = run_book()[std::size_t(s.run)].hole_y * Scalar(look.side) > 0;
            // Check to a pass (Rob 2026-11-19; T): from 3 or more to go, outside the 3, and not
            // when he's protecting a lead in the 4th, he checks to four verticals - the go routes
            // against man with nobody (or one safety) deep. (T, 11 personnel: against Cover 0 four
            // verticals made 6.5 yards a play and slant-flat -0.5 (39% sacks); the robber blitz
            // 6.1 and 4.0; runs into them 2.4-2.6, checked runs 2.7-4.8.)
            // Only against the heavy looks - nobody deep, or two or more extra men walked up; a
            // single robber gets the run flipped (T: checking against every look turned 2.3 runs a
            // team a game into passes - 22.2 carries a game, NFL 25-29).
            // #184 item 53: audibles to drawn checks only - the run book draws no pass checks yet, so none is taken.
            const bool drawn_check = false;
            const bool keep_run = !drawn_check || roll_c >= rating_curve(s.qb.presnap_r(), Scalar(0.90), Scalar(0.75), Scalar(0.55), Scalar(0.35)) ||
                                  dist <= 2 || s.yards_to_goal <= 3 || (state_.quarter == 4 && lead > 0) || !(look.zero || look.extra >= 2);
            if (!keep_run) {
                s.run = -1;
                s.play = 0; // four verticals
                s.motion = false;
                s.run_check = RunCheck::Pass;
            } else if (look.zero) {
                const int b = run_of(RunScheme::OutsideZone, -look.side);
                if (b >= 0 && b != s.run) {
                    s.run = b;
                    s.run_check = RunCheck::Bounce;
                }
            } else if (toward) {
                const int m = mirror_run(s.run); // (#184 item 54: runs with a mirror only)
                if (m >= 0 && m != s.run) {
                    s.run = m;
                    s.run_check = RunCheck::Flip;
                }
            }
        }
    }
    // The QB sneak (Rob 2026-11-19): on a run call at 3rd / 4th and 1, or a yard from the goal line,
    // half the time (NFL: the sneak converts about 80% and is most teams' first answer at a yard).
    if (s.run >= 0 && ((state_.down >= 3 && dist <= 1) || s.yards_to_goal <= 1) && u01() < Scalar(0.5)) {
        for (std::size_t i = 0; i < run_book().size(); ++i)
            if (run_book()[i].scheme == RunScheme::Dive) s.run = static_cast<int>(i);
        s.sneak = true;
        s.run_check = RunCheck::None;
    }
    momentum_update();  // #90: the kicks since the last play
    momentum_timeout(); // ... and a timeout to break it
    prepare_snap(s, o);
    snap_conditions(s, o);
    momentum_snap(s, o); // #90
    (void)r;
    pending_ = s;
    pending_valid_ = true;
    return s;
}

// ---------------------------------------------------------------------------------------------
// The result of a scrimmage play.
void Game::apply(const PassReport& rep)
{
    apply_play(rep);
    momentum_update(); // #90: this play's events (and any kick after it)
    // #93: the injury lines after the play's own.
    for (const std::string& n : injury_notes_) note(n);
    injury_notes_.clear();
}

void Game::apply_play(const PassReport& rep)
{
    if (state_.over || !pending_valid_) return;
    pending_valid_ = false;
    ++play_count_;
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    // Packages and the flexed tight end (section 30), counted at the snap.
    ++stats_[std::size_t(d)].def_packages[std::size_t(rep.package)];
    if (state_.down >= 3 && state_.distance >= 7) ++stats_[std::size_t(d)].def_packages_long[std::size_t(rep.package)];
    if (rep.te_flex) ++stats_[std::size_t(o)].te_flex_snaps;
    {
        // Energy: a hurry-up (the same test as the clock's) gives less back between snaps.
        const int lead0 = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
        const bool late4 = state_.quarter >= 4 && state_.clock < 300 * setup_.rules.time_scale(), late2 = state_.quarter == 2 && state_.clock < 120 * setup_.rules.time_scale();
        // (Otherwise the play-caller's neutral pace, #95.)
        const int pace = late4 || late2 ? 0 : neutral_pace(o);
        const bool hurry = (late4 && lead0 <= 0) || late2 || pace == 1;
        if (hurry) ++stats_[std::size_t(o)].hurry_snaps;
        if ((late4 && lead0 > 0) || pace == -1) ++stats_[std::size_t(o)].burn_snaps;
        count_snaps(rep);
        style_play(rep);
        energy_play(rep, hurry);
        resilience_after(rep);
        injuries_after(rep); // #93
    }
    TeamStats& st = stats_[std::size_t(o)];
    const std::string& name = setup_.teams[std::size_t(o)].name;
    ++st.plays;
    const int start_down = state_.down;
    const int start_dist = state_.distance;
    const Scalar elapsed = max(rep.end_time, Scalar(2));
    // #184 item 94: intentional grounding - loss of down and 10 yd from the previous spot (half the distance near the
    // goal), at the spot if that's further back; from his own end zone, a safety (below, as for a sack there).
    const bool grounded = rep.grounding && rep.outcome == PassOutcome::Incomplete && setup_.rules.penalties; // (no officials: just an incompletion)
    const int g = grounded
                      ? -std::max(half_distance(10, state_.yardline), static_cast<int>(std::ceil(static_cast<double>(rep.grounding_back))))
                      : to_int(rep.yards);
    if (grounded) {
        TeamStats& gst = stats_[std::size_t(o)];
        ++gst.penalties;
        gst.penalty_yards += -g;
        note(name + " FLAG: intentional grounding, loss of down");
    }
    char buf[160];
    // The play record (#14 A1).
    const PlayKind kind = rep.outcome == PassOutcome::Sack ? PlayKind::Sack
                          : rep.outcome == PassOutcome::Run ? (rep.scramble ? PlayKind::Scramble : PlayKind::Run)
                                                            : PlayKind::Pass;
    const std::size_t ri = begin_record(kind);
    record_snap(plays_[ri], rep, pending_, g);
    if (rep.off_foul != Foul::None || rep.def_foul != Foul::None) {
        const bool both = rep.off_foul != Foul::None && rep.def_foul != Foul::None;
        plays_[ri].foul = std::uint8_t(rep.def_foul != Foul::None ? rep.def_foul : rep.off_foul);
        plays_[ri].foul_team = std::int8_t(both ? -1 : (rep.def_foul != Foul::None ? d : o));
        if (!both) { // who (the booth names him)
            if (rep.def_foul != Foul::None && rep.def_foul_by >= 0)
                plays_[ri].foul_by = std::int8_t(rep.def_foul_by < 7 ? def_person(rep, rep.def_foul_by) : def_lineup_.rush[std::size_t(rep.def_foul_by - 7) % 4]);
            else if (rep.off_foul != Foul::None && rep.off_foul_by >= 0)
                plays_[ri].foul_by = std::int8_t(rep.off_foul_by < 5 ? off_lineup_.line[std::size_t(rep.off_foul_by)]
                                                                     : off_lineup_.rec[std::size_t(rep.off_foul_by - 5) % 5]);
        }
        if (live_foul(rep, elapsed)) {
            plays_[ri].foul_accepted = true;
            plays_[ri].counted = false;
            return;
        }
    }
    credit_players(rep, g);

    // Turnovers first.
    if (rep.outcome == PassOutcome::Interception) {
        ++st.pass_att;
        ++st.interceptions;
        if (rep.intercepted_by >= 0) {
            auto& def = style_[std::size_t(d)];
            ++def[std::size_t(rep.intercepted_by < 7 ? def_person(rep, rep.intercepted_by) : def_lineup_.rush[std::size_t(rep.intercepted_by - 7)])].interceptions;
        }
        const int at = state_.yardline + to_int(rep.air_yards);
        const int spot = at >= 100 ? 20 : 100 - at;
        std::snprintf(buf, sizeof buf, "%s pass to %s INTERCEPTED", name.c_str(), kRouteName[std::max(0, rep.target)]);
        note(buf);
        end_play(elapsed, true);
        if (!state_.over) turnover(d, spot);
        return;
    }
    const bool lost_fumble = rep.fumbled && rep.defense_recovered;
    if (rep.pumped) { // #98
        ++st.pumps;
        st.pump_bites += rep.pump_bit;
        st.pump_fooled += rep.pump_fooled;
    }

    bool stop = false;
    switch (rep.outcome) {
    case PassOutcome::Sack:
        ++st.sacks;
        st.sack_yards += -g;
        std::snprintf(buf, sizeof buf, "%s sacked for %d", name.c_str(), g);
        break;
    case PassOutcome::Run:
        ++st.rush_att;
        st.rush_yards += g;
        std::snprintf(buf, sizeof buf, "%s %s for %d", name.c_str(),
                      rep.scramble ? "QB scramble" : run_book()[std::size_t(pending_.run) % run_book().size()].name, g);
        break;
    case PassOutcome::Complete:
        ++st.pass_att;
        ++st.completions;
        st.pass_yards += g;
        std::snprintf(buf, sizeof buf, "%s %s complete to %s for %d", name.c_str(), playbook()[std::size_t(pending_.play) % playbook().size()].name,
                      kRouteName[std::max(0, rep.target)], g);
        break;
    default: // incomplete
        ++st.pass_att;
        stop = true;
        std::snprintf(buf, sizeof buf, "%s %s incomplete%s", name.c_str(), playbook()[std::size_t(pending_.play) % playbook().size()].name,
                      rep.dropped ? " (dropped)" : (rep.broken_up ? " (broken up)" : ""));
        break;
    }
    // The defense's call, as the broadcast would show it.
    std::string call = std::string(buf) + " [" +
                       (pending_.coverage == Coverage::Cover6 ? (pending_.side == CallSide::Weak ? "cover 8 (half-quarter-quarter)" : "cover 6 (quarter-quarter-half)")
                                                              : to_string(pending_.coverage));
    if (pending_.blitz) call += ", robber blitz";
    else if (pending_.coverage == Coverage::Cover1) call += std::string(", ") + to_string(pending_.cover1);
    else if (pending_.coverage == Coverage::Cover3 || pending_.coverage == Coverage::Cover3Match)
        call += std::string(", ") + to_string(pending_.cover3) + ", " + to_string(pending_.side);
    else if (pending_.coverage == Coverage::Cover0) {
        call += std::string(", ") + to_string(pending_.cover0);
        if (pending_.cover0 == Cover0Call::NickelEdge) call += std::string(", ") + to_string(pending_.side);
    }
    if (pending_.bracket >= 0) call += std::string(", bracket ") + kRouteName[pending_.bracket];
    note(call + "]");

    // Out of bounds stops the clock only late in a half; otherwise it restarts on the spot.
    if (rep.out_of_bounds) {
        if ((state_.quarter == 2 && state_.clock - elapsed < r.oob_stops_clock_q2 * r.time_scale()) ||
            (state_.quarter >= 4 && state_.clock - elapsed < r.oob_stops_clock_q4 * r.time_scale()))
            stop = true;
    }

    if (lost_fumble) {
        ++st.fumbles_lost;
        note(name + " FUMBLE, lost");
        const int spot = 100 - std::clamp(state_.yardline + g, 1, 99);
        end_play(elapsed, true);
        if (!state_.over) turnover(d, spot);
        return;
    }
    if (rep.touchdown) {
        // A touchdown converts the down too.
        if (start_down == 3) ++st.third_att, ++st.third_conv;
        if (start_down == 4) ++st.fourth_att, ++st.fourth_conv;
        if (start_down == 3) {
            const int b = start_dist <= 2 ? 0 : start_dist <= 6 ? 1 : start_dist <= 10 ? 2 : 3;
            ++st.third_by_dist_att[std::size_t(b)];
            ++st.third_by_dist_conv[std::size_t(b)];
        }
        score_touchdown();
        end_play(elapsed, true);
        if (!state_.over) kickoff(d);
        return;
    }
    const int new_yl = state_.yardline + g;
    if (new_yl <= 0) {
        plays_[ri].safety = true;
        state_.score[std::size_t(d)] += r.safety_points;
        note("SAFETY");
        end_play(elapsed, true);
        if (!state_.over) {
            // Free kick: the team that gave up the safety kicks.
            turnover(d, r.safety_free_kick_start);
        }
        return;
    }
    // A carry that reached the goal line without a touchdown is spotted at the 1, and the yards that count for the
    // down stop there too: in goal to go only a touchdown makes the line to gain (week 10 review, 2026-12-12: a 6-yard
    // run on second and goal at the 6 was given a first down at the 1).
    const int moved = std::min(new_yl, 99) - state_.yardline;
    state_.yardline = std::min(new_yl, 99);

    // Downs.
    if (moved >= state_.distance) {
        plays_[ri].first_down = true;
        ++st.first_downs;
        if (start_down == 3) ++st.third_conv;
        if (start_down == 4) ++st.fourth_conv;
        state_.down = 1;
        state_.distance = std::min(r.first_down_yards, 100 - state_.yardline);
    } else {
        state_.down++;
        state_.distance -= moved;
    }
    if (start_down == 3) ++st.third_att;
    if (start_down == 4) ++st.fourth_att;
    if (start_down == 3) {
        const int b = start_dist <= 2 ? 0 : start_dist <= 6 ? 1 : start_dist <= 10 ? 2 : 3;
        ++st.third_by_dist_att[std::size_t(b)];
        if (g >= start_dist) ++st.third_by_dist_conv[std::size_t(b)];
    }

    end_play(elapsed, stop);
    if (state_.over) return;
    if (state_.down > 4) {
        state_.down = 4;
        note(name + " turnover on downs");
        turnover(d, 100 - state_.yardline);
    }
}

// ---------------------------------------------------------------------------------------------
// Penalties (rulebook 21).

namespace {
// How good a down-and-distance is for the offense, for accepting or declining a flag: a yard of
// field position is a point, each down used costs 3, each yard to go 0.8, 4th down 20 more (a
// punt is coming), a turnover on downs 80. Scores and turnovers are +-1000.
Scalar situation_value(int down, int dist, int yardline)
{
    if (down > 4) return Scalar(yardline - 80);
    return Scalar(yardline) - Scalar(3 * (down - 1)) - Scalar(0.8) * Scalar(dist) - (down == 4 ? Scalar(20) : Scalar(0));
}

// Half the distance to the goal: a penalty never takes more than half the way there.
int half_distance(int yards, int to_goal) { return yards * 2 > to_goal ? to_goal / 2 : yards; }
} // namespace

void Game::enforce_offense(int team, Foul f, int yards)
{
    const int lost = half_distance(yards, state_.yardline);
    state_.yardline -= lost;
    state_.distance += lost;
    TeamStats& st = stats_[std::size_t(team)];
    ++st.penalties;
    st.penalty_yards += lost;
    ++st.fouls[static_cast<std::size_t>(f)];
}

void Game::enforce_defense(int team, Foul f, int to_yardline, bool first_down)
{
    const int gained = std::min(to_yardline, 99) - state_.yardline;
    state_.yardline += gained;
    TeamStats& st = stats_[std::size_t(team)];
    ++st.penalties;
    st.penalty_yards += gained;
    ++st.fouls[static_cast<std::size_t>(f)];
    if (first_down || gained >= state_.distance) {
        TeamStats& off = stats_[std::size_t(1 - team)];
        ++off.first_downs;
        ++off.penalty_first_downs;
        state_.down = 1;
        state_.distance = std::min(setup_.rules.first_down_yards, 100 - state_.yardline);
    } else {
        state_.distance -= gained;
    }
}

// Before the snap: a false start by the offense (the line's average proneness, worse on the road)
// or the defence offside (its line's average proneness, worse against a hard count on 3rd or 4th
// and 1-2). Dead ball: the down is replayed, nothing comes off the clock.
bool Game::presnap_foul()
{
    const Rules& r = setup_.rules;
    if (!r.penalties) return false;
    const int o = state_.offense, d = 1 - o;
    Scalar ol = 0, dl = 0;
    for (const LinemanRatings& l : setup_.teams[std::size_t(o)].line) ol += foul_proneness(l.penalties) / 5;
    for (const LinemanRatings& l : setup_.teams[std::size_t(d)].rush) dl += foul_proneness(l.penalties) / 4;
    // Influence (section 28): x (1 - influence_fouls x edge) for each side.
    auto inf_k = [&](int t, bool off_side) {
        const CoachingContext& c = setup_.teams[std::size_t(t)].coaching;
        const Scalar v = Scalar(0.6) * Scalar(c.influence_hc) + Scalar(0.4) * Scalar(off_side ? c.influence_off : c.influence_def);
        return 1 - r.influence_fouls * clamp((v - 50) / 50, -1, 1);
    };
    ol *= inf_k(o, true);
    dl *= inf_k(d, false);
    const Scalar p_fs = r.false_start_rate * ol * (o == 1 ? r.false_start_away : 2 - r.false_start_away);
    const Scalar p_off = r.offside_rate * dl * (state_.down >= 3 && state_.distance <= 2 ? r.hard_count : Scalar(1));
    const Scalar roll = u01();
    if (roll < p_fs + p_off) { // (#14 A1) a record for the flag
        const std::size_t ni = begin_record(PlayKind::NoPlay);
        plays_[ni].foul = std::uint8_t(roll < p_fs ? Foul::FalseStart : Foul::Offside);
        plays_[ni].foul_team = std::int8_t(roll < p_fs ? o : d);
        plays_[ni].foul_accepted = true;
        // Who jumped (the booth names him): a lineman, weighted by his proneness, picked from a hash of the snap (no
        // draw from the game's dice, so the game plays the same).
        {
            const bool fs = roll < p_fs;
            const int t = fs ? o : d, n = fs ? 5 : 4;
            std::array<Scalar, 5> w{};
            Scalar total = 0;
            for (int i = 0; i < n; ++i) {
                const int person = (fs ? kPersonLine : kPersonRush) + i;
                const LinemanRatings& l = fs ? setup_.teams[std::size_t(t)].line[std::size_t(i)] : setup_.teams[std::size_t(t)].rush[std::size_t(i)];
                w[std::size_t(i)] = unavailable(t, person) ? Scalar(0) : foul_proneness(l.penalties);
                total += w[std::size_t(i)];
            }
            std::uint64_t h = setup_.seed * 0x9E3779B97F4A7C15ULL + std::uint64_t(plays_.size()) * 0xBF58476D1CE4E5B9ULL + 0xF0u;
            h = (h ^ (h >> 31)) * 0x94D049BB133111EBULL;
            h ^= h >> 29;
            Scalar x = total * Scalar(static_cast<int>(h % 10000)) / Scalar(10000);
            for (int i = 0; i < n && total > 0; ++i) {
                if (x < w[std::size_t(i)]) {
                    plays_[ni].foul_by = std::int8_t((fs ? kPersonLine : kPersonRush) + i);
                    break;
                }
                x -= w[std::size_t(i)];
            }
        }
        plays_[ni].counted = false;
    }
    if (roll < p_fs) {
        note(setup_.teams[std::size_t(o)].name + " FLAG: false start, " + std::to_string(half_distance(r.false_start_yards, state_.yardline)) + " yards");
        enforce_offense(o, Foul::FalseStart, r.false_start_yards);
        return true;
    }
    if (roll < p_fs + p_off) {
        const int gain = half_distance(r.offside_yards, 100 - state_.yardline);
        note(setup_.teams[std::size_t(d)].name + " FLAG: offside, " + std::to_string(gain) + " yards");
        enforce_defense(d, Foul::Offside, state_.yardline + gain, false);
        return true;
    }
    return false;
}

// A flag on the play. Both sides fouled: offsetting, the down is replayed. Otherwise the offended
// team takes the better of the play and the penalty (situation_value; the defence the worse for
// the offense). Accepted: the play doesn't count (no stats, no down), the penalty is enforced.
bool Game::live_foul(const PassReport& rep, Scalar elapsed)
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const std::string oname = setup_.teams[std::size_t(o)].name;
    const std::string dname = setup_.teams[std::size_t(d)].name;
    const bool stop = rep.outcome == PassOutcome::Incomplete;
    if (rep.off_foul != Foul::None && rep.def_foul != Foul::None) {
        note(oname + " play wiped out: offsetting fouls (" + to_string(rep.off_foul) + ", " + to_string(rep.def_foul) + "), replay the down");
        end_play(elapsed, true);
        return true;
    }
    // The play as it stands, for the offense.
    const int g = to_int(rep.yards);
    Scalar play_v;
    if (rep.touchdown) play_v = 1000;
    else if (rep.outcome == PassOutcome::Interception || (rep.fumbled && rep.defense_recovered) || state_.yardline + g <= 0) play_v = -1000;
    else if (g >= state_.distance) play_v = situation_value(1, std::min(r.first_down_yards, 100 - state_.yardline - g), state_.yardline + g);
    else play_v = situation_value(state_.down + 1, state_.distance - g, state_.yardline + g);

    if (rep.def_foul != Foul::None) {
        const Foul f = rep.def_foul;
        int to = 0;
        if (f == Foul::DefensivePI) to = std::min(99, state_.yardline + std::max(1, to_int(rep.def_foul_x)));
        else to = state_.yardline + half_distance(r.defensive_holding_yards, 100 - state_.yardline);
        const Scalar pen_v = situation_value(1, std::min(r.first_down_yards, 100 - to), to);
        if (pen_v <= play_v) {
            ++stats_[std::size_t(d)].declined;
            note(dname + " flag (" + to_string(f) + ") declined");
            return false;
        }
        char buf[160];
        std::snprintf(buf, sizeof buf, "%s FLAG: %s, %d yards, automatic first down (play nullified)", dname.c_str(), to_string(f), std::min(to, 99) - state_.yardline);
        note(buf);
        enforce_defense(d, f, to, true);
        end_play(elapsed, stop);
        return true;
    }
    const Foul f = rep.off_foul;
    const int yards = f == Foul::OffensivePI ? r.opi_yards : r.holding_yards;
    const int lost = half_distance(yards, state_.yardline);
    const Scalar pen_v = situation_value(state_.down, state_.distance + lost, state_.yardline - lost);
    if (pen_v >= play_v) {
        ++stats_[std::size_t(o)].declined;
        note(oname + " flag (" + to_string(f) + ") declined");
        return false;
    }
    char buf[160];
    std::snprintf(buf, sizeof buf, "%s FLAG: %s, %d yards, replay the down (play nullified)", oname.c_str(), to_string(f), lost);
    note(buf);
    enforce_offense(o, f, yards);
    end_play(elapsed, stop);
    return true;
}

// The clock after a play: the play's own time comes off; if the clock keeps running, so does the
// time to the next snap (paced by the score), unless the defence calls a timeout or the
// two-minute warning stops it.
void Game::end_play(Scalar elapsed, bool stop_clock)
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const Scalar warning = r.two_minute_warning * r.time_scale(); // (rulebook 45: scaled with the quarter)
    last_runoff_ = 0;
    const Scalar before = state_.clock;
    state_.clock -= elapsed;
    stats_[std::size_t(o)].possession_time += min(elapsed, before);
    const bool warning_quarter = (state_.quarter == 2 || state_.quarter == 4 || (setup_.playoff && state_.quarter >= 6 && state_.quarter % 2 == 0)) &&
                                 r.two_minute_warning > 0; // (a playoff overtime: the second period of each pair)
    if (state_.clock <= 0) {
        advance_quarter();
        return;
    }
    if (warning_quarter && !state_.warned && state_.clock <= warning) {
        state_.warned = true;
        state_.clock_running = false;
        energy_rest(r.energy.timeout_recovery);
        note("Two-minute warning");
        return;
    }
    state_.clock_running = !stop_clock;
    if (stop_clock) return;

    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const bool late4 = state_.quarter >= 4 && state_.clock < 300 * setup_.rules.time_scale();
    const bool late2 = state_.quarter == 2 && state_.clock < 120 * setup_.rules.time_scale();
    // The defence stops the clock when it's behind (or tied) late in the game.
    if (state_.quarter >= 4 && state_.clock < 180 * setup_.rules.time_scale() && lead > 0 && lead <= 16 && state_.timeouts[std::size_t(d)] > 0) {
        --state_.timeouts[std::size_t(d)];
        state_.clock_running = false;
        energy_rest(r.energy.timeout_recovery);
        note(setup_.teams[std::size_t(d)].name + " timeout");
        return;
    }
    Scalar runoff = r.huddle_runoff;
    if ((late4 && lead <= 0) || late2) runoff = r.hurry_runoff;
    else if (!late4) {
        // The play-caller's neutral pace (#95, rulebook 28): the same roll as the energy's.
        const int pace = neutral_pace(o);
        if (pace == 1) runoff = r.hurry_runoff;
        else if (pace == -1) runoff = r.milk_runoff;
    }
    // A blunder (section 26): behind late and slow to the line - the clock runs as in a huddle.
    if (runoff == r.hurry_runoff && blunder(o, "slow to the line (a clock blunder)")) runoff = r.huddle_runoff;
    if (late4 && lead > 0) runoff = r.milk_runoff;
    // The clock can't run through the two-minute warning.
    if (warning_quarter && !state_.warned && state_.clock - runoff < warning) {
        stats_[std::size_t(o)].possession_time += state_.clock - warning;
        state_.clock = warning;
        state_.warned = true;
        state_.clock_running = false;
        energy_rest(r.energy.timeout_recovery);
        note("Two-minute warning");
        return;
    }
    stats_[std::size_t(o)].possession_time += min(runoff, state_.clock);
    state_.clock -= runoff;
    if (state_.clock <= 0) advance_quarter();
    else last_runoff_ = runoff;
}

bool Game::call_timeout(int team)
{
    if (state_.over || team < 0 || team > 1 || state_.timeouts[std::size_t(team)] <= 0) return false;
    --state_.timeouts[std::size_t(team)];
    if (state_.clock_running && last_runoff_ > 0) {
        state_.clock += last_runoff_;
        Scalar& top = stats_[std::size_t(state_.offense)].possession_time;
        top = max(Scalar(0), top - last_runoff_);
    }
    last_runoff_ = 0;
    state_.clock_running = false;
    energy_rest(setup_.rules.energy.timeout_recovery);
    note(setup_.teams[std::size_t(team)].name + " timeout");
    return true;
}

void Game::advance_quarter()
{
    const Rules& r = setup_.rules;
    state_.clock_running = false;
    const int ended = state_.quarter;
    if (ended >= 5) {
        // A playoff game goes on (Rules::playoff_overtime_seconds) until someone wins; otherwise a tie.
        if (setup_.playoff && state_.score[0] == state_.score[1]) {
            state_.quarter = ended + 1;
            state_.clock = r.playoff_overtime_seconds;
            state_.warned = false;
            if (ended % 2 == 0) { // the end of a pair (OT2, OT4, ...): timeouts back, a coin toss and a kickoff
                state_.timeouts = {3, 3};
                energy_rest(r.energy.quarter_recovery);
                note("End of overtime period " + std::to_string(ended - 4) + ", still tied");
                kickoff(static_cast<int>(rng_.next_below(2)));
            } else {
                energy_rest(r.energy.quarter_recovery);
                note("End of overtime period " + std::to_string(ended - 4) + ", still tied");
            }
            return;
        }
        state_.clock = 0;
        state_.over = true;
        note("End of overtime");
        return;
    }
    if (ended == r.quarters) {
        if (state_.score[0] != state_.score[1]) {
            state_.clock = 0;
            state_.over = true;
            note("Final");
            return;
        }
        // Overtime: one period, coin toss, both teams get the ball.
        state_.quarter = 5;
        state_.clock = setup_.playoff ? r.playoff_overtime_seconds : r.overtime_seconds;
        state_.timeouts = setup_.playoff ? std::array<int, 2>{3, 3} : std::array<int, 2>{2, 2};
        state_.warned = false;
        ot_possessed_ = {false, false};
        energy_rest(r.energy.quarter_recovery);
        note("Overtime");
        kickoff(static_cast<int>(rng_.next_below(2)));
        return;
    }
    state_.quarter = ended + 1;
    state_.clock = r.quarter_seconds;
    if (state_.quarter == 3) {
        state_.timeouts = {r.timeouts_per_half, r.timeouts_per_half};
        state_.warned = false;
        energy_halftime();
        note("Halftime");
        kickoff(1 - first_half_receiver_);
    } else {
        energy_rest(r.energy.quarter_recovery);
        note("End of quarter " + std::to_string(ended));
    }
}

PassSetup Game::call_offense(int play, int run, EyesStart eyes)
{
    if (!pending_valid_) return pending_;
    pending_.run = run;
    if (run < 0) pending_.play = play;
    pending_.eyes = eyes;
    return pending_;
}

PassSetup Game::call_defense(Coverage coverage, bool blitz)
{
    if (!pending_valid_) return pending_;
    pending_.coverage = coverage;
    pending_.blitz = blitz && coverage == Coverage::Cover1;
    return pending_;
}

void Game::play_next()
{
    if (state_.over) return;
    const PassSetup s = setup_for_next();
    if (state_.over || !pending_valid_) return;
    apply(PassPlay(s).run());
}

void Game::play_all()
{
    for (int guard = 0; guard < 400 && !state_.over; ++guard) play_next();
}

std::uint64_t Game::hash() const
{
    Hasher h;
    h.add_u32(static_cast<std::uint32_t>(state_.quarter));
    h.add(state_.clock);
    h.add_u32(static_cast<std::uint32_t>(state_.offense));
    h.add_u32(static_cast<std::uint32_t>(state_.down));
    h.add_u32(static_cast<std::uint32_t>(state_.distance));
    h.add_u32(static_cast<std::uint32_t>(state_.yardline));
    h.add_u32(static_cast<std::uint32_t>(state_.score[0]));
    h.add_u32(static_cast<std::uint32_t>(state_.score[1]));
    h.add_u32(static_cast<std::uint32_t>(play_count_));
    for (const TeamStats& t : stats_) {
        h.add_u32(static_cast<std::uint32_t>(t.plays));
        h.add_u32(static_cast<std::uint32_t>(t.pass_yards + 10000));
        h.add_u32(static_cast<std::uint32_t>(t.rush_yards + 10000));
        h.add(t.possession_time);
    }
    h.add_u32(static_cast<std::uint32_t>(log_.size()));
    h.add_u32(static_cast<std::uint32_t>(injuries_.size()));
    for (const auto& team : load_)
        for (const PlayerLoad& pl : team) {
            h.add(pl.energy);
            h.add_u32(static_cast<std::uint32_t>(pl.snaps));
            h.add_u32(static_cast<std::uint32_t>(pl.hurt));
        }
    return h.value();
}

} // namespace fsim
