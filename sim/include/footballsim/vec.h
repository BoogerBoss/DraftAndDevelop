#pragma once

#include "footballsim/scalar.h"

namespace fsim {

// 2D vector on the field plane. x runs along the field (goal line to goal line), y across it.
struct Vec2 {
    Scalar x = 0;
    Scalar y = 0;

    constexpr Vec2() = default;
    constexpr Vec2(Scalar x_, Scalar y_) : x(x_), y(y_) {}

    constexpr Vec2& operator+=(Vec2 o) { x += o.x; y += o.y; return *this; }
    constexpr Vec2& operator-=(Vec2 o) { x -= o.x; y -= o.y; return *this; }
    constexpr Vec2& operator*=(Scalar s) { x *= s; y *= s; return *this; }
    constexpr Vec2& operator/=(Scalar s) { x /= s; y /= s; return *this; }

    friend constexpr Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
    friend constexpr Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
    friend constexpr Vec2 operator-(Vec2 a) { return {-a.x, -a.y}; }
    friend constexpr Vec2 operator*(Vec2 a, Scalar s) { return {a.x * s, a.y * s}; }
    friend constexpr Vec2 operator*(Scalar s, Vec2 a) { return {a.x * s, a.y * s}; }
    friend constexpr Vec2 operator/(Vec2 a, Scalar s) { return {a.x / s, a.y / s}; }
    friend constexpr bool operator==(Vec2 a, Vec2 b) = default;
};

constexpr Scalar dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
// z of the 3D cross product: > 0 when b is counter-clockwise from a.
constexpr Scalar cross(Vec2 a, Vec2 b) { return a.x * b.y - a.y * b.x; }
constexpr Scalar length_sq(Vec2 v) { return dot(v, v); }
inline Scalar length(Vec2 v) { return sqrt(length_sq(v)); }
// Rotate 90 degrees counter-clockwise.
constexpr Vec2 perp(Vec2 v) { return {-v.y, v.x}; }

// Unit vector in v's direction, or `fallback` if v is (nearly) zero.
inline Vec2 normalized_or(Vec2 v, Vec2 fallback)
{
    const Scalar len = length(v);
    return len > Scalar(1e-9) ? v / len : fallback;
}

// v shortened to at most max_len (unchanged if already shorter).
inline Vec2 clamp_length(Vec2 v, Scalar max_len)
{
    const Scalar len_sq = length_sq(v);
    if (len_sq <= max_len * max_len) return v;
    return v * (max_len / sqrt(len_sq));
}

// 3D vector, used for the ball. z is height above the field.
struct Vec3 {
    Scalar x = 0;
    Scalar y = 0;
    Scalar z = 0;

    constexpr Vec3() = default;
    constexpr Vec3(Scalar x_, Scalar y_, Scalar z_) : x(x_), y(y_), z(z_) {}
    constexpr Vec3(Vec2 xy, Scalar z_) : x(xy.x), y(xy.y), z(z_) {}

    constexpr Vec2 xy() const { return {x, y}; }

    constexpr Vec3& operator+=(Vec3 o) { x += o.x; y += o.y; z += o.z; return *this; }
    constexpr Vec3& operator-=(Vec3 o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    constexpr Vec3& operator*=(Scalar s) { x *= s; y *= s; z *= s; return *this; }

    friend constexpr Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    friend constexpr Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
    friend constexpr Vec3 operator-(Vec3 a) { return {-a.x, -a.y, -a.z}; }
    friend constexpr Vec3 operator*(Vec3 a, Scalar s) { return {a.x * s, a.y * s, a.z * s}; }
    friend constexpr Vec3 operator*(Scalar s, Vec3 a) { return {a.x * s, a.y * s, a.z * s}; }
    friend constexpr Vec3 operator/(Vec3 a, Scalar s) { return {a.x / s, a.y / s, a.z / s}; }
    friend constexpr bool operator==(Vec3 a, Vec3 b) = default;
};

constexpr Scalar dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
constexpr Vec3 cross(Vec3 a, Vec3 b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
constexpr Scalar length_sq(Vec3 v) { return dot(v, v); }
inline Scalar length(Vec3 v) { return sqrt(length_sq(v)); }

} // namespace fsim
