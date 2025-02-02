#include "player.h"

#include <nds/bios.h>
#include <nf_lib.h>
#include <stdlib.h>

#include "utils.h"
#include "esm.h"

void writeDebugInfo(Player *p, touchPosition t) {   
  char* s = (char*) malloc(32);
  vectorToString(s, "from", p->Camera->from);
  NF_WriteText(1, 0, 1, 1, s);
  vectorToString(s, "to", p->Camera->to);
  NF_WriteText(1, 0, 1, 2, s);
  vectorToString(s, "up", p->Camera->up);
  NF_WriteText(1, 0, 1, 3, s);
  // NF_WriteText(1, 0, 1, 3, "START: Exit");
  touchPositionToString(s, "touch:", t);
  NF_WriteText(1, 0, 1, 4, s);
  s[0] = NF_FileExists("Morrowind.esm") + '0';
  s[1] = 0;
  NF_WriteText(1, 0, 1, 5, s);
  NF_UpdateTextLayers();
  free(s);
}

void processKey(Player *p, uint32_t key) {
  // All movement depends on the camera.

  int32_t dir[3] = {p->Camera->to[0] - p->Camera->from[0],
                    p->Camera->to[1] - p->Camera->from[1],
                    p->Camera->to[2] - p->Camera->from[2]};

  int32_t norm = swiSqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);

  dir[0] /= norm;
  dir[1] /= norm;
  dir[2] /= norm;
}
