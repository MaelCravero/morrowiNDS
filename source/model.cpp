#include "model.h"
#include "NETexture.h"

#include <NEMain.h>
#include <NEModel.h>

float Model::model_scale = 0.5;

// Imported models seem to be 20% of the size they should be. Rendering
// them bigger renders them poorly, so just scale down the world for
// now.
float Model::coord_ratio = 20.0 / model_scale;

Model::Model() : model(NE_ModelCreate(NE_Static)), material(nullptr) {
    NE_ModelScale(model, model_scale, model_scale, model_scale);
}
Model::~Model() {
    NE_ModelDelete(model);
    if (material)
        NE_MaterialDelete(material);
}

bool Model::setMesh(const char *path) {
    if (NE_ModelLoadStaticMeshFAT(model, path) == 0) {
        fprintf(stderr, "[ERROR] could not load mesh %s\n", path);
        return false;
    }

    return true;
}

void Model::setTexture(const char *path, int size_x, int size_y) {
    // t = std::make_unique<Texture>(path, size_x, size_y);
    // NE_ModelSetMaterial(model, t->material);
    material = NE_MaterialCreate();
    // NE_MaterialSetProperties(material, 0, 0, 0, 0, false, false);
    if (NE_MaterialTexLoadFAT(material, NE_A1RGB5, size_x, size_y,
                              // NE_TEXGEN_TEXCOORD, path) == 0) {
                              NE_TEXGEN_TEXCOORD, path) == 0) {
        fprintf(stderr, "[ERROR] Could not load texture %s\n", path);
    }
    fprintf(stderr, "Free mem for textures: %d\n", NE_TextureFreeMemPercent());
    NE_ModelSetMaterial(model, material);
}

void Model::draw() const { NE_ModelDraw(model); }

void Model::setPos(float x, float y, float z) {
    NE_ModelSetCoord(model, x / coord_ratio, y / coord_ratio, z / coord_ratio);
}
void Model::setRot(float x, float y, float z) {
    NE_ModelSetRot(model, x, y, z);
}
