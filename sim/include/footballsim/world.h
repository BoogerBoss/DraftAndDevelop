#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include "footballsim/body.h"
#include "footballsim/input.h"
#include "footballsim/link.h"
#include "footballsim/rng.h"

namespace fsim {

// Input addressed to one body for one tick.
struct BodyInput {
    BodyId id = 0;
    Input input;
};

enum class EventType : std::uint8_t {
    Stumbled,
    Recovered,
    Fell,
    GotUp,
    LinkBroken,   // pulled apart past its break force (a shed)
    LinkReleased, // removed because one side went down
};

// Something that happened during a tick, for presentation, stats and tests.
struct Event {
    EventType type = EventType::Stumbled;
    std::uint64_t tick = 0;
    BodyId body = kNoBody;
    BodyId other = kNoBody;
    LinkId link = kNoLink;
};

// The game's source of truth. Advances in fixed 1/60 s ticks; everything that matters is
// decided here. Same seed + same per-tick inputs => same state hash.
//
// Each tick: link forces -> drive forces (traction/strength limited) -> move -> resolve contacts
// -> facing -> balance (stumble/fall/get up).
class World {
public:
    explicit World(std::uint64_t seed);

    // Adds a body and returns its id. Ids are assigned 0, 1, 2, ... and bodies are stored in id
    // order, so iteration order is always stable.
    BodyId add_body(Side side, const BodyParams& params, Vec2 pos, Vec2 facing = {1, 0});

    // Lock hands between two upright bodies. Returns kNoLink if either id is invalid, they are
    // the same body, or one of them is down.
    LinkId add_link(BodyId a, BodyId b, const LinkParams& params = {});
    bool remove_link(LinkId id);

    // Put a body on the ground now (e.g. a tackle the sim decided).
    void knock_down(BodyId id);

    // Technique modifiers that last until changed (see Body::drive_scale etc.).
    void set_modifiers(BodyId id, Scalar drive_scale, Scalar pad_shift, Scalar base_scale, Scalar traction_scale = 1);
    void set_speed_scale(BodyId id, Scalar s);
    // Start a body already moving (a player in motion at the snap).
    void set_velocity(BodyId id, Vec2 v);
    // An outside force (a punch, a shove) acting on a body during the next step only. The body
    // braces against it like any other external force, and it counts toward balance.
    void apply_force(BodyId id, Vec2 force);
    // An instant change of momentum (a grab, a collision the sim resolves itself): velocity
    // changes now, and the shock counts against the body's balance on the next step.
    void apply_impulse(BodyId id, Vec2 impulse, bool shock = true);
    // Change a link's spring (inside vs outside hands, a swim weakening the grip, a long arm).
    bool set_link_params(LinkId id, const LinkParams& params);
    // Id of the link joining a and b, or kNoLink.
    LinkId link_between(BodyId a, BodyId b) const;

    // Advance one tick. Bodies with no entry in `inputs` get a neutral input. If a body appears
    // more than once, the last entry wins. Entries for unknown ids are ignored.
    void step(std::span<const BodyInput> inputs);

    std::uint64_t tick() const { return tick_; }
    Scalar time() const { return static_cast<Scalar>(tick_) * kTickDt; }
    std::uint64_t seed() const { return seed_; }

    const std::vector<Body>& bodies() const { return bodies_; }
    const Body& body(BodyId id) const { return bodies_.at(id); }
    const std::vector<Link>& links() const { return links_; }
    const Link* find_link(LinkId id) const;

    // Events from the most recent step (and knock_down calls since).
    const std::vector<Event>& events() const { return events_; }

    // The game's one RNG. Anything random in the sim draws from here, in a stable order.
    Pcg32& rng() { return rng_; }

    // Hash of everything that defines the sim state.
    std::uint64_t state_hash() const;

private:
    void apply_link_forces();
    void drive_and_move();
    void resolve_contacts();
    void resolve_contact(Body& a, Body& b);
    void update_facing();
    void update_balance_and_posture();
    void release_links_of_fallen();
    void fall(Body& b);

    std::uint64_t seed_;
    std::uint64_t tick_ = 0;
    Pcg32 rng_;
    std::vector<Body> bodies_;
    std::vector<Link> links_; // kept in id order
    LinkId next_link_id_ = 0;
    std::vector<Event> events_;

    // Per-tick scratch, indexed by body id.
    std::vector<Input> frame_inputs_;
    std::vector<Vec2> link_force_;
    std::vector<Vec2> contact_force_;
    std::vector<Vec2> pending_force_; // from apply_force, consumed by the next step
    std::vector<Vec2> pending_shock_; // from apply_impulse: balance only, next step
};

} // namespace fsim
