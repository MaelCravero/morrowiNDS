#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/BOOK

namespace book {
    struct BKDT {
        float weight;
        uint32_t value;
        uint32_t flags;   // 0x1 = Scroll
        int32_t skill_id; // -1 if not a skill book
        uint32_t enchantment_points;

        void dump(std::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_FIELD_HEX(flags);
            DUMP_FIELD(skill_id);
            DUMP_FIELD(enchantment_points);
            SUBFIELD_END();
        }
    };

    WITH(BKDT, BKDT, data)

    // FIXME text is broken, probably because of non-terminated strings
    WITH_OPT(TEXT, std::string, text)
    WITH_OPT(ENAM, std::string, enchantment_name)

    struct BOOK
        : R<with_NAME, with_MODL, with_opt_FNAM, with_BKDT, with_opt_SCRI,
            with_opt_ITEX, with_opt_TEXT, with_opt_ENAM> {
        CTOR(BOOK)
    };
} // namespace book

using BOOK = book::BOOK;
