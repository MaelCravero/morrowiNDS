#pragma once

#include <memory>
#include <string>
#include <vector>

#include "model.h"
#include "vec3.h"

struct Nif {
    Nif(std::string path) : path(path) {}

    Nif &with_pos(float x, float y, float z);
    Nif &with_rot(float x, float y, float z);

    inline Nif &with_pos(vec3 v) { return with_pos(v.x, v.y, v.z); };
    inline Nif &with_rot(vec3 v) { return with_rot(v.x, v.y, v.z); };

    std::string path;

    float pos_x = 0;
    float pos_y = 0;
    float pos_z = 0;

    float rot_x = 0;
    float rot_y = 0;
    float rot_z = 0;

    // Bounding box dimensions.
    float dim_x = 0;
    float dim_y = 0;
    float dim_z = 0;

    unsigned import(std::vector<std::unique_ptr<Model>> &v);
};
