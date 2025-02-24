#pragma once

#include <memory>
#include <optional>

#include <NEMain.h>

struct Model {
    Model();
    ~Model();

    bool setMesh(const char *path);
    void setTexture(const char *path);
    void draw() const;

    void setPos(float x, float y, float z);
    void setRot(float x, float y, float z);

    static float model_scale;
    static float coord_ratio;

    NE_Model *model;
    NE_Material *material;
};
