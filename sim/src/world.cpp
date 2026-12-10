#include "footballsim/world.h"

#include <algorithm>
#include <cmath>

#include "footballsim/hash.h"
#include "footballsim/physics.h"

namespace fsim {

namespace {

// Anchoring (Body::anchor): the full bonus once he is losing ground at this speed (m/s).
constexpr Scalar kAnchorSpeed = Scalar(0.3);

Scalar inverse_mass(const Body& b)
{
    // Bodies on the ground are obstacles: other bodies bounce off them, they don't get shoved.
    return b.is_down() ? Scalar(0) : Scalar(1) / b.params.mass;
}

// Rotate `facing` toward `desired` (both unit vectors) by at most `max_step` radians.
Vec2 turn_toward(Vec2 facing, Vec2 desired, Scalar max_step)
{
    const Scalar c = cos(max_step);
    if (dot(facing, desired) >= c) return desired;
    const Scalar s = cross(facing, desired) >= 0 ? sin(max_step) : -sin(max_step);
    const Vec2 turned{facing.x * c - facing.y * s, facing.x * s + facing.y * c};
    return normalized_or(turned, facing);
}

} // namespace

World::World(std::uint64_t seed) : seed_(seed), rng_(seed) {}

BodyId World::add_body(Side side, const BodyParams& params, Vec2 pos, Vec2 facing)
{
    Body b;
    b.id = static_cast<BodyId>(bodies_.size());
    b.side = side;
    b.params = params;
    b.pos = pos;
    b.facing = normalized_or(facing, Vec2(1, 0));
    bodies_.push_back(b);
    pending_force_.push_back({});
    pending_shock_.push_back({});
    return b.id;
}

void World::set_modifiers(BodyId id, Scalar drive_scale, Scalar pad_shift, Scalar base_scale, Scalar traction_scale)
{
    if (id >= bodies_.size()) return;
    Body& b = bodies_[id];
    b.drive_scale = drive_scale;
    b.pad_shift = pad_shift;
    b.base_scale = base_scale;
    b.traction_scale = traction_scale;
}

void World::set_speed_scale(BodyId id, Scalar s)
{
    if (id < bodies_.size()) bodies_[id].speed_scale = s;
}

void World::set_turn_rate(BodyId id, Scalar r)
{
    if (id < bodies_.size()) bodies_[id].params.turn_rate = r;
}

void World::set_anchor(BodyId id, Scalar a, Vec2 dir, Scalar grip)
{
    if (id >= bodies_.size()) return;
    bodies_[id].anchor = a;
    bodies_[id].anchor_grip = grip;
    bodies_[id].anchor_dir = normalized_or(dir, Vec2{-1, 0});
}

void World::set_velocity(BodyId id, Vec2 v)
{
    if (id < bodies_.size()) bodies_[id].vel = v;
}

void World::apply_force(BodyId id, Vec2 force)
{
    if (id < pending_force_.size()) pending_force_[id] += force;
}

void World::apply_impulse(BodyId id, Vec2 impulse, bool shock)
{
    if (id >= bodies_.size() || bodies_[id].is_down()) return;
    bodies_[id].vel += impulse / bodies_[id].params.mass;
    if (shock) pending_shock_[id] += impulse / phys_dt_;
}

bool World::set_link_params(LinkId id, const LinkParams& params)
{
    for (Link& l : links_) {
        if (l.id == id) {
            l.params = params;
            return true;
        }
    }
    return false;
}

LinkId World::link_between(BodyId a, BodyId b) const
{
    const BodyId lo = std::min(a, b), hi = std::max(a, b);
    for (const Link& l : links_) {
        if (l.a == lo && l.b == hi) return l.id;
    }
    return kNoLink;
}

LinkId World::add_link(BodyId a, BodyId b, const LinkParams& params)
{
    if (a == b || a >= bodies_.size() || b >= bodies_.size()) return kNoLink;
    if (bodies_[a].is_down() || bodies_[b].is_down()) return kNoLink;
    Link l;
    l.id = next_link_id_++;
    l.a = std::min(a, b);
    l.b = std::max(a, b);
    l.params = params;
    links_.push_back(l);
    return l.id;
}

bool World::remove_link(LinkId id)
{
    const auto it = std::find_if(links_.begin(), links_.end(), [id](const Link& l) { return l.id == id; });
    if (it == links_.end()) return false;
    links_.erase(it);
    return true;
}

const Link* World::find_link(LinkId id) const
{
    const auto it = std::find_if(links_.begin(), links_.end(), [id](const Link& l) { return l.id == id; });
    return it == links_.end() ? nullptr : &*it;
}

Scalar World::stack_top_at(Vec2 at, BodyId except) const
{
    Scalar top = 0;
    for (const Body& o : bodies_) {
        if (o.id == except || !o.lying()) continue;
        Vec2 c1, c2;
        if (closest_points(at, at, o.shadow_a(), o.shadow_b(), c1, c2) < o.shadow_radius() * o.shadow_radius()) top += o.params.thickness;
    }
    return top;
}

BodyId World::body_in_path(BodyId id, Scalar ahead, bool& stack) const
{
    const Body& b = bodies_[id];
    stack = false;
    const Scalar sp = length(b.vel);
    if (sp < Scalar(0.5)) return kNoBody;
    const Vec2 fwd = b.vel / sp;
    BodyId best = kNoBody;
    Scalar best_d = ahead;
    for (const Body& o : bodies_) {
        if (o.id == id || !o.lying()) continue;
        Vec2 c1, c2;
        // His path: a segment ahead of him; square in it when the body's shadow touches it.
        if (closest_points(b.pos, b.pos + fwd * ahead, o.shadow_a(), o.shadow_b(), c1, c2) > o.shadow_radius() * o.shadow_radius()) continue;
        const Scalar d = dot(c1 - b.pos, fwd);
        if (d < best_d) {
            best_d = d;
            best = o.id;
            stack = stack_top_at(c2) > b.params.step_height;
        }
    }
    return best;
}

void World::start_hurdle(BodyId id)
{
    if (id >= bodies_.size() || bodies_[id].is_down() || bodies_[id].air_ticks > 0) return;
    bodies_[id].air_ticks = static_cast<std::uint32_t>(std::lround(kHurdleAir * static_cast<Scalar>(kTicksPerSecond)));
}

void World::slide_down(BodyId id)
{
    if (id >= bodies_.size() || bodies_[id].is_down()) return;
    Body& b = bodies_[id];
    b.fall_vel = b.vel;
    b.posture = Posture::Fallen;
    b.stability = 0;
    b.fallen_ticks = 0;
    start_lying(b);
    b.lie_dir = normalized_or(-b.vel, -b.facing); // feet first: his head back along his run
    events_.push_back({EventType::Fell, tick_, b.id});
}

void World::start_flight(BodyId id, Vec2 vel, Scalar seconds)
{
    if (id >= bodies_.size() || bodies_[id].is_down()) return;
    Body& b = bodies_[id];
    b.vel = vel;
    b.facing = normalized_or(vel, b.facing);
    b.fly_time = max(seconds, kTickDt);
    b.fly_ticks = static_cast<std::uint32_t>(std::max<long>(1, std::lround(seconds * static_cast<Scalar>(kTicksPerSecond))));
}

void World::end_flight(BodyId id)
{
    if (id >= bodies_.size()) return;
    bodies_[id].fly_ticks = 0;
    bodies_[id].tilt = 0;
}

void World::knock_down(BodyId id)
{
    if (id >= bodies_.size() || bodies_[id].is_down()) return;
    fall(bodies_[id]);
    release_links_of_fallen();
}

// Falling with the hit (rulebook 18): his momentum at `own_vel` and that of everyone still holding him (the links go
// after a fall), over their weight.
Vec2 World::fall_momentum(const Body& b, Vec2 own_vel) const
{
    Vec2 p = own_vel * b.params.mass;
    Scalar m = b.params.mass;
    for (const Link& l : links_) {
        if (l.a != b.id && l.b != b.id) continue;
        const Body& o = bodies_[l.a == b.id ? l.b : l.a];
        if (o.is_down()) continue;
        p += o.vel * o.params.mass;
        m += o.params.mass;
    }
    return p * (Scalar(1) / m);
}

void World::fall(Body& b)
{
    b.fall_vel = fall_momentum(b, b.vel);
    b.posture = Posture::Fallen;
    b.stability = 0;
    b.fallen_ticks = 0;
    start_lying(b);
    events_.push_back({EventType::Fell, tick_, b.id});
}

// Player capsules, Part 2: he goes down the way the hit takes him (fall_vel: his momentum and that of everyone holding
// him, any direction), tips flat along it, and his body slides on with it (drive_and_move). Standing still when he
// went down: along his facing, nothing to slide.
void World::start_lying(Body& b)
{
    b.lie_dir = normalized_or(b.fall_vel, b.facing);
    b.fell_at = b.pos;
    b.vel = b.fall_vel;
}

void World::set_step(int ticks, int substeps)
{
    step_ticks_ = std::max(1, ticks);
    substeps_ = std::clamp(substeps, 1, step_ticks_);
    while (step_ticks_ % substeps_ != 0) --substeps_;
    phys_dt_ = static_cast<Scalar>(step_ticks_ / substeps_) * kTickDt;
}

void World::step(std::span<const BodyInput> inputs)
{
    events_.clear();
    const std::size_t n = bodies_.size();
    frame_inputs_.assign(n, Input{});
    for (const BodyInput& bi : inputs) {
        if (bi.id < n) frame_inputs_[bi.id] = bi.input;
    }
    for (int s = 0; s < substeps_; ++s) physics_step(s == 0);
    for (Vec2& f : pending_force_) f = {};
}

void World::physics_step(bool first)
{
    const std::size_t n = bodies_.size();
    link_force_.assign(n, Vec2{});
    contact_force_.assign(n, Vec2{});

    apply_link_forces();
    // Outside forces (punches, shoves) join the hand forces: braced against, felt by balance. A
    // force lasts the whole step (every substep); a shock lands once.
    for (std::size_t i = 0; i < n; ++i) {
        if (!bodies_[i].is_down()) link_force_[i] += pending_force_[i];
        if (first) contact_force_[i] += pending_shock_[i];
        if (first) pending_shock_[i] = {};
    }
    drive_and_move();
    resolve_contacts();
    update_facing();
    update_balance_and_posture();
    release_links_of_fallen();

    tick_ += static_cast<std::uint64_t>(step_ticks_ / substeps_);
}

// Spring-damper along the line between the two centres. Pulling past break_force tears the
// hands free.
void World::apply_link_forces()
{
    for (auto it = links_.begin(); it != links_.end();) {
        const Body& a = bodies_[it->a];
        const Body& b = bodies_[it->b];
        const Vec2 d = b.pos - a.pos;
        const Vec2 axis = normalized_or(d, Vec2(1, 0));
        const Scalar stretch = length(d) - it->params.rest_length;
        const Scalar f = it->params.stiffness * stretch + it->params.damping * dot(b.vel - a.vel, axis);
        it->tension = f;
        if (f > it->params.break_force) {
            events_.push_back({EventType::LinkBroken, tick_, it->a, it->b, it->id});
            it = links_.erase(it);
            continue;
        }
        link_force_[a.id] += axis * f;
        link_force_[b.id] -= axis * f;
        ++it;
    }
}

// Agility owns the sideways push up to kAgileUpTo of his sprint speed (a jump cut in the hole, a juke), change of
// direction from kCodFrom (a cut at full speed), blended between.
constexpr Scalar kAgileUpTo = Scalar(0.4), kCodFrom = Scalar(0.85);

// The legs' push toward `wanted`, at most `most`. Running free (no hands on him) the movement ratings shape the
// limit (rulebook 33): the push the way he's going (getting to speed) x accel_scale; sideways or braking x the
// cut scale - agility at low speed blending into change of direction (kAgileUpTo, kCodFrom). An ellipse
// round his line of running; never more than his cleats hold. All three at 1: the plain limit, as before.
Vec2 World::free_running_force(const Body& b, Vec2 wanted, Scalar most, Vec2 ext) const
{
    const BodyParams& p = b.params;
    if ((p.accel_scale == 1 && p.quickness_scale == 1 && p.cod_scale == 1) || length_sq(ext) > 0) return clamp_length(wanted, most);
    const Scalar speed = length(b.vel);
    const Vec2 fwd = speed > Scalar(0.5) ? b.vel / speed : b.facing; // (standing: off his stance - a side step is agility)
    const Scalar t = clamp((speed - kAgileUpTo * p.sprint_speed) / ((kCodFrom - kAgileUpTo) * p.sprint_speed), Scalar(0), Scalar(1));
    const Scalar cut = p.quickness_scale + (p.cod_scale - p.quickness_scale) * t;
    const Scalar along = dot(wanted, fwd);
    const Vec2 side = wanted - fwd * along;
    const Scalar s_along = along >= 0 ? p.accel_scale : cut;
    // Squash into the unit circle, clamp, stretch back.
    const Vec2 n = clamp_length(fwd * (along / s_along) + side / cut, most);
    const Scalar n_along = dot(n, fwd);
    const Vec2 f = fwd * (n_along * s_along) + (n - fwd * n_along) * cut;
    return clamp_length(f, max(most, max_ground_force(p) * b.traction_scale));
}

// The stick sets a target velocity. The legs push to reach it, also bracing against the hands
// on them, but only as hard as strength x leverage and traction allow.
void World::drive_and_move()
{
    for (Body& b : bodies_) {
        if (b.is_down()) {
            // Sliding on with the hit, slowing to a stop (Part 2); tipping flat over the fall.
            const Scalar sp = length(b.vel);
            b.vel = sp > kFallSlideDecel * phys_dt_ ? b.vel * ((sp - kFallSlideDecel * phys_dt_) / sp) : Vec2{};
            b.pos += b.vel * phys_dt_;
            b.tilt = min(Scalar(1), b.tilt + phys_dt_ / kFallTipTime);
            b.drive_force = {};
            continue;
        }
        const std::uint32_t sub = static_cast<std::uint32_t>(step_ticks_ / substeps_);
        if (b.fly_ticks > 0) {
            // A diver in flight (Part 4): no legs, flying on the way he launched, tipping flat; he lands flat at the end.
            b.pos += b.vel * phys_dt_;
            b.tilt = min(Scalar(1), b.tilt + phys_dt_ / b.fly_time);
            b.drive_force = {};
            b.fly_ticks = b.fly_ticks > sub ? b.fly_ticks - sub : 0;
            if (b.fly_ticks == 0) {
                const Scalar tilt = b.tilt;
                fall(b);
                b.tilt = tilt;
            }
            continue;
        }
        const Input& in = frame_inputs_[b.id];
        b.air_ticks = b.air_ticks > sub ? b.air_ticks - sub : 0;
        // Stepping over a body (Part 3): slower while his feet cross it; a new crossing may trip him - 2% at full speed,
        // none at a walk, less with balance and change of direction; a trip a stumble, sometimes a fall.
        const bool over = b.over_body && b.air_ticks == 0;
        if (over && !b.was_over) {
            const Scalar s = length(b.vel) / max(Scalar(1), b.params.sprint_speed);
            const Scalar bal = clamp((b.params.base_width - Scalar(0.6)) / Scalar(0.9), Scalar(0), Scalar(1));
            const Scalar p_trip = kTripBase * s * s * clamp(1 + 2 * (Scalar(0.75) - bal), Scalar(0.2), Scalar(2)) * clamp(2 - b.params.cod_scale, Scalar(0.5), Scalar(1.5));
            if (rng_.next_unit() < p_trip) {
                if (rng_.next_unit() < kTripFall) {
                    b.tripped_over = b.over_id;
                    fall(b);
                    b.was_over = false;
                    continue;
                }
                if (b.posture == Posture::Upright) {
                    b.posture = Posture::Stumbling;
                    b.stability = min(b.stability, kStumbleBelow * Scalar(0.5));
                    events_.push_back({EventType::Stumbled, tick_, b.id});
                }
            }
        }
        b.was_over = over;
        const Scalar top = (in.held(kButtonSprint) ? b.params.sprint_speed : b.params.max_speed) * b.speed_scale * (over ? kOverSpeed : Scalar(1));
        const Vec2 target_vel = in.move() * top;
        const Vec2 ext = link_force_[b.id];

        const Vec2 wanted = (target_vel - b.vel) * (b.params.mass / phys_dt_) - ext;
        Scalar most = max_drive_force(b, length_sq(ext) > 0); // #184 item 23: hands on him, his strength
        if (b.anchor > 0) {
            // Anchoring: driven back toward the QB by the hands on him, braking, the legs hold more than they
            // push. Only that way: a man slipping past (a swim, a rip) or riding him sideways (a stunt's crash)
            // beats a planted blocker as he should.
            const Scalar losing = dot(ext, b.anchor_dir) > 0 ? dot(b.vel, b.anchor_dir) : Scalar(0);
            // (Still no more than his cleats can hold: traction caps it as it caps the push.)
            if (losing > 0) most = min(most * (1 + b.anchor * min(Scalar(1), losing / kAnchorSpeed)), max_ground_force(b.params) * b.traction_scale * b.anchor_grip);
        }
        b.drive_force = free_running_force(b, wanted, most, ext);
        if (over && length_sq(b.vel) > Scalar(0.25)) { // one foot in the air: he cuts much less sharply (Part 3)
            const Vec2 fwd = normalized_or(b.vel, b.facing);
            const Vec2 side = b.drive_force - fwd * dot(b.drive_force, fwd);
            b.drive_force -= side * (1 - kOverTurn);
        }
        b.vel += (b.drive_force + ext) * (phys_dt_ / b.params.mass);
        if (over) b.vel = clamp_length(b.vel, b.params.sprint_speed * b.speed_scale * kOverSpeed); // his feet over it: 2/3 of his top
        b.pos += b.vel * phys_dt_;
    }
}

// Broad phase: only pairs within reach of touching this tick are checked (a pair further apart
// than their radii + kContactReach can't meet inside one tick's iterations: the pushes apart are a
// fraction of an overlap). Same pairs in the same order as checking every pair, so the same result.
void World::resolve_contacts()
{
    const std::size_t n = bodies_.size();
    near_.clear();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            const Scalar reach = bodies_[i].shadow_radius() + bodies_[i].shadow_half() + bodies_[j].shadow_radius()
                + bodies_[j].shadow_half() + kContactReach;
            if (length_sq(bodies_[j].pos - bodies_[i].pos) < reach * reach)
                near_.push_back({static_cast<std::uint16_t>(i), static_cast<std::uint16_t>(j)});
        }
    }
    for (Body& b : bodies_) {
        b.over_body = false;
        b.over_id = kNoBody;
    }
    for (int iter = 0; iter < contact_iterations_; ++iter) {
        for (const auto& [i, j] : near_) resolve_contact(bodies_[i], bodies_[j]);
    }
}

// Inelastic contact between two capsules' shadows (player capsules, Part 1): their closest points act as two discs
// (upright, the centres: exactly today's). Cancel the closing speed with an impulse, then push them apart so they don't
// overlap. The impulse becomes a contact force for the balance check. Space only: real sizes (S1).
void World::resolve_contact(Body& a, Body& b)
{
    const Scalar ia = inverse_mass(a);
    const Scalar ib = inverse_mass(b);
    if (ia + ib <= 0) return;

    Vec2 ca = a.pos, cb = b.pos;
    if (a.tilt > 0 || b.tilt > 0) closest_points(a.shadow_a(), a.shadow_b(), b.shadow_a(), b.shadow_b(), ca, cb);
    const Vec2 d = cb - ca;
    const Scalar r = a.shadow_radius() + b.shadow_radius();
    const Scalar dist_sq = length_sq(d);
    if (dist_sq >= r * r) return;

    // Part 3: a standing man meets a body lying flat. Below his knee (one body), he steps over it - no bump; a body stack
    // above his knee is a wall (the bump below: it can't be moved), hurdling or not.
    if (a.lying() != b.lying() && !a.is_down() != !b.is_down()) {
        Body& up = a.lying() ? b : a;
        const Body& flat = a.lying() ? a : b;
        if (stack_top_at(a.lying() ? ca : cb) <= up.params.step_height) {
            up.over_body = true;
            up.over_id = flat.id;
            return;
        }
    }

    const Scalar dist = sqrt(dist_sq);
    const Vec2 normal = dist > Scalar(1e-9) ? d / dist : normalized_or(b.pos - a.pos, Vec2(1, 0));

    const Scalar closing = dot(b.vel - a.vel, normal);
    if (closing < 0) {
        const Vec2 impulse = normal * (-closing / (ia + ib));
        a.vel -= impulse * ia;
        b.vel += impulse * ib;
        contact_force_[a.id] -= impulse / phys_dt_;
        contact_force_[b.id] += impulse / phys_dt_;
    }

    const Scalar overlap = r - dist;
    if (overlap > kContactSlop) {
        const Vec2 correction = normal * ((overlap - kContactSlop) * kContactCorrection / (ia + ib));
        a.pos -= correction * ia;
        b.pos += correction * ib;
    }
}

// Engaged players square up to the man in their hands; otherwise face the way you move.
// Turning is rate-limited.
void World::update_facing()
{
    std::vector<BodyId> partner(bodies_.size(), kNoBody);
    for (const Link& l : links_) {
        if (partner[l.a] == kNoBody) partner[l.a] = l.b;
        if (partner[l.b] == kNoBody) partner[l.b] = l.a;
    }
    for (Body& b : bodies_) {
        if (b.is_down()) continue;
        Vec2 desired = b.facing;
        if (partner[b.id] != kNoBody) {
            desired = normalized_or(bodies_[partner[b.id]].pos - b.pos, b.facing);
        } else if (length_sq(b.vel) > Scalar(0.25) * Scalar(0.25)) {
            desired = normalized_or(b.vel, b.facing);
        }
        b.facing = turn_toward(b.facing, desired, b.params.turn_rate * phys_dt_ * (b.over_body && b.air_ticks == 0 ? kOverTurn : Scalar(1)));
    }
}

void World::update_balance_and_posture()
{
    for (Body& b : bodies_) {
        b.external_force = link_force_[b.id] + contact_force_[b.id];

        if (b.is_down()) {
            const auto get_up_ticks = static_cast<std::uint32_t>(
                std::lround(b.params.get_up_time * static_cast<Scalar>(kTicksPerSecond)));
            b.fallen_ticks += static_cast<std::uint32_t>(step_ticks_ / substeps_);
            if (b.fallen_ticks >= get_up_ticks) {
                // Up where his hips are (the capsule's middle: pos), standing again (Part 2).
                b.tilt = 0;
                b.vel = {};
                b.tripped_over = kNoBody;
                b.posture = Posture::Upright;
                b.stability = kGetUpStability;
                b.fallen_ticks = 0;
                events_.push_back({EventType::GotUp, tick_, b.id});
            }
            continue;
        }

        if (b.fly_ticks > 0) continue; // in the air: he lands at the end of it
        const Vec2 v_before = b.vel;
        const BalanceChange c = update_balance(b, b.external_force, phys_dt_);
        if (c.fell) {
            b.fall_vel = fall_momentum(b, v_before);
            start_lying(b);
        }
        if (c.stumbled) events_.push_back({EventType::Stumbled, tick_, b.id});
        if (c.recovered) events_.push_back({EventType::Recovered, tick_, b.id});
        if (c.fell) events_.push_back({EventType::Fell, tick_, b.id});
    }
}

void World::release_links_of_fallen()
{
    for (auto it = links_.begin(); it != links_.end();) {
        if (bodies_[it->a].is_down() || bodies_[it->b].is_down()) {
            events_.push_back({EventType::LinkReleased, tick_, it->a, it->b, it->id});
            it = links_.erase(it);
        } else {
            ++it;
        }
    }
}

std::uint64_t World::state_hash() const
{
    Hasher h;
    h.add_u64(seed_);
    h.add_u64(tick_);
    h.add_u64(rng_.state());
    h.add_u64(rng_.increment());
    h.add_u32(static_cast<std::uint32_t>(bodies_.size()));
    for (const Body& b : bodies_) {
        h.add_u16(b.id);
        h.add_u8(static_cast<std::uint8_t>(b.side));
        const BodyParams& p = b.params;
        for (Scalar v : {p.mass, p.radius, p.max_speed, p.sprint_speed, p.max_drive_force, p.traction,
                         p.pad_level, p.base_width, p.turn_rate, p.get_up_time}) {
            h.add(v);
        }
        if (p.accel_scale != 1 || p.quickness_scale != 1 || p.cod_scale != 1) { // (only when set: older hashes stand)
            h.add(p.accel_scale);
            h.add(p.quickness_scale);
            h.add(p.cod_scale);
        }
        h.add(b.pos);
        h.add(b.vel);
        h.add(b.facing);
        h.add(b.drive_scale);
        h.add(b.pad_shift);
        h.add(b.base_scale);
        h.add(b.traction_scale);
        h.add(b.speed_scale);
        h.add(b.anchor);
        h.add(b.anchor_grip);
        h.add(b.anchor_dir);
        h.add_u8(static_cast<std::uint8_t>(b.posture));
        h.add(b.stability);
        h.add_u32(b.fallen_ticks);
        h.add(b.tilt); // player capsules
        h.add(b.lie_dir);
        h.add(b.fell_at);
        h.add_u32(b.air_ticks);
        h.add_u32(b.fly_ticks);
        h.add_u8(b.over_body ? 1 : 0);
        h.add(b.drive_force);
        h.add(b.external_force);
    }
    h.add_u32(next_link_id_);
    h.add_u32(static_cast<std::uint32_t>(links_.size()));
    for (const Link& l : links_) {
        h.add_u32(l.id);
        h.add_u16(l.a);
        h.add_u16(l.b);
        h.add(l.params.rest_length);
        h.add(l.params.stiffness);
        h.add(l.params.damping);
        h.add(l.params.break_force);
        h.add(l.tension);
    }
    return h.value();
}

} // namespace fsim
