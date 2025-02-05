#include <algorithm>
#include <memory>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

#include <NEMain.h>
#include <filesystem.h>
#include <iostream>
#include <nds.h>

#include "NECamera.h"
#include "NEPolygon.h"
#include "esm/cell.h"
#include "esm/esm.h"
#include "esm/misc.h"
#include "esm/stat.h"
#include "model.h"
#include "nds/touch.h"
#include "nf.h"
#include "nif.h"
#include "player.h"

struct SceneData {
    NE_Camera *Camera;
    std::vector<std::unique_ptr<Model>> models;
    // NE_Animation *Animation;
};

void Draw3DScene(void *arg) {
    SceneData *Scene = (SceneData *)arg;

    NE_CameraUse(Scene->Camera);

    NE_PolyFormat(31, 0, NE_LIGHT_0, NE_CULL_NONE, (NE_OtherFormatEnum)0);

    for (const auto &m : Scene->models) {
        m->draw();
    }
}

void WaitLoop(void) {
    while (1)
        swiWaitForVBlank();
}

void LoadAndSetupGraphics3D(SceneData *Scene) {
    // When using nflib for the 2D sub screen engine, banks C and H are used for
    // backgrounds and banks D and I are used for sprites. Nitro Engine only
    // uses bank E for palettes, so the only thing we need to do is to tell
    // Nitro Engine to only use banks A and B and leave C and D unused.

    NE_Init3D();
    NE_TextureSystemReset(0, 0, NE_VRAM_AB);

    Scene->Camera = NE_CameraCreate();
    // Scene->Animation = NE_AnimationCreate();

    // Assign animation to the model and start it
    // NE_ModelSetAnimation(Scene->Model, Scene->Animation);
    // NE_ModelAnimStart(Scene->Model, NE_ANIM_LOOP, floattof32(0.1));

    // Setup light
    NE_LightSet(0, NE_White, 0, -1, -1);

    // Setup background color
    NE_ClearColorSet(NE_Black, 31, 63);

    // Setup camera
    NE_CameraSet(Scene->Camera, 6, 3, -4, 0, 3, 0, 0, 1, 0);
}

void LoadAndSetupGraphics2D(void) {
    // Initialize sub 2D engine
    NF_Set2D(1, 0);

    // Initialize sprites for sub screen (it uses VRAM D and I)
    NF_InitSpriteBuffers();
    NF_InitSpriteSys(1);

    // Load assets from filesystem to RAM
    NF_LoadSpriteGfx("sprite/personaje", 1, 64, 64);
    NF_LoadSpritePal("sprite/personaje", 1);

    // Copy all frames to VRAM
    NF_VramSpriteGfx(1, 1, 0, false);
    NF_VramSpritePal(1, 1, 0);

    // Display sprite on the screen
    NF_CreateSprite(1, 0, 0, 0, 0, 0);

    // Initialize tiled backgrounds and text systems for the 2D sub engine (it
    // uses VRAM C and H)
    NF_InitTiledBgBuffers();
    NF_InitTiledBgSys(1);
    NF_InitTextSys(1);

    // Load assets from filesystem to RAM
    NF_LoadTiledBg("bg/bg3", "capa_3", 256, 256);
    NF_LoadTiledBg("bg/bg1", "capa_1", 1536, 256);
    NF_LoadTiledBg("bg/bg0", "capa_0", 2048, 256);
    NF_LoadTextFont("fnt/default", "normal", 256, 256, 0);

    // Create tiled backgrounds
    NF_CreateTiledBg(1, 3, "capa_3");
    NF_CreateTiledBg(1, 2, "capa_1");
    NF_CreateTiledBg(1, 1, "capa_0");

    // Create text layer
    NF_CreateTextLayer(1, 0, 0, "normal");
}

void render_cell(SceneData *scene, const ESMRecord &cell, ESM &esm) {
    auto it = cell.begin();
    auto end = cell.end();

    int nb_rendered = 0;
    int nb_meshes = 0;
    int nb_skipped = 0;

    for (; it != end; it++) {
        if (it->name != "FRMR")
            continue;

        // Get referenced record by name.
        it++;
        assert(it->name == "NAME");

        auto ref = esm.getRecordByName(it->data_as_string());

        // Only handle misc & stat for now.
        if (ref->name != "MISC" && ref->name != "STAT") {
            fprintf(stderr, "Missing %s\n", ref->name.str().c_str());
            continue;
        }

        auto ref_it = ref->begin();
        if (ref_it->name != "NAME")
            continue;

        // Get model name and convert it to our naming scheme.
        ref_it++;
        if (ref_it->name != "MODL")
            continue;

        char model_name[32] = {0};
        const char *raw_model_name = ref_it->data_as_string();

        for (int i = 0; raw_model_name[i]; i++)
            model_name[i] = tolower(raw_model_name[i]);

        std::string model_path = "meshes/";
        model_path += model_name;

        it++;
        if (it->name == "DATA") {
            auto data = it->data_as<CELL::DATA_FRMR>();

            fprintf(stderr, "For model %s\n", model_name);
            data.dump();
            auto nif = Nif(model_path)
                           .with_pos(data.pos_x, data.pos_y, data.pos_z)
                           .with_rot(data.rot_x, data.rot_y, data.rot_z);

            nb_meshes += nif.import(scene->models);
            nb_rendered++;
        } else
            nb_skipped++;
    }

    fprintf(stderr, "Rendered %d models and %d meshes, skipped %d.\n",
            nb_rendered, nb_meshes, nb_skipped);
}

void render_nif(SceneData &scene, float pos, float rot) {
    // Nif nif("meshes/i\\in_prison_ship.nif");
    // auto nif = Nif("meshes/b\\b_n_redguard_f_head_03.nif")
    // auto nif = Nif("meshes/w\\w_art_cleaverstfelms.nif")
    auto nif = Nif("meshes/i\\in_hlaalu_room_corner.nif")
                   // auto nif = Nif("meshes/i\\in_redoran_l_corner_01.nif")
                   .with_pos(pos, 0, 0)
                   .with_rot(0, rot, 0);
    auto nb = nif.import(scene.models);

    fprintf(stderr, "Imported %zu meshes.\n", nb);
}

int main(int argc, char *argv[]) {
    SceneData Scene;

    // Initialize nitroFS before doing anything else
    NF_Set2D(0, 0);
    NF_Set2D(1, 0);
    consoleDemoInit();
    printf("Starting nitroFS...\n");
    if (!nitroFSInit(NULL)) {
        printf("Failed to start nitroFS\n");
        printf("Press START to exit\n");

        while (1) {
            swiWaitForVBlank();
            scanKeys();
            if (keysHeld() & KEY_START)
                return -1;
        }
    }

    swiWaitForVBlank();

    // Set the root folder to the nitroFS filesystem
    NF_SetRootFolder("NITROFS");

    // Setup interrupt handlers
    irqEnable(IRQ_HBLANK);
    irqSet(IRQ_VBLANK, NE_VBLFunc);
    irqSet(IRQ_HBLANK, NE_HBLFunc);

    // Load and setup graphics
    LoadAndSetupGraphics3D(&Scene);
    LoadAndSetupGraphics2D();

    // Initialize variables to control the sprite
    int pj_x = 0;
    int pj_y = 127;
    unsigned int pj_frame = 0;
    unsigned int pj_anim_ticks = 0;
    int pj_speed = 1;

    // Initialize variables to control the backgrounds
    int bg_x[4] = {0, 0, 0};

    // Print instructions for the user
    Player p = {.Camera = Scene.Camera};

    touchPosition touch = {0};
    touchPosition refPos = {0};

    consoleDebugInit(DebugDevice_NOCASH);

    auto morrowind_esm = std::make_unique<ESM>("Morrowind.esm");

    // Imperial Prison Ship: nb 20793 / offset 0x3b480ad
    auto ship = morrowind_esm->getRecordAtOffset(0x3b480ad);
    auto tes3 = morrowind_esm->getRecordAtOffset(0);

    char s[32] = {0};

    // Caius Cosades' home: 20247 @ 0x0379f5bb
    morrowind_esm->fillROIndex();
    auto caius = morrowind_esm->getRecordAtOffset(0x0379f5bb);
    // caius->dump();
    render_cell(&Scene, *caius, *morrowind_esm);

    // render_nif(Scene, 0, 3.14);

    auto speed = 0.05;

    while (1) {
        // processKey(&p, 0);
        writeDebugInfo(&p, touch);

        NE_WaitForVBL(NE_UPDATE_ANIMATIONS);

        // At this point we are in the vertical blank period. This is where 2D
        // elements have to be updated to avoid flickering.

        // Update the scroll of the backgrounds
        for (int n = 0; n < 3; n++)
            NF_ScrollBg(1, n + 1, bg_x[n], 0);

        // Copy shadow OAM copy to the OAM of the 2D sub engine
        oamUpdate(&oamSub);

        // Start processing a new frame after the 2D elements have been updated.

        scanKeys();
        uint32_t keys = keysHeld();
        touchRead(&touch);

        if (touch.px && touch.py) {
            if (refPos.px && refPos.py) {
                int y = (refPos.px - touch.px);
                int pitch = (refPos.py - touch.py);
                NE_CameraRotateFree(Scene.Camera, pitch, y, 0);
            }
        } else if (keys & KEY_L) {
            NE_CameraRotateFree(Scene.Camera, 0, -3, 0);
        } else if (keys & KEY_R) {
            NE_CameraRotateFree(Scene.Camera, 0, 3, 0);
        }

        refPos = touch;

        if (keys & KEY_START)
            break;

        if (keys & KEY_SELECT)
            NE_SwapScreens();

        if (keys & KEY_RIGHT)
            NE_CameraMoveFree(Scene.Camera, 0, speed, 0);
        if (keys & KEY_LEFT)
            NE_CameraMoveFree(Scene.Camera, 0, -speed, 0);
        if (keys & KEY_UP)
            NE_CameraMoveFree(Scene.Camera, speed, 0, 0);
        if (keys & KEY_DOWN)
            NE_CameraMoveFree(Scene.Camera, -speed, 0, 0);
        if (keys & KEY_X)
            NE_CameraMoveFree(Scene.Camera, 0, 0, speed);
        if (keys & KEY_Y)
            NE_CameraMoveFree(Scene.Camera, 0, 0, -speed);

        if (keys & KEY_A)
            speed += 0.05;

        if (keys & KEY_B) {
            speed -= 0.05;
            if (speed < 0.05)
                speed = 0.05;
        }

        snprintf(s, 32, "speed: %f", speed);
        NF_WriteText(1, 0, 1, 4, s);

        // For the parallax effect, calculate the scroll of the second layer
        // based on the scroll of the first one.
        bg_x[1] = bg_x[0] / 2;

        // Move sprite
        pj_x += pj_speed;
        if ((pj_x < 0) || (pj_x > 191)) {
            pj_speed = -pj_speed;
            if (pj_speed > 0)
                NF_HflipSprite(1, 0, false);
            else
                NF_HflipSprite(1, 0, true);
        }
        NF_MoveSprite(1, 0, pj_x, pj_y);

        // Animate sprite
        pj_anim_ticks++;
        if (pj_anim_ticks > 5) {
            pj_anim_ticks = 0;
            pj_frame++;
            if (pj_frame > 11)
                pj_frame = 0;
            NF_SpriteFrame(1, 0, pj_frame);
        }

        // Refresh shadow OAM copy
        NF_SpriteOamSet(1);

        // Draw 3D scene
        NE_ProcessArg(Draw3DScene, &Scene);
    }

    return 0;
}
