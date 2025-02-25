#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/TES3

namespace tes3 {
    struct HEDR {
        float version;
        uint32_t flags;
        char company[32];
        char description[256];
        uint32_t nb_following_records;

        void dump(std ::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(version);
            DUMP_FIELD_HEX(flags);
            DUMP_FIELD(company);
            DUMP_FIELD(description);
            DUMP_FIELD(nb_following_records);
            SUBFIELD_END();
        }
    };

    struct MasterData {
        std::string filename;
        uint64_t size_of_previous_master_file;

        MasterData(ESMRecord::iterator &field) {
            FIELD("MAST", filename);
            FIELD("DATA", size_of_previous_master_file);
        }

        void dump(std ::string id) const {
            SUBFIELD_START();
            DUMP_FIELD(filename);
            DUMP_FIELD(size_of_previous_master_file);
            SUBFIELD_END();
        }
    };

    WITH(HEDR, HEDR, header)
    WITH_VEC(MAST, MasterData, masters)

    struct TES3 : R<with_HEDR, with_vec_MAST> {
        CTOR(TES3)
    };

} // namespace tes3

using TES3 = tes3::TES3;
