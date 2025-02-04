#include "texture.h"
#include "NEPolygon.h"

#include <NETexture.h>

Texture::Texture(const char *path, int size_x, int size_y)
    : material(NE_MaterialCreate()) {
    if (NE_MaterialTexLoadFAT(material, NE_A1RGB5, size_x, size_y,
                              NE_TEXGEN_TEXCOORD, path) == 0) {
        fprintf(stderr, "[ERROR] Could not load texture %s\n", path);
    }
}

Texture::~Texture() { NE_MaterialDelete(material); }
