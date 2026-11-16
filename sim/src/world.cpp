#include "footballsim/world.h"

#include "footballsim/hash.h"

namespace fsim {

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
    return b.id;
}

void World::step(std::span<const BodyInput> inputs)
{
    frame_inputs_.assign(bodies_.size(), Input{});
    for (const BodyInput& bi : inputs) {
        if (bi.id < frame_inputs_.size()) frame_inputs_[bi.id] = bi.input;
    }

    for (Body& b : bodies_) move_body(b, frame_inputs_[b.id]);

    ++tick_;
}

// M1 movement: the stick sets a target velocity; the body accelerates toward it, limited by
// max_accel. M2 replaces this with drive forces, traction and collisions.
void World::move_body(Body& b, const Input& in)
{
    const Scalar top = in.held(kButtonSprint) ? b.params.sprint_speed : b.params.max_speed;
    const Vec2 target_vel = in.move() * top;

    const Vec2 dv = clamp_length(target_vel - b.vel, b.params.max_accel * kTickDt);
    b.vel += dv;
    b.pos += b.vel * kTickDt;

    // Face the way you are moving (M1). Backpedal/shuffle facing comes with the move set.
    if (length_sq(b.vel) > Scalar(0.25) * Scalar(0.25)) b.facing = normalized_or(b.vel, b.facing);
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
        h.add(b.params.mass);
        h.add(b.params.radius);
        h.add(b.params.max_speed);
        h.add(b.params.sprint_speed);
        h.add(b.params.max_accel);
        h.add(b.pos);
        h.add(b.vel);
        h.add(b.facing);
    }
    return h.value();
}

} // namespace fsim
