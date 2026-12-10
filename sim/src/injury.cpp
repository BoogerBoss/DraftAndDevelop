// #93 in-game injuries (docs/design/proposals/93-in-game-injuries.md; rulebook section 42): the moment on a play, the
// medical tent, going back in hurt and aggravating it. Management rolls what it was and how long he's out from the body
// area and the class the sim hands it (GameInjury); the sim decides only what happens in this game.
#include <algorithm>
#include <cmath>
#include <string>

#include "footballsim/game.h"

namespace fsim {

const char* to_string(BodyArea a)
{
    switch (a) {
    case BodyArea::Head: return "head";
    case BodyArea::Neck: return "neck";
    case BodyArea::Shoulder: return "shoulder";
    case BodyArea::Arm: return "arm";
    case BodyArea::Hand: return "hand";
    case BodyArea::Torso: return "torso";
    case BodyArea::Back: return "back";
    case BodyArea::Hip: return "hip";
    case BodyArea::Thigh: return "thigh";
    case BodyArea::Knee: return "knee";
    case BodyArea::LowerLeg: return "lower leg";
    case BodyArea::Ankle: return "ankle";
    case BodyArea::Foot: return "foot";
    case BodyArea::Bruise: return "any";
    }
    return "any";
}

const char* to_string(InjuryClass c)
{
    switch (c) {
    case InjuryClass::Minor: return "minor";
    case InjuryClass::Moderate: return "moderate";
    case InjuryClass::Serious: return "serious";
    case InjuryClass::Concussion: return "concussion";
    }
    return "minor";
}

namespace {

// What the injury touches when he plays hurt: 0 a leg, 1 the upper body, 2 the trunk (half of both).
int area_group(BodyArea a)
{
    switch (a) {
    case BodyArea::Thigh:
    case BodyArea::Knee:
    case BodyArea::LowerLeg:
    case BodyArea::Ankle:
    case BodyArea::Foot: return 0;
    case BodyArea::Shoulder:
    case BodyArea::Arm:
    case BodyArea::Hand: return 1;
    default: return 2;
    }
}

int drop(int v, int d) { return std::clamp(v - d, 1, 99); }

void dip_legs(SkillRatings& r, int d)
{
    for (int* v : {&r.speed, &r.route_running, &r.elusiveness, &r.pursuit, &r.man_coverage, &r.break_tackle}) *v = drop(*v, d);
    r.each_movement([&](int& v) { v = drop(v, d); });
    // The splits that stand in for those, when supplied (supplied at their old values, the same play hurt or not).
    for (int* v : {&r.short_routes, &r.medium_routes, &r.deep_routes, &r.coverage_footwork, &r.flip_hips, &r.spin, &r.dead_leg, &r.jump_cut,
                   &r.hurdle, &r.stop_go})
        if (*v >= 0) *v = drop(*v, d);
    card_dip_legs(r.card, d); // (the card)
}
void dip_upper(SkillRatings& r, int d)
{
    for (int* v : {&r.catching, &r.tackling, &r.block_shedding, &r.hit_power, &r.press, &r.release, &r.blocking, &r.ball_security}) *v = drop(*v, d);
    r.each_physical_split([&](int& v) { v = drop(v, d); });
    r.leg_drive = drop(r.leg_drive, d); // (#184 item 129: leg drive, once a split of trucking)
    if (r.returns >= 0) r.returns = drop(r.returns, d); // (hands' split)
    card_dip_upper(r.card, d); // (the card)
}
void dip_legs(LinemanRatings& r, int d)
{
    for (int* v : {&r.footwork, &r.speed, &r.pursuit}) *v = drop(*v, d);
    if (r.run_footwork >= 0) r.run_footwork = drop(r.run_footwork, d);
    card_dip_legs(r.card, d); // (the card)
}
void dip_upper(LinemanRatings& r, int d)
{
    for (int* v : {&r.strength, &r.technique, &r.power_moves, &r.finesse_moves, &r.anchor}) *v = drop(*v, d);
    if (r.run_technique >= 0) r.run_technique = drop(r.run_technique, d);
    if (r.run_power >= 0) r.run_power = drop(r.run_power, d);
    if (r.tackling >= 0) r.tackling = drop(r.tackling, d);             // (#92)
    if (r.block_shedding >= 0) r.block_shedding = drop(r.block_shedding, d);
    card_dip_upper(r.card, d); // (the card)
}
void dip_legs(QbRatings& r, int d)
{
    r.pocket = drop(r.pocket, d);
    if (r.under_pressure >= 0) r.under_pressure = drop(r.under_pressure, d); // (pocket's split)
    r.each_movement([&](int& v) { v = drop(v, d); });
    if (r.on_run >= 0) r.on_run = drop(r.on_run, d);
    card_dip_legs(r.card, d); // (the card)
}
void dip_upper(QbRatings& r, int d)
{
    r.arm = drop(r.arm, d);
    r.each_accuracy([&](int& v) { v = drop(v, d); });
    card_dip_upper(r.card, d); // (the card)
}

} // namespace

bool Game::unavailable(int team, int person) const
{
    if (person < 0 || person >= kPeople) return false;
    const int h = load_[std::size_t(team)][std::size_t(person)].hurt;
    return h == 1 || h == 2;
}

template <class R> void Game::hurt_dip(int team, int person, R& r) const
{
    if (person < 0 || person >= kPeople) return;
    const PlayerLoad& pl = load_[std::size_t(team)][std::size_t(person)];
    if (pl.hurt != 3 || pl.injury < 0) return;
    const GameInjury& gi = injuries_[std::size_t(pl.injury)];
    const InjuryRules& ir = setup_.rules.injuries;
    const int c = gi.severity == InjuryClass::Moderate ? 1 : 0;
    const Scalar tough = clamp(Scalar(r.toughness), Scalar(0), Scalar(99)) / 99;
    const int d = static_cast<int>(std::lround(Scalar(ir.dip[std::size_t(c)]) * (Scalar(1.25) - Scalar(0.75) * tough)));
    if (d <= 0) return;
    switch (area_group(gi.area)) {
    case 0: dip_legs(r, d); break;
    case 1: dip_upper(r, d); break;
    default:
        dip_legs(r, (d + 1) / 2);
        dip_upper(r, (d + 1) / 2);
        break;
    }
}
template void Game::hurt_dip<SkillRatings>(int, int, SkillRatings&) const;
template void Game::hurt_dip<LinemanRatings>(int, int, LinemanRatings&) const;
template void Game::hurt_dip<QbRatings>(int, int, QbRatings&) const;

// Before a snap: the tent's call on every man whose time is up (proposal point 4). A Minor is probable (back if the head
// coach sends him); a Moderate gets the doctor's read - cleared, then the head coach's call; not cleared, out.
void Game::tent_check()
{
    const InjuryRules& ir = setup_.rules.injuries;
    for (int t = 0; t < 2; ++t)
        for (int p = 0; p < kPeople; ++p) {
            PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
            if (pl.hurt != 1 || play_count_ < pl.hurt_until || pl.injury < 0) continue;
            GameInjury& gi = injuries_[std::size_t(pl.injury)];
            const std::string who = setup_.teams[std::size_t(t)].name + " " + person_name(p);
            const Scalar aggr = ir.return_aggr * (Scalar(setup_.teams[std::size_t(t)].hc.aggression) - 50) / 50;
            bool back = false;
            if (gi.severity == InjuryClass::Minor) back = injury_rng_.next_unit() < clamp(ir.return_minor + aggr, Scalar(0), Scalar(1));
            else if (injury_rng_.next_unit() < ir.moderate_cleared) back = injury_rng_.next_unit() < clamp(ir.return_moderate + aggr, Scalar(0), Scalar(1));
            if (back) {
                pl.hurt = 3;
                gi.returned = true;
                ++stats_[std::size_t(t)].injury_returns;
                injury_notes_.push_back(who + " is back in, playing hurt (" + to_string(gi.area) + ")");
            } else {
                pl.hurt = 2;
                injury_notes_.push_back(who + " won't return (" + to_string(gi.area) + ")");
            }
        }
}

// After a scrimmage play: each man on the field - a new injury from what he did on it, or, playing hurt, the aggravation
// roll. Nobody on the field is in the tent (the lineup took them out).
void Game::injuries_after(const PassReport& rep)
{
    const InjuryRules& ir = setup_.rules.injuries;
    if (!ir.on) return;
    const int o = lineup_offense_, d = 1 - o;
    auto pick = [&](const std::array<Scalar, kBodyAreaCount>& w, bool head) {
        Scalar total = 0;
        for (int a = 0; a < kBodyAreaCount; ++a) total += (a == 0 && !head) ? Scalar(0) : w[std::size_t(a)];
        Scalar x = injury_rng_.next_unit() * total;
        for (int a = 0; a < kBodyAreaCount; ++a) {
            const Scalar wa = (a == 0 && !head) ? Scalar(0) : w[std::size_t(a)];
            if (x < wa) return static_cast<BodyArea>(a);
            x -= wa;
        }
        return BodyArea::Bruise;
    };
    auto roll = [&](int t, int p, const BodyEffort& e, int toughness, Scalar risk) {
        if (p < 0 || p >= kPeople) return;
        PlayerLoad& pl = load_[std::size_t(t)][std::size_t(p)];
        const std::string who = setup_.teams[std::size_t(t)].name + " " + person_name(p);
        if (pl.hurt == 3 && pl.injury >= 0) {
            // Playing hurt (point 5b): his risk is the aggravation, #33's chance a game spread over its snaps.
            GameInjury& gi = injuries_[std::size_t(pl.injury)];
            ++gi.hurt_snaps;
            const int c = gi.severity == InjuryClass::Moderate ? 1 : 0;
            if (injury_rng_.next_unit() < ir.aggravate[std::size_t(c)] / ir.snaps_per_game) {
                gi.aggravated = true;
                pl.hurt = 2;
                ++stats_[std::size_t(t)].aggravated;
                injury_notes_.push_back("Aggravated: " + who + " (" + to_string(gi.area) + ") is out for the game");
            }
            return;
        }
        if (pl.hurt != 0) return;
        // #184 item 30: injury proneness (risk) owns the chance; toughness no longer moves it. The base re-tune (about
        // 2.6 a team-game) is a calibration at the final tuning.
        (void)toughness;
        const Scalar tough = 1;
        const Scalar lc = ir.contact * (e.impact + ir.fall * Scalar(e.falls) + ir.engage * Scalar(e.engagements));
        const Scalar ls = ir.sprint * e.fast_metres / 100;
        // #32: a tired man is hurt more - x(1 + (80 - energy) / 40) below 80 (energy on).
        const Scalar tired = setup_.rules.energy.on && pl.energy < 80 ? 1 + (80 - pl.energy) / 40 : Scalar(1);
        const Scalar lam = max(Scalar(0), risk) * tough * tired * (lc + ls);
        if (lam <= 0 || injury_rng_.next_unit() >= 1 - std::exp(-lam)) return;
        GameInjury gi;
        gi.team = t;
        gi.person = p;
        gi.play = play_count_;
        gi.quarter = state_.quarter;
        gi.clock = state_.clock;
        gi.contact = injury_rng_.next_unit() * (lc + ls) < lc;
        gi.force = gi.contact ? e.jolt : Scalar(0);
        gi.area = gi.contact ? pick(ir.contact_area, e.jolt > ir.concussion_jolt) : pick(ir.sprint_area, false);
        if (gi.area == BodyArea::Head) gi.severity = InjuryClass::Concussion;
        else {
            const auto& cs = ir.class_share[std::size_t(gi.area)];
            const Scalar x = injury_rng_.next_unit();
            gi.severity = x < cs[0] ? InjuryClass::Minor : x < cs[0] + cs[1] ? InjuryClass::Moderate : InjuryClass::Serious;
        }
        pl.injury = static_cast<int>(injuries_.size());
        if (gi.severity == InjuryClass::Minor || gi.severity == InjuryClass::Moderate) {
            const auto& rg = gi.severity == InjuryClass::Minor ? ir.minor_out : ir.moderate_read;
            pl.hurt = 1;
            pl.hurt_until = play_count_ + rg[0] + static_cast<int>(injury_rng_.next_unit() * Scalar(rg[1] - rg[0] + 1));
        } else pl.hurt = 2;
        ++stats_[std::size_t(t)].injuries;
        injuries_.push_back(gi);
        const char* tent = gi.severity == InjuryClass::Minor ? "probable to return"
                           : gi.severity == InjuryClass::Moderate ? "questionable to return"
                           : gi.severity == InjuryClass::Concussion ? "concussion protocol, out for the game"
                                                                    : "out for the game";
        injury_notes_.push_back("Injured on the play: " + who + " (" + to_string(gi.area) + "), " + tent);
    };
    const Team& OT = day_[std::size_t(o)];
    const Team& DT = day_[std::size_t(d)];
    {
        const QbRatings& q = off_lineup_.qb == kPersonQB2 ? OT.backup_qb : OT.qb;
        roll(o, off_lineup_.qb, rep.effort[0], q.toughness, q.injury_risk);
    }
    for (int i = 0; i < 5; ++i) {
        const int p = off_lineup_.rec[std::size_t(i)];
        const SkillRatings r = person_skill(o, p);
        roll(o, p, rep.effort[std::size_t(1 + i)], r.toughness, r.injury_risk);
    }
    for (int i = 0; i < 5; ++i) {
        const int p = off_lineup_.line[std::size_t(i)];
        const LinemanRatings& r = p == kPersonBenchOL ? OT.bench.ol : OT.line[std::size_t(i)];
        roll(o, p, rep.effort[std::size_t(6 + i)], r.toughness, r.injury_risk);
    }
    for (int k = 0; k < 4; ++k) {
        const int p = def_lineup_.rush[std::size_t(k)];
        const LinemanRatings& r = p == kPersonBenchEdge ? DT.bench.edge : p == kPersonBenchDT ? DT.bench.tackle : DT.rush[std::size_t(k)];
        roll(d, p, rep.effort[std::size_t(11 + k)], r.toughness, r.injury_risk);
    }
    for (int k = 0; k < 7; ++k) {
        const int p = def_person(rep, k);
        const SkillRatings r = person_skill(d, p);
        roll(d, p, rep.effort[std::size_t(15 + k)], r.toughness, r.injury_risk);
    }
}

} // namespace fsim
