#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/DOOR

namespace door {
    WITH_OPT(SNAM, std::string, sound_open);
    WITH_OPT(ANAM, std::string, sound_close);

    struct DOOR : R<with_NAME, with_MODL, with_opt_FNAM, with_opt_SCRI,
                    with_opt_SNAM, with_opt_ANAM> {
        CTOR(DOOR)
    };
} // namespace door

using DOOR = door::DOOR;
