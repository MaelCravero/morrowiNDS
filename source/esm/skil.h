#pragma once

#include "esm/common.h"
#include "esm/esm.h"
#include <cstring>

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/SKIL

namespace SKIL {

    struct INDX {
        uint32_t index;

        void dump() const { DUMP_FIELD("Index: %ld", index); }
    };

    struct SKDT {
        uint32_t attribute;
        uint32_t specialization;
        float use_values[4];

        void dump() const {
            DUMP_FIELD("Attribute: %ld", attribute);
            DUMP_FIELD("Specialization: %ld", specialization);
            DUMP_FIELD("Use values: %f/%f/%f/%f", use_values[0], use_values[1],
                       use_values[2], use_values[3]);
        }
    };

    inline void dump(const ESMRecord *r) {
        assert(r->name == "SKIL");

        for (const ESMSubRecord *field : *r) {
            field->dump();

            DUMP(INDX)
            DUMP(SKDT)
            if (field->name == "DESC") {
                // Cannot print more than ~100 chars at a time, so split the
                // description.
                int remaining = field->size;
                const char *bytes = reinterpret_cast<const char *>(field->data);
                char *s = (char *)calloc(101, sizeof(char));
                while (remaining > 0) {
                    memcpy(s, bytes, std::min(remaining, 100));
                    fprintf(stderr, "    \"%s\"\n", s);
                    remaining -= 100;
                    bytes += 100;
                }
                free(s);
            } else
                DUMP_DEFAULT()
        }
    }
} // namespace SKIL
