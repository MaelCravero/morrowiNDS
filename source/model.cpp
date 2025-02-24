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

void Model::setTexture(const char *path) {
    material = NE_MaterialCreate();
    if (NE_MaterialTexLoadGRF(
            material, nullptr,
            (NE_TextureFlags)(NE_TEXTURE_WRAP_S | NE_TEXTURE_WRAP_T),
            path) == 0) {
        fprintf(stderr, "[ERROR] Could not load texture %s\n", path);
    }
    NE_ModelSetMaterial(model, material);
}

void Model::draw() const { NE_ModelDraw(model); }

void Model::setPos(float x, float y, float z) {
    NE_ModelSetCoord(model, x / coord_ratio, y / coord_ratio, z / coord_ratio);
}
void Model::setRot(float x, float y, float z) {
    NE_ModelSetRot(model, x, y, z);
}
