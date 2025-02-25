#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/SKIL

namespace skil {
    struct SKDT {
        uint32_t attribute;
        uint32_t specialization;
        float use_values[4];

        void dump(std ::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(attribute);
            DUMP_FIELD(specialization);
            DUMP_CUSTOM("use_values", "%f / %f / %f / %f", use_values[0],
                        use_values[1], use_values[2], use_values[3]);
            SUBFIELD_END();
        }
    };

    WITH(INDX, uint32_t, index)
    WITH(SKDT, SKDT, data)
    WITH_OPT(DESC, std::string, description)

    struct SKIL : R<with_INDX, with_SKDT, with_opt_DESC> {
        CTOR(SKIL)
    };

} // namespace skil

using SKIL = skil::SKIL;
