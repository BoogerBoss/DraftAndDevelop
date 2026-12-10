#include "footballsim/physics.h"

namespace fsim {

Scalar max_drive_force(const Body& b) { return max_drive_force(b, false); }

Scalar max_drive_force(const Body& b, bool in_contact)
{
    if (b.posture == Posture::Fallen) return 0;
    const Scalar base = in_contact && b.params.contact_drive_force > 0 ? b.params.contact_drive_force : b.params.max_drive_force;
    Scalar f = base * b.drive_scale * leverage(b.params.pad_level + b.pad_shift);
    if (b.posture == Posture::Stumbling) f *= kStumbleDriveFactor;
    return min(f, max_ground_force(b.params) * b.traction_scale);
}

Scalar facing_factor(Vec2 facing, Vec2 force)
{
    if (length_sq(force) < Scalar(1e-12)) return 1;
    // +1 when the force pushes straight into the chest (comes from the front).
    const Scalar from_front = dot(-normalized_or(force, Vec2{}), facing);
    return Scalar(0.8) + Scalar(0.2) * clamp(from_front, -1, 1);
}

Scalar balance_threshold(const BodyParams& p, Scalar facing)
{
    return max_ground_force(p) * p.base_width * facing;
}

BalanceChange update_balance(Body& b, Vec2 external_force, Scalar dt)
{
    BalanceChange change;
    if (b.posture == Posture::Fallen) return change;

    const Scalar force = length(external_force);
    const Scalar threshold =
        balance_threshold(b.params, facing_factor(b.facing, external_force)) * b.base_scale;
    if (force > threshold) {
        b.stability -= kStabilityDrainRate * (force - threshold) / threshold * dt;
    } else {
        b.stability = min(Scalar(1), b.stability + kStabilityRecoverRate * dt);
    }

    if (b.stability <= 0) {
        b.stability = 0;
        b.posture = Posture::Fallen;
        b.fallen_ticks = 0;
        b.vel = {};
        change.fell = true;
    } else if (b.posture == Posture::Upright && b.stability < kStumbleBelow) {
        b.posture = Posture::Stumbling;
        change.stumbled = true;
    } else if (b.posture == Posture::Stumbling && b.stability >= kRecoverAbove) {
        b.posture = Posture::Upright;
        change.recovered = true;
    }
    return change;
}

// Player capsules, Part 1 (starting values; Not set, to rule in the Person Bible).
void apply_body_size(BodyParams& p, const BodySize& s, Scalar avg_height_in, Scalar weight_kg)
{
    constexpr Scalar kIn = Scalar(0.0254);
    const Scalar h_in = s.height > 0 ? s.height : avg_height_in;
    p.height = h_in * kIn;
    p.step_height = Scalar(0.28) * p.height;
    // Shoulders about 20 in at 100 kg, a little wider for a heavier man (an inch a 25 kg).
    p.shoulders = s.shoulders > 0 ? s.shoulders * kIn : (20 + (weight_kg - 100) / 25) * kIn;
    // Lying flat about 11 in at 100 kg, an inch a 30 kg.
    p.thickness = (11 + (weight_kg - 100) / 30) * kIn;
    p.arm_extra = s.arm > 0 && s.arm_avg > 0 ? (s.arm - s.arm_avg) * kIn : Scalar(0);
    // His arm (#184 items 2-4): sent, else his group's average, else 0.44 x his height (33 in at 75 in).
    p.arm = (s.arm > 0 ? s.arm : s.arm_avg > 0 ? s.arm_avg : Scalar(0.44) * h_in) * kIn;
    p.hand_in = s.hand > 0 ? s.hand : Scalar(9.5);
}

// Closest points between segments p1-q1 and p2-q2 (Ericson, Real-Time Collision Detection 5.1.9). A zero-length
// segment is a point, so two upright players reduce to today's centre-to-centre test exactly.
Scalar closest_points(Vec2 p1, Vec2 q1, Vec2 p2, Vec2 q2, Vec2& c1, Vec2& c2)
{
    constexpr Scalar kEps = Scalar(1e-12);
    const Vec2 d1 = q1 - p1, d2 = q2 - p2, r = p1 - p2;
    const Scalar a = dot(d1, d1), e = dot(d2, d2), f = dot(d2, r);
    Scalar s = 0, t = 0;
    if (a <= kEps && e <= kEps) {
        c1 = p1;
        c2 = p2;
        return length_sq(c1 - c2);
    }
    if (a <= kEps) {
        t = clamp(f / e, Scalar(0), Scalar(1));
    } else {
        const Scalar c = dot(d1, r);
        if (e <= kEps) {
            s = clamp(-c / a, Scalar(0), Scalar(1));
        } else {
            const Scalar b = dot(d1, d2);
            const Scalar denom = a * e - b * b;
            s = denom > kEps ? clamp((b * f - c * e) / denom, Scalar(0), Scalar(1)) : Scalar(0);
            t = (b * s + f) / e;
            if (t < 0) {
                t = 0;
                s = clamp(-c / a, Scalar(0), Scalar(1));
            } else if (t > 1) {
                t = 1;
                s = clamp((b - c) / a, Scalar(0), Scalar(1));
            }
        }
    }
    c1 = p1 + d1 * s;
    c2 = p2 + d2 * t;
    return length_sq(c1 - c2);
}

} // namespace fsim
