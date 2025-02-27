#pragma once

#include <memory>
#include <string>
#include <vector>

#include "model.h"
#include "vec3.h"

struct Scene;

struct Nif {
    Nif(std::string path) : path(path) {}

    inline Nif &with_pos(ESMVec3 p) {
        pos = p;
        return *this;
    }
    inline Nif &with_rot(ESMRot3 r) {
        rot = r;
        return *this;
    }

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

    unsigned import(Scene &scene, const std::string *name = nullptr);

    ESMVec3 pos;
    ESMRot3 rot;
};
