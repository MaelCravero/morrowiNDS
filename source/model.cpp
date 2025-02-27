#include "model.h"
#include "NETexture.h"

#include <NEMain.h>
#include <NEModel.h>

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

void Model::setPos(EngineVec3 p) {
    pos = p;
    NE_ModelSetCoord(model, p.x, p.y, p.z);
}
void Model::setRot(EngineRot3 r) {
    rot = r;
    NE_ModelSetRot(model, *r.x, *r.y, *r.z);
}
