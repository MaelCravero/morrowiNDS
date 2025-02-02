#pragma once

#include "esm/common.h"
#include "esm/esm.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/TES3

namespace TES3 {
    struct HEDR {
        float version;
        uint32_t flags;
        char company[32];
        char description[256];
        uint32_t nb_following_records;

        void dump() const {
            DUMP_FIELD("Version: %f", version);
            DUMP_FIELD("Flags: 0x%08lx", flags);
            DUMP_FIELD("Company: %s", company);
            DUMP_FIELD("Description: %s", description);
            DUMP_FIELD("Nb records: %ld", nb_following_records);
        }
    };

    // TODO MAST
    // TODO DATA

    inline void dump(const ESMRecord *r) {
        assert(r->name == "TES3");

        for (const ESMSubRecord *field : *r) {
            field->dump();

            DUMP(HEDR)
            DUMP_DEFAULT()
        }
    }
} // namespace TES3
