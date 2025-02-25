#include "nif.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>

#include "fs.h"
#include "model.h"

Nif &Nif::with_pos(float x, float y, float z) {
    pos_x = x;
    pos_y = -y; // Axis Y seems to be reversed.
    pos_z = z;
    return *this;
}

Nif &Nif::with_rot(float x, float y, float z) {
    // Rotation inputs are in radians, whereas the engine expresses rotations
    // in units of 512th of a circle. Rotations also need to be reversed.
    constexpr float rotation_factor = -512.0 / (2 * M_PI);

    rot_x = x * rotation_factor;
    rot_y = y * rotation_factor;
    rot_z = z * rotation_factor;
    return *this;
}

unsigned Nif::import(std::vector<std::unique_ptr<Model>> &v) {
    unsigned nb_imported_meshes = 0;
    std::ifstream input(path);

    if (!input.is_open()) {
        fprintf(stderr, "[ERROR] Cannot open nif file %s\n", path.c_str());
        return 0;
    }

    input >> dim_x >> dim_y >> dim_z;

    std::string mesh;
    std::string texture;
    while (input >> std::quoted(mesh) >> std::quoted(texture)) {
        auto model = std::make_unique<Model>();

        // Altitude is Y in nitro-engine and Z in Morrowind. Swap the two.
        model->setPos(pos_x, pos_z, pos_y);
        model->setRot(rot_x, rot_z, rot_y);

        auto model_path = fs::model(mesh);
        auto texture_path = fs::texture(texture);

        if (model->setMesh(model_path.c_str())) {
            model->setTexture(texture_path.c_str());
            v.emplace_back(std::move(model));
            nb_imported_meshes++;
        }
    }

    return nb_imported_meshes;
}
