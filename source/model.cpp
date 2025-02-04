#include "model.h"

#include <NEMain.h>
#include <NEModel.h>

Model::Model() : model(NE_ModelCreate(NE_Static)) {
    NE_ModelScale(model, scale, scale, scale);
}
Model::~Model() { NE_ModelDelete(model); }

void Model::setMesh(const char *path) {
    if (NE_ModelLoadStaticMeshFAT(model, path) == 0) {
        fprintf(stderr, "[ERROR] could not load mesh %s\n", path);
    }
}

void Model::setTexture(const char *path, int size_x, int size_y) {
    t = std::make_unique<Texture>(path, size_x, size_y);
    NE_ModelSetMaterial(model, t->material);
}

void Model::draw() const { NE_ModelDraw(model); }

void Model::setPos(float x, float y, float z) {
    NE_ModelSetCoord(model, x, y, z);
}
void Model::setRot(float x, float y, float z) {
    NE_ModelSetRot(model, x, y, z);
}
