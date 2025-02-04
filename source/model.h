#pragma once

#include <memory>
#include <optional>

#include <NEMain.h>

#include "texture.h"

struct Model {
    Model();
    ~Model();

    void setMesh(const char *path);
    void setTexture(const char *path, int size_x, int size_y);
    void draw() const;

    void setPos(float x, float y, float z);
    void setRot(float x, float y, float z);

    float scale = 10.0;
    NE_Model *model;
    std::unique_ptr<Texture> t;
};
