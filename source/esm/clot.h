#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/CLOT

namespace clot {
    struct CTDT {
        uint32_t type;
        float weight;
        uint16_t value;
        uint16_t enchantment_points;

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD(type);
            DUMP_FIELD(weight);
            DUMP_FIELD(value);
            DUMP_FIELD(enchantment_points);
            SUBFIELD_END();
        }
    };

    struct BipedObject {
        // NOTE: this field can apparently be either 32 or 8 bits, so there
        // might be some issues with it later on.
        uint8_t kind;
        std::optional<std::string> male_clothing_name;
        std::optional<std::string> female_clothing_name;

        BipedObject(ESMRecord::iterator &field) {
            FIELD("INDX", kind);
            FIELD_OPT("BNAM", male_clothing_name);
            FIELD_OPT("CNAM", female_clothing_name);
        }

        void dump(std::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(kind);
            DUMP_FIELD(male_clothing_name);
            DUMP_FIELD(female_clothing_name);
            SUBFIELD_END();
        }
    };

    WITH(CTDT, CTDT, data)
    WITH_VEC(INDX, BipedObject, objects)
    WITH_OPT(ENAM, std::string, enchantment_name)

    struct CLOT
        : R<with_NAME, with_MODL, with_opt_FNAM, with_CTDT, with_opt_SCRI,
            with_opt_ITEX, with_vec_INDX, with_opt_ENAM> {
        CTOR(CLOT)
    };

} // namespace clot

using CLOT = clot::CLOT;
