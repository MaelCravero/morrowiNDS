#pragma once

#include "esm/common.h"
#include "esm/esm.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/STAT

namespace STAT {
    inline void dump(const ESMRecord *r) {
        assert(r->name == "STAT");

        for (const auto *field : *r) {
            field->dump();

            DUMP_ZSTRING(NAME)
            DUMP_ZSTRING(MODL)
            DUMP_DEFAULT()
        }
    }
}; // namespace STAT
