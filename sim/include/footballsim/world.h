#pragma once

#include <cmath>
#include <array>
#include <cstdint>
#include <span>
#include <utility>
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
    // Player capsules, Part 3. How high the bodies lying at `at` stack (m above the turf; 0 none): one body is his
    // thickness, below a knee; a body stack is two or more, a wall.
    Scalar stack_top_at(Vec2 at, BodyId except = kNoBody) const;
    // The lying body square in his path within `ahead` m (kNoBody none); `stack` set if it's a body stack there.
    BodyId body_in_path(BodyId id, Scalar ahead, bool& stack) const;
    // A hurdle (Part 3): in the air kHurdleAir s - crossing a single body without slowing, tripping or cutting less.
    void start_hurdle(BodyId id);
    // The QB slide (Part 2): down feet first along his run, sliding on; spotted where it started.
    void slide_down(BodyId id);
    // A dive (Part 4): off his feet, flying at `vel` for `seconds`, tipping flat; then he lands flat (a fall, sliding on).
    void start_flight(BodyId id, Vec2 vel, Scalar seconds);
    // His hands got the carrier mid-flight: the flight stops there (he holds on).
    void end_flight(BodyId id);

    // Technique modifiers that last until changed (see Body::drive_scale etc.).
    void set_modifiers(BodyId id, Scalar drive_scale, Scalar pad_shift, Scalar base_scale, Scalar traction_scale = 1);
    void set_speed_scale(BodyId id, Scalar s);
    void set_turn_rate(BodyId id, Scalar r); // #184 item 152: once his route is known
    void set_anchor(BodyId id, Scalar a, Vec2 dir = {-1, 0}, Scalar grip = 1);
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

    // Advance one step (one tick; step_ticks() ticks in fast mode). Bodies with no entry in `inputs`
    // get a neutral input. If a body appears more than once, the last entry wins. Entries for
    // unknown ids are ignored.
    void step(std::span<const BodyInput> inputs);

    // Fast mode (HANDOFF decision 25): each step covers `ticks` ticks (the play logic decides once a
    // step), its physics in `substeps` equal parts (ticks must be a multiple of substeps). Full mode
    // is 1 / 1. Set before the first step.
    void set_step(int ticks, int substeps);
    int step_ticks() const { return step_ticks_; }
    Scalar dt() const { return static_cast<Scalar>(step_ticks_) * kTickDt; } // seconds a step covers
    // Fast mode's engagement arm (section 29): a pass block's hands go on this many metres further
    // apart than where the pair met (0 in full mode).
    void set_engage_arm(Scalar metres) { engage_arm_ = step_ticks_ == 1 ? 0 : metres; }
    Scalar engage_arm() const { return engage_arm_; }
    // ... and its read-ahead: a decision held for a step reaches the field up to a step late (half
    // of its extra ticks on average), so what a player sees "lag ticks ago" is read that many ticks
    // nearer now, between two trail entries (FastMode::read_ahead x the step's extra ticks; 0 in
    // full mode).
    void set_read_ahead(Scalar ticks_factor) { read_ahead_ = step_ticks_ == 1 ? 0 : ticks_factor * static_cast<Scalar>(step_ticks_ - 1); }
    // A position trail (one entry a tick, newest at pos - 1): where it was `lag` ticks ago.
    template <std::size_t N> Vec2 read_trail(const std::array<Vec2, N>& trail, int pos, int lag) const
    {
        const int n = static_cast<int>(N);
        auto at = [&](int l) { return trail[static_cast<std::size_t>(((pos - 1 - l) % n + n) % n)]; };
        if (read_ahead_ <= 0 || lag <= 0) return at(lag);
        const Scalar l = max(Scalar(0), static_cast<Scalar>(lag) - read_ahead_);
        const int i = static_cast<int>(l);
        const Scalar f = l - static_cast<Scalar>(i);
        return at(i) + (at(i + 1) - at(i)) * f;
    }
    // ... and its hold scale: fast mode's hand fight tears free less often (fewer grabs at a beaten
    // rusher), so each tear-free's grab chance is scaled up (FastMode::hold_scale; 1 in full mode).
    void set_hold_scale(Scalar s) { hold_scale_ = step_ticks_ == 1 ? 1 : s; }
    Scalar hold_scale() const { return hold_scale_; }
    // A chance rolled every tick, rolled once a step instead: 1 - (1 - p)^ticks (p itself in full mode).
    Scalar chance(Scalar p) const { return step_ticks_ == 1 ? p : Scalar(1) - std::pow(Scalar(1) - p, static_cast<Scalar>(step_ticks_)); }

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
    void physics_step(bool first);
    void apply_link_forces();
    void drive_and_move();
    Vec2 free_running_force(const Body& b, Vec2 wanted, Scalar most, Vec2 ext) const;
    void resolve_contacts();
    void resolve_contact(Body& a, Body& b);
    void update_facing();
    void update_balance_and_posture();
    void release_links_of_fallen();
    void fall(Body& b);
    Vec2 fall_momentum(const Body& b, Vec2 own_vel) const;
    void start_lying(Body& b);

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
    std::vector<std::pair<std::uint16_t, std::uint16_t>> near_; // broad phase: pairs that may touch this tick
    int contact_iterations_ = 4; // kContactIterations (physics.h)
    int step_ticks_ = 1;         // ticks a step covers (fast mode 2)
    int substeps_ = 1;           // physics passes a step
    Scalar phys_dt_ = kTickDt;   // seconds a physics pass covers
    Scalar engage_arm_ = 0;      // m: fast mode's longer arm at a pass block's engagement
    Scalar read_ahead_ = 0;      // ticks: fast mode's read-ahead on trails
    Scalar hold_scale_ = 1;      // fast mode's grab chance at a tear-free
    std::vector<Vec2> contact_force_;
    std::vector<Vec2> pending_force_; // from apply_force, consumed by the next step
    std::vector<Vec2> pending_shock_; // from apply_impulse: balance only, next step
};

} // namespace fsim
