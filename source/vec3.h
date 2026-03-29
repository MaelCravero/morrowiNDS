#pragma once

#include <cmath>
#include <sstream>
#include <string>

/// Dimensions/scale for all axes.
struct dim3 {
    float x;
    float y;
    float z;
    dim3 operator*(float f) const { return {f * x, f * y, f * z}; }
    float average() const { return (x + y + z) / 3; }
};

/// The ESM data and engine use different coordinate systems. Specialize and
/// discriminate types using this enum as template parameter.
enum class VectorSpace {
    ESM,
    Engine,
};

/// Rotations as expressed everywhere, except when rotating models with
/// nitro-engine.
struct radian {
    float v;

    float sin() const { return std::sin(v); }
    float cos() const { return std::cos(v); }

    float operator*() const { return v; }
    radian operator-() const { return {-v}; }
};

/// Nitro-engine units for angles.
struct EngineAngle {
    float v;

    float operator*() const { return v; }
};

inline EngineAngle to_engine(radian r) {
    // Rotation inputs are in radians, whereas the engine expresses rotations in
    // units of 512th of a circle. Rotations also need to be reversed.
    constexpr float rotation_factor = -512.0 / (2 * M_PI);

    return {r.v * rotation_factor};
}

namespace {
    // ESM uses radians whereas the engine has a specific unit.
    template <VectorSpace VS> struct Unit {};
    template <> struct Unit<VectorSpace::ESM> { using T = radian; };
    template <> struct Unit<VectorSpace::Engine> { using T = EngineAngle; };
} // namespace

/// Simple rotations struct, with the unit depending on the space.template
template <VectorSpace VS> struct rot3 {
    using T = typename Unit<VS>::T;

    rot3() : x{0}, y{0}, z{0} {}
    rot3(T x, T y, T z) : x(x), y(y), z(z) {}
    rot3(float x, float y, float z) : x{x}, y{y}, z{z} {}

    rot3 operator-() const { return {-x, -y, -z}; }

    T x;
    T y;
    T z;
};

using ESMRot3 = rot3<VectorSpace::ESM>;

// This should be only needed with NE_Model functions, as manual rotations
// still use radians.
using EngineRot3 = rot3<VectorSpace::Engine>;

inline EngineRot3 to_engine(ESMRot3 v) {
    return {to_engine(v.x), to_engine(v.z), to_engine(v.y)};
}

/// Simple vector struct.
template <VectorSpace SP> struct vec3 {
    float x;
    float y;
    float z;

    inline vec3() : x(0), y(0), z(0) {}
    inline vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    inline vec3 operator+(const vec3 &other) {
        return {x + other.x, y + other.y, z + other.z};
    }

    inline vec3 operator-(const vec3 &other) {
        return {x - other.x, y - other.y, z - other.z};
    }

    inline vec3 operator*(float f) { return {f * x, f * y, f * z}; }
    inline vec3 operator/(float f) { return {x / f, y / f, z / f}; }

    /// Dot product.
    inline float operator*(vec3 other) {
        return x * other.x + y * other.y + z * other.z;
    }

    inline vec3 cross_product(vec3 other) {
        return {
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x,
        };
    }

    inline float norm() { return std::sqrt(x * x + y * y + z * z); }

    // This could use stronger typing.
    inline vec3 normalize() {
        auto n = norm();
        return {x / n, y / n, z / n};
    }

    inline float distance_to(const vec3 &other) {
        return std::sqrt((x - other.x) * (x - other.x) +
                         (y - other.y) * (y - other.y) +
                         (z - other.z) * (z - other.z));
    }

    inline vec3 operator*(float m[3][3]) {
        return {
            m[0][0] * x + m[0][1] * y + m[0][2] * z,
            m[1][0] * x + m[1][1] * y + m[1][2] * z,
            m[2][0] * x + m[2][1] * y + m[2][2] * z,
        };
    }

    inline vec3 rotate_around_origin(const ESMRot3 &rot) {
        // Rotations must be inverted, and y and z need to be swapped.
        radian a = -rot.x;
        radian b = -rot.z;
        radian c = -rot.y;

        float Rx[3][3] = {
            {1, 0, 0},
            {0, a.cos(), -a.sin()},
            {0, a.sin(), a.cos()},
        };

        float Ry[3][3] = {
            {b.cos(), 0, b.sin()},
            {0, 1, 0},
            {-b.sin(), 0, b.cos()},
        };

        float Rz[3][3] = {
            {c.cos(), -c.sin(), 0},
            {c.sin(), c.cos(), 0},
            {0, 0, 1},
        };
        return *this * Rz * Ry * Rx;
    }

    inline std::string to_string() {
        std::stringstream ss;
        ss << '{' << x << ';' << y << ';' << z << '}';
        return ss.str();
    }
};

using ESMVec3 = vec3<VectorSpace::ESM>;
using EngineVec3 = vec3<VectorSpace::Engine>;

// Imported models seem to be 20% of the size they should be. Rendering
// them bigger renders them poorly, so just scale down the world for
// now.
constexpr static float model_scale = 0.5;
constexpr static float coord_ratio = 20.0 / model_scale;

inline EngineVec3 to_engine(ESMVec3 v) {
    return {v.x / coord_ratio, v.z / coord_ratio, -v.y / coord_ratio};
}
