#include "footballsim/ball.h"

#include "footballsim/physics.h"

#include <cmath>

namespace fsim {

namespace {
// (1 - e^(-k t)) / k, t as k -> 0.
Scalar drag_span(Scalar k, Scalar t) { return k <= 0 ? t : (1 - std::exp(-k * t)) / k; }
} // namespace

Vec3 ball_pos_at(const Ball& b, Scalar t)
{
    const Scalar k = b.drag;
    if (k <= 0) return b.pos + b.vel * t + Vec3{Scalar(0), Scalar(0), -Scalar(0.5) * kGravity * t * t};
    const Scalar s = drag_span(k, t);
    return {b.pos.x + b.vel.x * s, b.pos.y + b.vel.y * s, b.pos.z + (b.vel.z + kGravity / k) * s - kGravity * t / k};
}

bool step_ball(Ball& b, Scalar dt)
{
    if (b.state != BallState::InFlight) return false;
    if (b.drag <= 0) {
        b.vel.z -= kGravity * dt;
        b.pos += b.vel * dt;
    } else { // #184 item 97: the exact step under linear drag
        b.pos = ball_pos_at(b, dt);
        const Scalar e = std::exp(-b.drag * dt);
        b.vel = {b.vel.x * e, b.vel.y * e, (b.vel.z + kGravity / b.drag) * e - kGravity / b.drag};
    }
    if (b.pos.z <= 0) {
        b.pos.z = 0;
        return false;
    }
    return true;
}

bool ball_arrival(const Ball& b, Scalar height, Vec3& at, Scalar& time)
{
    if (b.drag > 0) { // #184 item 97: past the apex, z falls monotonically - bisect
        const Scalar k = b.drag;
        const Scalar apex = std::log(1 + k * b.vel.z / kGravity) / k; // vz(t) = 0 (0 if already falling)
        const Scalar t0 = b.vel.z > 0 ? apex : Scalar(0);
        if (ball_pos_at(b, t0).z < height) return false;
        Scalar lo = t0, hi = t0 + 1;
        while (ball_pos_at(b, hi).z >= height) {
            hi += hi - lo + 1;
            if (hi > 60) return false;
        }
        for (int i = 0; i < 50; ++i) {
            const Scalar m = (lo + hi) / 2;
            (ball_pos_at(b, m).z >= height ? lo : hi) = m;
        }
        time = (lo + hi) / 2;
        at = ball_pos_at(b, time);
        at.z = height;
        return true;
    }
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

// Launch speed needed to get from `from` to `to` in exactly `t` seconds (k: linear drag).
Vec3 velocity_for(Vec3 from, Vec3 to, Scalar t, Scalar k = 0)
{
    const Vec3 d = to - from;
    if (k <= 0) return {d.x / t, d.y / t, (d.z + Scalar(0.5) * kGravity * t * t) / t};
    const Scalar s = drag_span(k, t);
    return {d.x / s, d.y / s, (d.z + kGravity * t / k) / s - kGravity / k};
}

} // namespace

ThrowSolution solve_throw(Vec3 from, Vec3 to, Scalar max_speed, ThrowType type, Scalar drag)
{
    // Required speed is high for very short and very long flight times, lowest in between.
    // Every flight time whose required speed fits under the arm is possible: the bullet takes
    // the shortest, the lob sits well toward the highest, the touch pass in between.
    constexpr Scalar kStep = Scalar(0.01);
    Scalar first = -1, last = -1, best_t = Scalar(0.1), best_speed = 1e9;
    for (Scalar t = Scalar(0.1); t <= Scalar(6.0); t += kStep) {
        const Scalar s = length(velocity_for(from, to, t, drag));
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
        sol.velocity = velocity_for(from, to, best_t, drag) * (max_speed / best_speed);
        sol.in_range = false;
        return sol;
    }
    const Scalar share = type == ThrowType::Bullet ? Scalar(0) : (type == ThrowType::Touch ? Scalar(0.15) : Scalar(0.4));
    sol.time = first + share * (last - first);
    sol.velocity = velocity_for(from, to, sol.time, drag);
    sol.in_range = true;
    return sol;
}

} // namespace fsim
