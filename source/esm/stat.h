#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/STAT

struct STAT : R<with_NAME, with_MODL> {
    CTOR(STAT)
};
