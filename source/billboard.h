#pragma once

#include <NEMain.h>
#include <NEPolygon.h>
#include <NETexture.h>
#include <string>

#include "vec3.h"

/// 2D images in the 3D space, always facing the camera.
struct BillBoard {
    BillBoard(std::string texture_path, EngineVec3 pos, float size);
    BillBoard(uint32_t color, EngineVec3 pos, float size);
    void draw(EngineVec3 right, EngineVec3 up);

    NE_Material *material;
    EngineVec3 center_pos;
    float size;
    uint32_t color;
};
