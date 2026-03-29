#include "nif.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>

#include "fs.h"
#include "model.h"
#include "scene.h"

namespace {
    std::optional<std::ifstream> open_nif(std::filesystem::path path) {
        std::ifstream input(path);

        if (!input.is_open()) {
            fprintf(stderr, "[ERROR] Cannot open nif file %s\n", path.c_str());
            return std::nullopt;
        }
        return input;
    }

}; // namespace

unsigned Nif::import(Scene &scene, const std::string *name) {
    unsigned nb_imported_meshes = 0;

    auto input = open_nif(path);
    if (!input.has_value())
        return 0;

    *input >> dim.x >> dim.y >> dim.z;

    auto bb = std::make_shared<BoundingBox>(to_engine(pos), rot, dim);

    scene.bounding_boxes.push_back(bb);

    if (name) {
        scene.interactables.push_back({bb, *name});
    }

    std::string mesh;
    std::string texture;
    while (*input >> std::quoted(mesh) >> std::quoted(texture)) {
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

void Nif::load_dim() {
    auto input = open_nif(path);
    if (!input.has_value())
        return;

    *input >> dim.x >> dim.y >> dim.z;
}
