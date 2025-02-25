#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/LIGH

namespace ligh {
    struct LHDT {
        float weight;
        uint32_t value;
        int32_t time;
        uint32_t radius;
        uint32_t color;
        uint32_t flags;

        void dump(std::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_FIELD(time);
            DUMP_FIELD(radius);
            DUMP_FIELD_HEX(color);
            DUMP_FIELD_HEX(flags);
            SUBFIELD_END();
        }
    };

    WITH(LHDT, LHDT, data)
    WITH_OPT(SNAM, std::string, sound)

    struct LIGH : R<with_NAME, with_opt_MODL, with_opt_FNAM, with_opt_ITEX,
                    with_LHDT, with_opt_SNAM, with_opt_SCRI> {
        CTOR(LIGH)
    };

} // namespace ligh

using LIGH = ligh::LIGH;
