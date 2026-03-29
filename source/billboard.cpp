#include "billboard.h"

// TODO resize billboards to be the same size as the mesh they replace.
BillBoard::BillBoard(std::string texture_path, EngineVec3 pos, dim3 dim)
    : material(NE_MaterialCreate()), center_pos(pos), size(dim.average()),
      color() {
    // Pos is the bottom center of the asset. Set correct center.
    // center_pos.y += dim.y / 2;

    if (NE_MaterialTexLoadGRF(material, nullptr,
                              (NE_TextureFlags)(NE_TEXGEN_TEXCOORD |
                                                NE_TEXTURE_COLOR0_TRANSPARENT),
                              texture_path.c_str()) == 0)
        fprintf(stderr, "\n[ERROR] Could not load icon: %s\n",
                texture_path.c_str());
}

BillBoard::BillBoard(uint32_t color, EngineVec3 pos, float size)
    : material(NE_MaterialCreate()), center_pos(pos), size(size), color(color) {
    // Pos is the bottom center of the asset. Set correct center.
    // center_pos.y += size / 2;
}

void BillBoard::draw(EngineVec3 right, EngineVec3 up) {
    // http://www.opengl-tutorial.org/intermediate-tutorials/billboards-particles/billboards/

    // TODO handle rotations? on one axis should be ok
    // Or keep it simble?
    // Arbitrary wheter to use dim.x or dim.z for width.
    vec3 tl = center_pos + right * -0.5 * size + up * 0.5 * size;
    vec3 tr = center_pos + right * 0.5 * size + up * 0.5 * size;
    vec3 br = center_pos + right * 0.5 * size + up * -0.5 * size;
    vec3 bl = center_pos + right * -0.5 * size + up * -0.5 * size;

    NE_MaterialUse(material);

    // Draw billboard
    NE_PolyBegin(GL_QUAD);
    if (color)
        NE_PolyColor(color);

    if (!color)
        NE_PolyTexCoord(32, 0);

    NE_PolyVertex(tl.x, tl.y, tl.z);

    if (!color)
        NE_PolyTexCoord(0, 0);
    NE_PolyVertex(tr.x, tr.y, tr.z);

    if (!color)
        NE_PolyTexCoord(0, 32);
    NE_PolyVertex(br.x, br.y, br.z);

    if (!color)
        NE_PolyTexCoord(32, 32);
    NE_PolyVertex(bl.x, bl.y, bl.z);
    NE_PolyEnd();

    NE_MaterialUse(nullptr);
}
