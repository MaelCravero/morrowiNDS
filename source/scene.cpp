#include "scene.h"

#include "NECamera.h"

#include "esm/cell.h"
#include "fs.h"
#include "nf.h"

Scene::Scene()
    : player(std::make_unique<Player>(0, 0, 0)), models(), billboards() {}

Scene &Scene::load_cell(ESM &esm, const ESMRecord &cell) {
    auto it = cell.begin();
    auto end = cell.end();

    int nb_rendered = 0;
    int nb_meshes = 0;
    int nb_skipped = 0;
    int nb_billboards = 0;

    for (; it != end; it++) {
        if (it->name != "FRMR")
            continue;

        // Get referenced record by name.
        it++;
        assert(it->name == "NAME");

        auto ref = esm.getRecordByName(it->data_as_string());

        auto ref_it = ref->begin();
        auto ref_end = ref->end();
        if (ref_it->name != "NAME")
            continue;

        // Get model name and convert it to our naming scheme.
        ref_it++;
        if (ref_it->name != "MODL")
            continue;

        char model_name[32] = {0};
        const char *asset_name = ref_it->data_as_string();

        // If this object has an icon, we want to render it as a billboard.
        bool billboard = false;
        while (!billboard && ref_it != ref_end) {
            if (ref_it->name == "ITEX") {
                asset_name = ref_it->data_as_string();
                billboard = true;
            } else
                ref_it++;
        }

        fprintf(stderr, "Processing model %s...", asset_name);

        for (int i = 0; asset_name[i]; i++) {
            if (billboard && asset_name[i] == '.') {
                model_name[i] = 0;
                break;
            }
            model_name[i] = tolower(asset_name[i]);
        }

        auto copy = it;
        while (it->name != "DATA") {
            if (it->name == "FRMR") {
                fprintf(stderr, "\n[ERROR] Could not find reference data!\n");
                it.offset = copy.offset;
                continue;
            }
            copy.offset = it.offset;
            it++;
        }

        auto data = it->data_as<CELL::DATA_FRMR>();

        if (billboard) {
            std::string icon(model_name);
            icon += "_png.grf";

            billboards.push_back(std::make_unique<BillBoard>(
                fs::icon(icon), data.pos_x, data.pos_y, data.pos_z, 0.5));
            fprintf(stderr, " rendered as billboard.\n");
            nb_billboards++;
            continue;
        }

        auto nif_path = fs::files_dir / model_name;

        auto nif = Nif(nif_path)
                       .with_pos(data.pos_x, data.pos_y, data.pos_z)
                       .with_rot(data.rot_x, data.rot_y, data.rot_z);

        auto imported = nif.import(models);
        if (imported == 0) {
            nb_skipped++;
            fprintf(stderr, " skipped.\n");
        } else {
            nb_meshes += imported;
            nb_rendered++;
            fprintf(stderr, " rendered (%d meshes).\n", imported);
        }
    }

    fprintf(stderr,
            "Rendered %d billboards, %d models (%d meshes), skipped %d.\n",
            nb_billboards, nb_rendered, nb_meshes, nb_skipped);

    fprintf(stderr, "%d percent of texture RAM remaining.\n",
            NE_TextureFreeMemPercent());

    return *this;
}

Scene &Scene::load_nif(const Nif &nif) {
    auto nb = nif.import(models);
    fprintf(stderr, "Imported %zu meshes.\n", nb);

    return *this;
}

void Scene::draw() const {
    player->use_camera();

    NE_PolyFormat(31, 0, NE_LIGHT_0, NE_CULL_NONE, NE_FOG_ENABLE);

    for (const auto &m : models) {
        m->draw();
    }

    auto cam_up = player->camera_up();
    auto cam_right = player->camera_right();

    for (const auto &b : billboards) {
        b->draw(cam_right, cam_up);
    }

    char s[32] = {0};
    snprintf(s, 32, "Polygons: %d    ", NE_GetPolygonCount());
    nf::write_text(1, s);
}
