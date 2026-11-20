#include "footballsim/ball.h"

#include "footballsim/physics.h"

namespace fsim {

bool step_ball(Ball& b, Scalar dt)
{
    if (b.state != BallState::InFlight) return false;
    b.vel.z -= kGravity * dt;
    b.pos += b.vel * dt;
    if (b.pos.z <= 0) {
        b.pos.z = 0;
        return false;
    }
    return true;
}

bool ball_arrival(const Ball& b, Scalar height, Vec3& at, Scalar& time)
{
    // z(t) = z0 + vz t - g t^2 / 2 = height, take the later (descending) root.
    const Scalar a = Scalar(0.5) * kGravity;
    const Scalar disc = b.vel.z * b.vel.z - 4 * a * (height - b.pos.z);
    if (disc < 0) return false;
    const Scalar t = (b.vel.z + sqrt(disc)) / (2 * a);
    if (t < 0) return false;
    time = t;
    at = {b.pos.x + b.vel.x * t, b.pos.y + b.vel.y * t, height};
    return true;
}

namespace {

// Launch speed needed to get from `from` to `to` in exactly `t` seconds.
Vec3 velocity_for(Vec3 from, Vec3 to, Scalar t)
{
    const Vec3 d = to - from;
    return {d.x / t, d.y / t, (d.z + Scalar(0.5) * kGravity * t * t) / t};
}

} // namespace

ThrowSolution solve_throw(Vec3 from, Vec3 to, Scalar max_speed, ThrowType type)
{
    // Required speed is high for very short and very long flight times, lowest in between.
    // Every flight time whose required speed fits under the arm is possible: the bullet takes
    // the shortest, the lob sits well toward the highest, the touch pass in between.
    constexpr Scalar kStep = Scalar(0.01);
    Scalar first = -1, last = -1, best_t = Scalar(0.1), best_speed = 1e9;
    for (Scalar t = Scalar(0.1); t <= Scalar(6.0); t += kStep) {
        const Scalar s = length(velocity_for(from, to, t));
        if (s < best_speed) {
            best_speed = s;
            best_t = t;
        }
        if (s <= max_speed) {
            if (first < 0) first = t;
            last = t;
        }
    }

    ThrowSolution sol;
    if (first < 0) {
        sol.time = best_t; // beyond the arm: this throw falls short
        sol.velocity = velocity_for(from, to, best_t) * (max_speed / best_speed);
        sol.in_range = false;
        return sol;
    }
    const Scalar share = type == ThrowType::Bullet ? Scalar(0) : (type == ThrowType::Touch ? Scalar(0.15) : Scalar(0.4));
    sol.time = first + share * (last - first);
    sol.velocity = velocity_for(from, to, sol.time);
    sol.in_range = true;
    return sol;
}

} // namespace fsim
