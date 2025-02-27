#include "bounding-box.h"

#define POINT(X, Y, Z)                                                         \
    EngineVec3{0 X dims.x / 2, 0 Y dims.y / 2, 0 Z dims.z / 2}                 \
            .rotate_around_origin(rot) +                                       \
        center_pos

BoundingBox::BoundingBox(EngineVec3 pos, ESMRot3 rot, dim3 dims)
    : center_pos(pos), rot(rot), dims(dims * model_scale) {
    compute_box();
}

void BoundingBox::compute_box() {
    fbl = POINT(-, -, -);
    fbr = POINT(-, -, +);
    ftl = POINT(-, +, -);
    ftr = POINT(-, +, +);
    bbl = POINT(+, -, -);
    bbr = POINT(+, -, +);
    btl = POINT(+, +, -);
    btr = POINT(+, +, +);

    // Axis vectors
    dx = (bbl - fbl).normalize();
    dy = (ftl - fbl).normalize();
    dz = (fbr - fbl).normalize();

    // Normal vectors to faces
    nx = dy.cross_product(dz).normalize();
    ny = dx.cross_product(dz).normalize();
    nz = dy.cross_product(dx).normalize();
}

void BoundingBox::draw() const {
    std::array<EngineVec3, 4> forward = {fbl, fbr, ftr, ftl};
    std::array<EngineVec3, 4> backward = {bbl, bbr, btr, btl};

    std::array<EngineVec3, 4> top = {ftl, ftr, btr, btl};
    std::array<EngineVec3, 4> bottom = {fbl, fbr, bbr, bbl};

    std::array<EngineVec3, 4> left = {fbl, ftl, btl, bbl};
    std::array<EngineVec3, 4> right = {fbr, ftr, btr, bbr};

    for (auto &face : {forward, backward, top, bottom, left, right}) {
        NE_PolyBegin(GL_QUAD);
        NE_PolyColor(NE_Green);

        for (auto &v : face)
            NE_PolyVertex(v.x, v.y, v.z);

        NE_PolyEnd();
    }
}

bool BoundingBox::contains(EngineVec3 point) const {
    // FIXME does not handle rotations well.
    // Convert point to local coordinates.
    EngineVec3 p = (point - center_pos);
    p = p.rotate_around_origin(-rot);

    // Leave some margin, use slightly bigger boxes.
    auto half_x = dims.x / 1.75;
    auto half_y = dims.y / 1.75;
    auto half_z = dims.z / 1.75;

    return (std::abs(p * nx) <= half_x) && (std::abs(p * ny) <= half_y) &&
           (std::abs(p * nz) <= half_z);
}
