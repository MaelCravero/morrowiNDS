#pragma once

#include "esm/common.h"
#include "esm/esm.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/MISC

namespace MISC {
    // Weapon Data
    struct MCDT {
        float weight;
        uint32_t value;
        uint32_t unknown; // appears to be unused.

        inline void dump() const {
            DUMP_FIELD("Weight: %f", weight);
            DUMP_FIELD("Value: %ld", value);
            DUMP_FIELD("(unused) : 0x%lx", unknown);
        }
    };

    inline void dump(const ESMRecord *r) {
        assert(r->name == "MISC");

        for (const auto *field : *r) {
            field->dump();

            DUMP(MCDT)
            DUMP_ZSTRING(NAME)
            DUMP_ZSTRING(MODL)
            DUMP_ZSTRING(FNAM)
            DUMP_ZSTRING(SCRI)
            DUMP_ZSTRING(ITEX)
            DUMP_DEFAULT()
        }
    }
} // namespace MISC
