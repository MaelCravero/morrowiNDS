#pragma once

#include "nds/touch.h"
#include <NEMain.h>
#include <stdint.h>

typedef struct {
  NE_Camera *Camera;
} Player;

// void initPlayer(Player* p);

void writeDebugInfo(Player* p, touchPosition t);

void processKey(Player* p, uint32_t key);
