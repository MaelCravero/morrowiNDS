#pragma once

#include <functional>
#include <memory>
#include <vector>

#include "NECamera.h"
#include "NEMain.h"
#include "billboard.h"
#include "bounding-box.h"
#include "esm/esm.h"
#include "model.h"
#include "nif.h"
#include "player.h"

struct Scene {
    Scene();

    using load_filter = std::function<bool(const std::string &)>;

    Scene &load_cell(ESM &esm, const ESMRecord &cell,
                     std::optional<load_filter> filter = std::nullopt);
    Scene &load_nif(Nif &nif);

    void check_interactables() const;
    void draw() const;

    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Model>> models;
    std::vector<std::unique_ptr<BillBoard>> billboards;
    std::vector<std::unique_ptr<BoundingBox>> bounding_boxes;

    struct Interactable {
        EngineVec3 pos;
        dim3 dims;
        std::string name;
    };

    std::vector<Interactable> interactables;

    bool show_bounding_boxes = false;
};
