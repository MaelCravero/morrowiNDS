#include "player.h"

#include <nds/bios.h>
#include <nf_lib.h>
#include <stdlib.h>

#include "utils.h"

void writeDebugInfo(Player *p, touchPosition t) {
    char *s = (char *)calloc(32, sizeof(char));
    vectorToString(s, "from", p->Camera->from);
    NF_WriteText(1, 0, 1, 1, s);
    vectorToString(s, "to", p->Camera->to);
    NF_WriteText(1, 0, 1, 2, s);
    vectorToString(s, "up", p->Camera->up);
    NF_WriteText(1, 0, 1, 3, s);
    // sprintf(s, "CPU%%: %d\n", NE_GetCPUPercent());
    // NF_WriteText(1, 0, 1, 1, s);
    // NF_WriteText(1, 0, 1, 3, "START: Exit");
    s[0] = NF_FileExists("Morrowind.esm") + '0';
    s[1] = 0;
    NF_WriteText(1, 0, 1, 5, s);
    NF_UpdateTextLayers();
    free(s);
}
