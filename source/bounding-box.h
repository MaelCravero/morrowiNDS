#pragma once

#include <NEMain.h>
#include <NEPolygon.h>
#include <NETexture.h>
#include <array>
#include <string>

#include "model.h"
#include "vec3.h"

/// Bounding boxes used for detecting collisions and interactions.
struct BoundingBox {
    BoundingBox(EngineVec3 pos, ESMRot3 rot, dim3 dims);

    /// Compute coordinates of the box's corners based on its center, rotation
    /// and dimensions.
    void compute_box();
    void draw() const;

    bool contains(EngineVec3 point) const;

    EngineVec3 center_pos;
    ESMRot3 rot;
    dim3 dims;

  private:
    // x, y, z: forward/backward, up/down, left/right

    // Box corners.
    EngineVec3 fbl;
    EngineVec3 fbr;
    EngineVec3 ftl;
    EngineVec3 ftr;
    EngineVec3 bbl;
    EngineVec3 bbr;
    EngineVec3 btl;
    EngineVec3 btr;

    // Box axes.
    EngineVec3 dx;
    EngineVec3 dy;
    EngineVec3 dz;

    // Face normals.
    EngineVec3 nx;
    EngineVec3 ny;
    EngineVec3 nz;
};
