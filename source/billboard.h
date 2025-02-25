#pragma once

#include <NEMain.h>
#include <NEPolygon.h>
#include <NETexture.h>
#include <string>

#include "mw-coord.h"
#include "vec3.h"

/// 2D images in the 3D space, always facing the camera.
struct BillBoard {
    BillBoard(std::string texture_path, vec3 pos, float size);
    void draw(vec3 right, vec3 up);

    NE_Material *material;
    MWCoord center_pos;
    float size;
};
