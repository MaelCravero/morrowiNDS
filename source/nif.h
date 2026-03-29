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

    unsigned import(Scene &scene, const std::string *name = nullptr);
    void load_dim();

    ESMVec3 pos;
    ESMRot3 rot;
    // Bounding box dimensions.
    dim3 dim;
};
