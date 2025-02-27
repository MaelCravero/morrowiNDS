#include "nif.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>

#include "fs.h"
#include "model.h"
#include "scene.h"

unsigned Nif::import(Scene &scene, const std::string *name) {
    unsigned nb_imported_meshes = 0;
    std::ifstream input(path);

    if (!input.is_open()) {
        fprintf(stderr, "[ERROR] Cannot open nif file %s\n", path.c_str());
        return 0;
    }

    input >> dim_x >> dim_y >> dim_z;

    auto bb = std::make_shared<BoundingBox>(to_engine(pos), rot,
                                            dim3{dim_x, dim_z, dim_y});

    scene.bounding_boxes.push_back(bb);

    if (name) {
        scene.interactables.push_back({bb, *name});
    }

    std::string mesh;
    std::string texture;
    while (input >> std::quoted(mesh) >> std::quoted(texture)) {
        auto model = std::make_unique<Model>();

        model->setPos(to_engine(pos));
        model->setRot(to_engine(rot));

        auto model_path = fs::model(mesh);
        auto texture_path = fs::texture(texture);

        if (model->setMesh(model_path.c_str())) {
            model->setTexture(texture_path.c_str());
            scene.models.emplace_back(std::move(model));
            nb_imported_meshes++;
        }
    }

    return nb_imported_meshes;
}
