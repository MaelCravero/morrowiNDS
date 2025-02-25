#pragma once

#include <memory>
#include <vector>

#include "NECamera.h"
#include "NEMain.h"
#include "billboard.h"
#include "esm/esm.h"
#include "model.h"
#include "nif.h"
#include "player.h"

struct Scene {
    Scene();

    Scene &load_cell(ESM &esm, const ESMRecord &cell);
    Scene &load_nif(Nif &nif);

    void draw() const;

    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Model>> models;
    std::vector<std::unique_ptr<BillBoard>> billboards;

    struct Interactable {
        vec3 pos;
        vec3 dims;
        std::string name;
    };

    std::vector<Interactable> interactables;
};
