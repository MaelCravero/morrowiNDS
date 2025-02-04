#pragma once

#include <NEMain.h>

struct Texture {
    Texture(const char *path, int size_x, int size_y);
    ~Texture();

    NE_Material *material;
};
