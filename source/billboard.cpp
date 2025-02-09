#include "billboard.h"

// TODO resize billboards to be the same size as the mesh they replace.
BillBoard::BillBoard(std::string texture_path, float pos_x, float pos_y,
                     float pos_z, float size)
    : material(NE_MaterialCreate()), center_pos(pos_x, pos_y, pos_z),
      size(size) {
    // Pos is the bottom center of the asset. Set correct center.
    center_pos.y += size / 2;

    if (NE_MaterialTexLoadFAT(material, NE_A1RGB5, 32, 32,
                              (NE_TextureFlags)(NE_TEXGEN_TEXCOORD |
                                                NE_TEXTURE_COLOR0_TRANSPARENT),
                              texture_path.c_str()) == 0)
        fprintf(stderr, "[ERROR] Could not load icon: %s\n",
                texture_path.c_str());
}

void BillBoard::draw(vec3 right, vec3 up) {
    // http://www.opengl-tutorial.org/intermediate-tutorials/billboards-particles/billboards/

    auto center = center_pos.to_vec();
    vec3 tl = center + right * -0.5 * size + up * 0.5 * size;
    vec3 tr = center + right * 0.5 * size + up * 0.5 * size;
    vec3 br = center + right * 0.5 * size + up * -0.5 * size;
    vec3 bl = center + right * -0.5 * size + up * -0.5 * size;

    NE_MaterialUse(material);

    // Draw billboard
    NE_PolyBegin(GL_QUAD);
    NE_PolyTexCoord(32, 0);
    NE_PolyVertex(tl.x, tl.y, tl.z);

    NE_PolyTexCoord(0, 0);
    NE_PolyVertex(tr.x, tr.y, tr.z);

    NE_PolyTexCoord(0, 32);
    NE_PolyVertex(br.x, br.y, br.z);

    NE_PolyTexCoord(32, 32);
    NE_PolyVertex(bl.x, bl.y, bl.z);
    NE_PolyEnd();

    NE_MaterialUse(nullptr);
}
