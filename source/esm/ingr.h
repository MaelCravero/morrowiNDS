#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/INGR

namespace ingr {
    struct IRDT {
        float weight;
        uint32_t value;
        int32_t effect_index[4];
        int32_t skill_id[4];
        int32_t attribute_id[4];

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_CUSTOM("effect_index", "%ld / %ld / %ld / %ld",
                        effect_index[0], effect_index[1], effect_index[2],
                        effect_index[3]);
            DUMP_CUSTOM("skill_id", "%ld / %ld / %ld / %ld", skill_id[0],
                        skill_id[1], skill_id[2], skill_id[3]);
            DUMP_CUSTOM("attribute_id", "%ld / %ld / %ld / %ld",
                        attribute_id[0], attribute_id[1], attribute_id[2],
                        attribute_id[3]);
            SUBFIELD_END();
        }
    };

    WITH(IRDT, IRDT, data)

    struct INGR : R<with_NAME, with_MODL, with_opt_FNAM, with_IRDT,
                    with_opt_SCRI, with_opt_ITEX> {
        CTOR(INGR)
    };
} // namespace ingr

using INGR = ingr::INGR;
