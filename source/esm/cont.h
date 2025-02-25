#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/CONT

namespace cont {
    WITH(CNDT, float, weight);
    WITH(FLAG, uint32_t, flags);

    struct NPCO {
        int32_t object_count;
        char object_name[32];

        void dump(std ::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(object_count);
            DUMP_FIELD(object_name);
            SUBFIELD_END();
        }
    };

    WITH_VEC_TRIVIAL(NPCO, NPCO, objects)

    struct CONT : R<with_NAME, with_MODL, with_opt_FNAM, with_CNDT, with_FLAG,
                    with_vec_NPCO, with_opt_SCRI> {
        CTOR(CONT);
    };
} // namespace cont

using CONT = cont::CONT;
