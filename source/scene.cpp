#include "scene.h"

#include "NECamera.h"

#include "billboard.h"
#include "bounding-box.h"
#include "esm/cell.h"
#include "fs.h"
#include "nf.h"
#include "vec3.h"
#include <cmath>
#include <optional>

Scene::Scene()
    : player(std::make_unique<Player>(0, 0, 0)), models(), billboards(),
      interactables() {}

Scene &Scene::load_cell(ESM &esm, const ESMRecord &r,
                        std::optional<load_filter> filter) {
    CELL cell(r);
    fprintf(stderr, "Cell: %s\n", cell.get_id()->c_str());

    int nb_rendered = 0;
    int nb_meshes = 0;
    int nb_skipped = 0;
    int nb_billboards = 0;

    for (auto ref : cell.persistent_refs) {
        fprintf(stderr, "Ignoring persistent ref %s\n", ref.id.c_str());
    }

    for (auto ref : cell.moved_refs) {
        // TODO
        (void)ref;
    }

    for (auto ref : cell.temp_refs) {
        fprintf(stderr, "Processing temp ref %s...", ref.id.c_str());

        if (filter.has_value() && !filter.value()(ref.id)) {
            fprintf(stderr, " filtered out.\n");
            continue;
        }

        auto record = esm.getRecordByName(ref.id);
        auto object = record->parse();

        if (!object) {
            fprintf(stderr, " could not parse record.\n");
            continue;
        }

#if 0
        if (object->get_icon()) {
            auto icon = fs::icon(*object->get_icon());

            assert(object->get_model());
            assert(object->get_name());

            auto nif = Nif(fs::nif(*object->get_model()))
                           .with_pos(ref.ref_position->pos);

            nif.load_dim();

            // Get dimension or fallback to a default size.
            auto dim = nif.dim.x > 0 ? nif.dim : dim3{1, 1, 1};

            billboards.push_back(std::make_unique<BillBoard>(
                icon, to_engine(ref.ref_position->pos), dim));

            fprintf(stderr, " rendered as billboard.\n");
            nb_billboards++;

            continue;
        }
#endif

        if (object->get_model()) {
            auto nif = Nif(fs::nif(*object->get_model()))
                           .with_pos(ref.ref_position->pos)
                           .with_rot(ref.ref_position->rot);

            auto imported = nif.import(*this, object->get_name());
            if (imported == 0) {
                nb_skipped++;
                fprintf(stderr, " no meshes, skipped.\n");
            } else {
                nb_meshes += imported;
                nb_rendered++;
                fprintf(stderr, " rendered (%d meshes).\n", imported);
            }

            continue;
        }

        fprintf(stderr, " unsupported.\n");
    }

    fprintf(stderr,
            "Rendered %d billboards, %d models (%d meshes), skipped %d.\n",
            nb_billboards, nb_rendered, nb_meshes, nb_skipped);

    fprintf(stderr, "%zu interactables.\n", interactables.size());

    fprintf(stderr, "%d percent of texture RAM remaining.\n",
            NE_TextureFreeMemPercent());

    return *this;
}

Scene &Scene::load_nif(Nif &nif, const std::string *s) {
    auto nb = nif.import(*this, s);
    fprintf(stderr, "Imported %zu meshes.\n", nb);

    return *this;
}

std::optional<EngineVec3> Scene::check_interactables() const {
    // We want to check if the player is looking at an interactable.
    // Check for a specific distance along the camera vector for intersections
    // with the vector.

    auto cam_pos = player->camera_from();
    auto cam = (player->camera_to() - player->camera_from()).normalize();

    printf("\x1b[0;0H\n\t                                   ");

    for (float distance = 0.5; distance < 1.5; distance += 0.1) {
        for (auto &i : interactables) {
            if (i.bb->center_pos.distance_to(cam_pos) > 5)
                continue;

            auto p = cam_pos + cam * distance;

            if (i.bb->contains(p)) {
                // Found!
                printf("\x1b[0;0H\n\t%s", i.name.c_str());
                return p;
            }
        }
    }

    return std::nullopt;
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

    // static float distance = 0.5;
#if 0
    auto pos = check_interactables();
    if (pos.has_value()) {
        // fprintf(stderr, "drawing at %s\n", pos->to_string().c_str());
        BillBoard(NE_Blue, *pos, 0.1).draw(cam_right, cam_up);
    }
#endif

    // distance = distance == 1.5 ? 0.5 : distance + 0.1;

    // BillBoard(NE_Red, player->camera_to(), 0.1).draw(cam_right, cam_up);

    if (show_bounding_boxes) {
        NE_PolyFormat(0, 0, NE_LIGHT_0, NE_CULL_NONE, NE_FOG_ENABLE);
        for (const auto &bb : bounding_boxes)
            bb->draw();
    }

    char s[32] = {0};
    snprintf(s, 32, "Polygons: %d    ", NE_GetPolygonCount());
    nf::write_text(1, s);
}
