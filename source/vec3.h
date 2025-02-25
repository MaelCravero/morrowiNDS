#pragma once

#include <cmath>

// Simple vector struct.
struct vec3 {
    float x;
    float y;
    float z;

    inline vec3() : x(0), y(0), z(0) {}
    inline vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    inline vec3 operator+(const vec3 &other) {
        return {x + other.x, y + other.y, z + other.z};
    }

    inline vec3 operator*(float f) { return {f * x, f * y, f * z}; }

    inline float distance_to(const vec3 &other) {
        return std::sqrt((x - other.x) * (x - other.x) +
                         (y - other.y) * (y - other.y) +
                         (z - other.z) * (z - other.z));
    }
};
