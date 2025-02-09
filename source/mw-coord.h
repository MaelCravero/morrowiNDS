#pragma once

#include "vec3.h"
struct MWCoord {
    explicit MWCoord(float pos_x, float pos_y, float pos_z)
        : x(pos_x / coord_ratio), y(pos_z / coord_ratio),
          z(-pos_y / coord_ratio) {}

    float x;
    float y;
    float z;

    inline vec3 to_vec() const { return {x, y, z}; }

    constexpr static float model_scale = 0.5;
    constexpr static float coord_ratio = 20.0 / model_scale;
};
