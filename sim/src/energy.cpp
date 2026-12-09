// In-game energy (Rob 2026-11-20; proposal #32 section 1; docs/rulebook.md section 25).
#include "footballsim/energy.h"

#include <cmath>

namespace fsim {

namespace {

Scalar st(int stamina) { return clamp(Scalar(stamina) / 99, 0, 1); }

int lower(int v, int d) { return v - d < 1 ? 1 : v - d; }

int points(Scalar energy, Scalar per, const EnergyRules& r)
{
    if (energy >= r.effect_from) return 0;
    return static_cast<int>(std::lround((r.effect_from - max(energy, Scalar(0))) * per));
}

} // namespace

Scalar play_cost(const BodyEffort& e, int stamina, const EnergyRules& r)
{
    const Scalar raw = r.base_cost + r.per_metre * e.metres + r.per_fast_metre * max(Scalar(0), e.fast_metres - r.fast_free) +
                       r.per_engaged_s * e.engaged;
    return raw * (Scalar(1.35) - Scalar(0.7) * st(stamina));
}

Scalar workload_capacity(int stamina, const EnergyRules& r) { return r.capacity_base + r.capacity_stamina * st(stamina); }

Scalar recovery_scale(int stamina, int recovery, Scalar workload, const EnergyRules& r)
{
    const Scalar load = max(r.workload_floor, 1 - r.workload_slow * workload / workload_capacity(stamina, r));
    // #184 items 31-32 (recovery cut, 2026-12-07): the refill reads stamina, x1.20 at 99, x1.10 at 75, x1.0 at 50; the
    // recovery rating is no longer read (management may still send it). Calibration at the final tuning: stamina's
    // cost and refill together keep about today's 99-against-50 gap.
    (void)recovery;
    return (Scalar(0.8) + Scalar(0.4) * clamp(static_cast<Scalar>(stamina), Scalar(0), Scalar(99)) / 99) * load;
}

// Physical: speed, strength, balance and the power behind his hits; technical: his skills; mental:
// his reads (design 02's groups).
void tire(SkillRatings& s, Scalar energy, const EnergyRules& r)
{
    const int p = points(energy, r.physical, r), t = points(energy, r.technical, r), m = points(energy, r.mental, r);
    if (p == 0 && t == 0 && m == 0) return;
    for (int* v : {&s.speed, &s.hit_power, &s.trucking, &s.break_tackle, &s.balance}) *v = lower(*v, p);
    if (s.jumping_reach >= 0) s.jumping_reach = lower(s.jumping_reach, p); // #184 item 29: jumping tires
    for (int* v : {&s.route_running, &s.hands, &s.man_coverage, &s.press, &s.release, &s.tackling, &s.block_shedding, &s.elusiveness,
                   &s.ball_skills, &s.ball_tracking, &s.blocking, &s.ball_security})
        *v = lower(*v, t);
    for (int* v : {&s.anticipation, &s.play_recognition, &s.vision, &s.pursuit, &s.hustle}) *v = lower(*v, m);
    s.each_technical_split([&](int& v) { v = lower(v, t); });
    s.each_mental_split([&](int& v) { v = lower(v, m); });
    s.each_physical_split([&](int& v) { v = lower(v, p); });
    s.each_movement([&](int& v) { v = lower(v, p); }); // #89 13-15: physical, they tire as speed does
    card_tire(s.card, p, t, m); // (the card)
}

void tire(LinemanRatings& s, Scalar energy, const EnergyRules& r)
{
    const int p = points(energy, r.physical, r), t = points(energy, r.technical, r), m = points(energy, r.mental, r);
    if (p == 0 && t == 0 && m == 0) return;
    for (int* v : {&s.strength, &s.speed, &s.balance, &s.footwork}) *v = lower(*v, p);
    s.each_movement([&](int& v) { v = lower(v, p); }); // #89 13-15
    for (int* v : {&s.technique, &s.power_moves, &s.finesse_moves, &s.anchor}) *v = lower(*v, t);
    for (int* v : {&s.anticipation, &s.pursuit, &s.hustle}) *v = lower(*v, m);
    s.each_mental_split([&](int& v) { v = lower(v, m); });
    if (s.run_footwork >= 0) s.run_footwork = lower(s.run_footwork, p);
    for (int* v : {&s.run_technique, &s.run_power, &s.speed_rush, &s.double_teams, &s.lead_block})
        if (*v >= 0) *v = lower(*v, t);
    card_tire(s.card, p, t, m); // (the card)
}

void tire(QbRatings& s, Scalar energy, const EnergyRules& r)
{
    s.arm = lower(s.arm, points(energy, r.physical, r));
    s.each_movement([&](int& v) { v = lower(v, points(energy, r.physical, r)); }); // #89 13-15
    const int tp = points(energy, r.technical, r), mp = points(energy, r.mental, r);
    s.each_accuracy([&](int& v) { v = lower(v, tp); });
    s.each_mental([&](int& v) { v = lower(v, mp); });
    s.pocket = lower(s.pocket, points(energy, r.mental, r));
    card_tire(s.card, points(energy, r.physical, r), points(energy, r.technical, r), points(energy, r.mental, r)); // (the card)
}

const char* energy_word(Scalar energy)
{
    if (energy >= 90) return "fresh";
    if (energy >= 80) return "good";
    if (energy >= 60) return "tired";
    return "exhausted";
}

} // namespace fsim
