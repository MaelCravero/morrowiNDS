#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/APPA

namespace appa {
    struct AADT {
        uint32_t type; // 0 = mortar & pestel, 1 = alembic, 2 = calcinator,
                       // 3 = retort
        float quality;
        float weight;
        uint32_t value;

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD(type);
            DUMP_FIELD(quality);
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            SUBFIELD_END();
        }
    };

    WITH_OPT(AADT, AADT, data)

    struct APPA : R<with_NAME, with_opt_MODL, with_opt_FNAM, with_opt_SCRI,
                    with_opt_AADT, with_opt_ITEX> {
        CTOR(APPA)
    };

} // namespace appa

using APPA = appa::APPA;
