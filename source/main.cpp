#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <memory>
#include <vector>

#include <NEMain.h>
#include <filesystem.h>
#include <iostream>
#include <nds.h>

#include "NECamera.h"
#include "NEGeneral.h"
#include "NEPolygon.h"
#include "billboard.h"
#include "esm/cell.h"
#include "esm/esm.h"
#include "esm/misc.h"
#include "esm/stat.h"
#include "fs.h"
#include "model.h"
#include "nds/touch.h"
#include "nf.h"
#include "nif.h"
#include "player.h"
#include "scene.h"

void Draw3DScene(void *arg) {
    Scene *scene = (Scene *)arg;
    scene->draw();
}

void WaitLoop(void) {
    while (1)
        swiWaitForVBlank();
}

void LoadAndSetupGraphics3D(void) {
    NE_Init3D();
    NE_InitConsole();
    NE_TextureSystemReset(0, 0, NE_VRAM_AB);

    // Setup light
    NE_LightSet(0, NE_White, 0, -1, -1);

    // Setup background color
    NE_ClearColorSet(NE_Black, 31, 63);
}

void LoadAndSetupGraphics2D(void) {
    // Initialize sub 2D engine
    NF_Set2D(1, 0);

    // Initialize tiled backgrounds and text systems for the 2D sub engine (it
    // uses VRAM C and H)
    NF_InitTiledBgBuffers();
    NF_InitTiledBgSys(1);
    NF_InitTextSys(1);

    // Load assets from filesystem to RAM
    NF_LoadTextFont("fnt/default", "normal", 256, 256, 0);

    // Create text layer
    NF_CreateTextLayer(1, 0, 0, "normal");
}

template <int button> struct button_once {
    std::function<void(void)> on_press;
    bool pressed = false;

    void check(int keys) {
        if (keys & button) {
            if (!pressed) {
                pressed = true;
                on_press();
            }
        } else
            pressed = false;
    }
};

int main() {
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
    LoadAndSetupGraphics3D();
    LoadAndSetupGraphics2D();

    Scene scene;

    touchPosition touch{0, 0, 0, 0, 0, 0};
    touchPosition refPos{0, 0, 0, 0, 0, 0};

    consoleDebugInit(DebugDevice_NOCASH);

    auto morrowind_esm = std::make_unique<ESM>(fs::files_dir / "Morrowind.esm");

    // Caius Cosades' home: 20247 @ 0x0379f5bb
    morrowind_esm->fillROIndex();
    auto caius = morrowind_esm->getRecordAtOffset(0x0379f5bb);
    // auto filter = [](const std::string &obj) {
    //     return obj.find("bed") != std::string::npos;
    // };
    auto filter = std::nullopt;
    scene.load_cell(*morrowind_esm, *caius, filter);

    button_once<KEY_A> button_a{
        [&scene]() { scene.show_bounding_boxes = !scene.show_bounding_boxes; }};
    button_once<KEY_SELECT> button_select{NE_SwapScreens};

    auto speed = 0.05;

    while (1) {
        NE_WaitForVBL(NE_UPDATE_ANIMATIONS);

        // At this point we are in the vertical blank period. This is where 2D
        // elements have to be updated to avoid flickering.

        // Copy shadow OAM copy to the OAM of the 2D sub engine
        oamUpdate(&oamSub);

        // Start processing a new frame after the 2D elements have been updated.

        // printf("\x1b[0;0H\n\tHello World!");

        scanKeys();
        uint32_t keys = keysHeld();
        touchRead(&touch);

        if (touch.px && touch.py) {
            if (refPos.px && refPos.py) {
                int y = (refPos.px - touch.px);
                int pitch = (refPos.py - touch.py);
                NE_CameraRotateFree(scene.player->cam, pitch, y, 0);
            }
        } else if (keys & KEY_L) {
            NE_CameraRotateFree(scene.player->cam, 0, -3, 0);
        } else if (keys & KEY_R) {
            NE_CameraRotateFree(scene.player->cam, 0, 3, 0);
        }

        refPos = touch;

        if (keys & KEY_START)
            break;

        if (keys & KEY_RIGHT)
            NE_CameraMoveFree(scene.player->cam, 0, speed, 0);
        if (keys & KEY_LEFT)
            NE_CameraMoveFree(scene.player->cam, 0, -speed, 0);
        if (keys & KEY_UP)
            NE_CameraMoveFree(scene.player->cam, speed, 0, 0);
        if (keys & KEY_DOWN)
            NE_CameraMoveFree(scene.player->cam, -speed, 0, 0);
        if (keys & KEY_X)
            NE_CameraMoveFree(scene.player->cam, 0, 0, speed);
        if (keys & KEY_Y)
            NE_CameraMoveFree(scene.player->cam, 0, 0, -speed);

        button_a.check(keys);
        button_select.check(keys);

        // Refresh shadow OAM copy
        NF_SpriteOamSet(1);

        // NE_FogEnable(5, NE_White, 31, 2, 0x7C00);

        // Draw 3D scene
        NE_ProcessArg(Draw3DScene, &scene);
    }

    return 0;
}
