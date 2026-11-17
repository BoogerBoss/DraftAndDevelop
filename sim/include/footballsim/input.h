#pragma once

#include <cmath>
#include <cstdint>

#include "footballsim/vec.h"

namespace fsim {

enum Button : std::uint16_t {
    kButtonNone = 0,
    kButtonSprint = 1u << 0,
    kButtonPrimary = 1u << 1,   // e.g. rush move / juke (meaning set by the play state)
    kButtonSecondary = 1u << 2, // e.g. counter / spin
    kButtonTertiary = 1u << 3,
    kButtonFourth = 1u << 4, // Y
    kButtonFifth = 1u << 5,  // RB
    kButtonSixth = 1u << 6,  // LT
    // Ball-carrier gestures from the right stick (front ends set them from a flick): juke to the
    // runner's left or right, truck (stick up).
    kButtonJukeLeft = 1u << 7,
    kButtonJukeRight = 1u << 8,
    kButtonTruck = 1u << 9,
};

// The right stick as ball-carrier gestures: a flick left or right jukes that way, a flick up trucks.
inline std::uint16_t carrier_gestures(float right_x, float right_y)
{
    if (right_y > 0.6f && right_y > (right_x < 0 ? -right_x : right_x)) return kButtonTruck;
    if (right_x < -0.6f) return kButtonJukeLeft;
    if (right_x > 0.6f) return kButtonJukeRight;
    return kButtonNone;
}

// Passing: each receiver gets a button icon; tap it to throw to him (HANDOFF decision 10).
inline constexpr std::uint16_t kReceiverButtons[5] = {kButtonPrimary, kButtonSecondary, kButtonTertiary,
                                                      kButtonFourth, kButtonFifth};

// One body's input for one tick, from a controller or an AI brain (same rules for both).
// The stick is quantised to int8 so replays are compact and replay exactly.
struct Input {
    std::int8_t move_x = 0; // -127..127
    std::int8_t move_y = 0; // -127..127
    std::uint16_t buttons = kButtonNone;

    static Input from_stick(Vec2 stick, std::uint16_t buttons = kButtonNone)
    {
        const Vec2 s = clamp_length(stick, Scalar(1));
        Input in;
        in.move_x = quantise(s.x);
        in.move_y = quantise(s.y);
        in.buttons = buttons;
        return in;
    }

    // Stick direction, length 0..1.
    Vec2 move() const
    {
        return clamp_length(Vec2(move_x / Scalar(127), move_y / Scalar(127)), Scalar(1));
    }

    bool held(Button b) const { return (buttons & b) != 0; }

    friend constexpr bool operator==(const Input&, const Input&) = default;

private:
    static std::int8_t quantise(Scalar v)
    {
        const long q = std::lround(clamp(v, Scalar(-1), Scalar(1)) * Scalar(127));
        return static_cast<std::int8_t>(q);
    }
};

} // namespace fsim
