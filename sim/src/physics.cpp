#include "footballsim/physics.h"

namespace fsim {

Scalar max_drive_force(const Body& b)
{
    if (b.posture == Posture::Fallen) return 0;
    Scalar f = b.params.max_drive_force * b.drive_scale * leverage(b.params.pad_level + b.pad_shift);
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

} // namespace fsim
