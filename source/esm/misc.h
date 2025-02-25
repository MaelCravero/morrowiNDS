#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/MISC

namespace misc {
    struct MCDT {
        float weight;
        uint32_t value;
        uint32_t unknown; // appears to be unused.

        void dump(std::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_FIELD(unknown);
            SUBFIELD_END();
        }
    };

    WITH(MCDT, MCDT, data)

    struct MISC : R<with_NAME, with_MODL, with_opt_FNAM, with_MCDT,
                    with_opt_SCRI, with_opt_ITEX> {
        CTOR(MISC)
    };
} // namespace misc

using MISC = misc::MISC;
