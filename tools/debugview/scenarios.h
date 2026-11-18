#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "footballsim/world.h"

#include "footballsim/passplay.h"

namespace dv {

// A self-contained situation for the debug view. It owns a World, runs AI for every body the
// human isn't driving, and any game logic around the physics (engagement, outcomes).
//
// Everything in step() must be deterministic: a replay is reset(seed) + the recorded human
// inputs, and must reproduce the live run's state hash on every tick.
class Scenario {
public:
    virtual ~Scenario() = default;

    virtual const char* name() const = 0;
    virtual const char* blurb() const = 0;

    virtual void reset(std::uint64_t seed) = 0;
    virtual const fsim::World& world() const = 0;
    virtual fsim::BodyId default_player() const = 0;

    // One tick: the human drives `human`, AI drives everyone else.
    virtual void step(fsim::BodyId human, const fsim::Input& in) = 0;

    // Fixed points to draw (QB spot, targets).
    virtual std::vector<fsim::Vec2> markers() const { return {}; }
    // What the markers are ("QB" spot, "ball" landing spot, the QB's "eyes").
    virtual const char* marker_text() const { return "QB"; }
    // Text tags next to bodies (receiver button icons). rgb = 0xRRGGBB.
    struct Label {
        fsim::BodyId body;
        std::string text;
        unsigned rgb;
    };
    virtual std::vector<Label> labels() const { return {}; }
    // The ball, if there is one in play (x, y, height).
    virtual bool ball(fsim::Vec3& out) const { (void)out; return false; }
    // The body the human should be driving now, if the scenario decides (QB, then carrier).
    virtual fsim::BodyId follow() const { return fsim::kNoBody; }
    // Starting zoom, pixels per metre.
    virtual float zoom() const { return 52; }
    // Short status lines for the HUD (outcome, phase, move windows).
    virtual std::vector<std::string> status() const { return {}; }
    // The scenario's own state goes into the hash too (drill phase, timers).
    virtual std::uint64_t hash() const { return world().state_hash(); }
};

std::vector<std::unique_ptr<Scenario>> make_scenarios();

// Play every pass rep against this coverage call (--coverage N), or -1 to cycle through them.
inline int g_force_coverage = -1;
// Where the human QB starts his eyes on the next snap (Q / left stick click cycles it).
inline fsim::EyesStart g_eyes = fsim::EyesStart::Middle;

} // namespace dv
