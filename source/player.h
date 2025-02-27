#pragma once

#include "nds/touch.h"
#include "vec3.h"
#include <NEMain.h>
#include <stdint.h>

struct Player {
    Player(float pos_x, float pos_y, float pos_z);
    ~Player();

    void use_camera() const;

    inline EngineVec3 camera_up() const {
        return {
            f32tofloat(cam->matrix.m[1]),
            f32tofloat(cam->matrix.m[5]),
            f32tofloat(cam->matrix.m[9]),
        };
    }

    inline EngineVec3 camera_right() const {
        return {
            f32tofloat(cam->matrix.m[0]),
            f32tofloat(cam->matrix.m[4]),
            f32tofloat(cam->matrix.m[8]),
        };
    }

    inline EngineVec3 camera_from() const {
        return {
            f32tofloat(cam->from[0]),
            f32tofloat(cam->from[1]),
            f32tofloat(cam->from[2]),
        };
    }

    inline EngineVec3 camera_to() const {
        return {
            f32tofloat(cam->to[0]),
            f32tofloat(cam->to[1]),
            f32tofloat(cam->to[2]),
        };
    }

    NE_Camera *cam;
};
