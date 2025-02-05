#pragma once

#include "esm/common.h"
#include "esm/esm.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/CELL

namespace CELL {

    struct AMBI {
        uint32_t ambient_color;
        uint32_t sunlight_color;
        uint32_t fog_color;
        float fog_density;

        void dump() const {
            DUMP_FIELD("Ambient color: 0x%08lx", ambient_color);
            DUMP_FIELD("Sunlight color: 0x%08lx", sunlight_color);
            DUMP_FIELD("Fog color: 0x%08lx", fog_color);
            DUMP_FIELD("Fog density: %f", fog_density);
        }
    };

    struct DATA_MAIN {
        uint32_t flags;
        int32_t grid_x;
        int32_t grid_y;

        void dump() const {
            DUMP_FIELD("Flags: 0x%08lx", flags);
            DUMP_FIELD("Grid_x: %ld", grid_x);
            DUMP_FIELD("Grid_y: %ld", grid_y);
        }
    };

    struct DATA_FRMR {
        float pos_x;
        float pos_y;
        float pos_z;
        float rot_x;
        float rot_y;
        float rot_z;

        void dump() const {
            DUMP_FIELD("Pos_x: %f", pos_x);
            DUMP_FIELD("Pos_y: %f", pos_y);
            DUMP_FIELD("Pos_z: %f", pos_z);
            DUMP_FIELD("Rot_x: %f", rot_x);
            DUMP_FIELD("Rot_y: %f", rot_y);
            DUMP_FIELD("Rot_z: %f", rot_z);
        }
    };

    /// Cell Travel Destination (Rotations are in radians)
    struct DODT {
        float pos_x;
        float pos_y;
        float pos_z;
        float rot_x;
        float rot_y;
        float rot_z;

        void dump() const {
            DUMP_FIELD("Pos_x: %f", pos_x);
            DUMP_FIELD("Pos_y: %f", pos_y);
            DUMP_FIELD("Pos_z: %f", pos_z);
            DUMP_FIELD("Rot_x: %f", rot_x);
            DUMP_FIELD("Rot_y: %f", rot_y);
            DUMP_FIELD("Rot_z: %f", rot_z);
        }
    };

    /// Reference ID
    struct FRMR : public SimpleField<uint32_t> {};

    /// Remaining usage
    /// * uint32 - health remaining (weapons and armor)
    /// * uint32 - uses remaining (locks, probes, repair items)
    /// * float32 - time remaining (lights)
    struct INTV {
        union {
            uint32_t n;
            float f;
        } v;

        void dump() const { DUMP_FIELD("Value: %ld / %f", v.n, v.f); }
    };

    /// Lock difficulty
    using FLTV = SimpleField<uint32_t>;

    /// Count of Temporary Children
    using NAM0 = SimpleField<uint32_t>;

    // Unspecified in the wiki
    using NAM9 = SimpleField<uint32_t>;

    // Reference blocked
    using UNAM = SimpleField<uint8_t>;

    /// Reference's scale, if applicable and not 1.0
    using XSCL = SimpleField<float>;

    inline void dump(const ESMRecord *r) {
        assert(r->name == "CELL");

        auto field = r->begin();

        field->dump();
        DUMP_ZSTRING(NAME) { assert(false); };

        field++;

        field->dump();
        using DATA = DATA_MAIN;
        DUMP(DATA) { assert(false); }

        field++;

        auto end = r->end();

        for (; field != end; field++) {
            using DATA = DATA_FRMR;
            field->dump();

            DUMP(AMBI)
            DUMP(DATA)
            DUMP(DODT)
            DUMP(FRMR)
            DUMP(INTV)
            DUMP(FLTV)
            DUMP(NAM0)
            DUMP(NAM9)
            DUMP(UNAM)
            DUMP(XSCL)
            DUMP_ZSTRING(NAME)
            DUMP_ZSTRING(ANAM)
            DUMP_ZSTRING(DNAM)
            DUMP_ZSTRING(KNAM)
            DUMP_ZSTRING(TNAM)
            DUMP_DEFAULT()
        }
    }

} // namespace CELL
