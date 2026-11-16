#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include "footballsim/body.h"
#include "footballsim/input.h"
#include "footballsim/rng.h"

namespace fsim {

// Input addressed to one body for one tick.
struct BodyInput {
    BodyId id = 0;
    Input input;
};

// The game's source of truth. Advances in fixed 1/60 s ticks; everything that matters is
// decided here. Same seed + same per-tick inputs => same state hash.
class World {
public:
    explicit World(std::uint64_t seed);

    // Adds a body and returns its id. Ids are assigned 0, 1, 2, ... and bodies are stored in id
    // order, so iteration order is always stable.
    BodyId add_body(Side side, const BodyParams& params, Vec2 pos, Vec2 facing = {1, 0});

    // Advance one tick. Bodies with no entry in `inputs` get a neutral input. If a body appears
    // more than once, the last entry wins. Entries for unknown ids are ignored.
    void step(std::span<const BodyInput> inputs);

    std::uint64_t tick() const { return tick_; }
    Scalar time() const { return static_cast<Scalar>(tick_) * kTickDt; }
    std::uint64_t seed() const { return seed_; }

    const std::vector<Body>& bodies() const { return bodies_; }
    const Body& body(BodyId id) const { return bodies_.at(id); }

    // The game's one RNG. Anything random in the sim draws from here, in a stable order.
    Pcg32& rng() { return rng_; }

    // Hash of everything that defines the sim state.
    std::uint64_t state_hash() const;

private:
    void move_body(Body& b, const Input& in);

    std::uint64_t seed_;
    std::uint64_t tick_ = 0;
    Pcg32 rng_;
    std::vector<Body> bodies_;
    std::vector<Input> frame_inputs_; // scratch, indexed by body id
};

} // namespace fsim
