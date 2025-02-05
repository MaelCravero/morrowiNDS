#include "nif.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>

#include "model.h"

Nif &Nif::with_pos(float x, float y, float z) {
    pos_x = x;
    pos_y = -y;
    pos_z = z;
    return *this;
}

Nif &Nif::with_rot(float x, float y, float z) {
    // Rotation inputs are in radians, whereas the engine expresses rotations
    // in units of 512th of a circle.
    constexpr float rotation_factor = 512.0 / (2 * M_PI);

    rot_x = -x * rotation_factor;
    rot_y = -y * rotation_factor;
    rot_z = -z * rotation_factor;
    return *this;
}

unsigned Nif::import(std::vector<std::unique_ptr<Model>> &v) const {
    unsigned nb_imported_meshes = 0;
    fprintf(stderr, "From file %s\n", path.c_str());
    std::ifstream input(path);
    // assert(input.is_open());
    auto meshes_dir = std::filesystem::path("meshes");
    auto textures_dir = std::filesystem::path("textures");

    std::string mesh;
    std::string texture;
    unsigned size_x, size_y;
    while (input >> std::quoted(mesh) >> std::quoted(texture) >> size_x >>
           size_y) {
        auto model = std::make_unique<Model>();

        // Altitude is Y in nitro-engine and Z in Morrowind. Swap the two.
        model->setPos(pos_x, pos_z, pos_y);
        model->setRot(rot_x, rot_z, rot_y);

        auto path = meshes_dir / std::filesystem::path(mesh);
        fprintf(stderr, "Importing %s\n", path.c_str());
        if (model->setMesh(path.c_str())) {
            path = textures_dir / std::filesystem::path(texture);
            fprintf(stderr, "Using texture %s\n", path.c_str());
            model->setTexture(path.c_str(), size_x, size_y);
            // model->setTexture("convert.img.bin", 256, 128);
            v.emplace_back(std::move(model));
            nb_imported_meshes++;
        }
    }

    return nb_imported_meshes;
}
