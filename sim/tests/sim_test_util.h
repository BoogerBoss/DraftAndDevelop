#pragma once

#include <vector>

#include "footballsim/world.h"

namespace fsim::test {

// Run `ticks` ticks with fixed inputs.
inline void run(World& w, const std::vector<BodyInput>& frame, int ticks)
{
    for (int i = 0; i < ticks; ++i) w.step(frame);
}

inline void run(World& w, BodyId id, Input in, int ticks) { run(w, {{id, in}}, ticks); }

inline Input stick(Scalar x, Scalar y, std::uint16_t buttons = kButtonNone)
{
    return Input::from_stick(Vec2{x, y}, buttons);
}

inline int seconds(Scalar s) { return static_cast<int>(s * kTicksPerSecond); }

// Run `ticks` ticks and collect every event.
inline std::vector<Event> run_collect(World& w, const std::vector<BodyInput>& frame, int ticks)
{
    std::vector<Event> all;
    for (int i = 0; i < ticks; ++i) {
        w.step(frame);
        all.insert(all.end(), w.events().begin(), w.events().end());
    }
    return all;
}

inline bool has_event(const std::vector<Event>& events, EventType type, BodyId body)
{
    for (const Event& e : events) {
        if (e.type == type && e.body == body) return true;
    }
    return false;
}

} // namespace fsim::test
