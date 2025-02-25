#pragma once

#include <optional>
#include <string>

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/ACTI

struct ACTI : R<with_NAME, with_MODL, with_opt_FNAM, with_opt_SCRI> {
    CTOR(ACTI)
};
