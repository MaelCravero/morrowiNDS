#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/PROB

namespace prob {
    struct PBDT {
        float weight;
        uint32_t value;
        float quality;
        uint32_t uses;

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_FIELD(quality);
            DUMP_FIELD(uses);
            SUBFIELD_END();
        }
    };

    WITH(PBDT, PBDT, data);

    struct PROB : R<with_NAME, with_MODL, with_opt_FNAM, with_PBDT,
                    with_opt_ITEX, with_opt_SCRI> {
        CTOR(PROB)
    };
} // namespace prob

using PROB = prob::PROB;
