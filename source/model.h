#pragma once

#include "vec3.h"
#include <memory>
#include <optional>

#include <NEMain.h>

struct Model {
    Model();
    ~Model();

    bool setMesh(const char *path);
    void setTexture(const char *path);
    void draw() const;
    void draw_box() const;

    void setPos(EngineVec3 p);
    void setRot(EngineRot3 r);

    EngineVec3 pos;
    EngineRot3 rot;

    NE_Model *model;
    NE_Material *material;
};
