#include "bounding-box.h"

#define POINT(X, Y, Z)                                                         \
    EngineVec3{0 X dims.x / 2, 0 Y dims.y / 2, 0 Z dims.z / 2}                 \
                .rotate_around_origin(rot) *                                   \
            model_scale +                                                      \
        center_pos

BoundingBox::BoundingBox(EngineVec3 pos, ESMRot3 rot, dim3 dims)
    : center_pos(pos), rot(rot), dims(dims) {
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
