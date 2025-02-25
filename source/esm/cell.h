#pragma once

#include "esm/common.h"

// https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format/CELL

namespace cell {
    struct DATA {
        uint32_t flags;
        int32_t grid_x;
        int32_t grid_y;

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD(flags);
            DUMP_FIELD(grid_x);
            DUMP_FIELD(grid_y);
            SUBFIELD_END();
        }
    };
    struct AMBI {
        uint32_t ambient_color;
        uint32_t sunlight_color;
        uint32_t fog_color;
        float fog_density;

        void dump(std::string id) {
            SUBFIELD_START();
            DUMP_FIELD_HEX(ambient_color);
            DUMP_FIELD_HEX(sunlight_color);
            DUMP_FIELD_HEX(fog_color);
            DUMP_FIELD(fog_density);
            SUBFIELD_END();
        }
    };

    struct MovedReference {
        // TODO
        MovedReference(ESMRecord::iterator &field) {
            (void)field;
            assert(false);
        }
        void dump(std::string) { assert(false); }
    };

    namespace frmr {
        union INTV {
            uint32_t health; // weapons & armor
            uint32_t uses;   // locks, probes & repair items
            float time;      // lights

            void dump(std::string id) const {
                D("health %ld / uses %ld / time %f", health, uses, time);
            }
        };

        struct DoorInfo {
            pos_and_rot cell_destination;
            std::optional<std::string> cell_name;

            DoorInfo(ESMRecord::iterator &field) {
                FIELD("DODT", cell_destination);
                FIELD_OPT("DNAM", cell_name);
            }

            void dump(std::string id) const {
                SUBFIELD_START();
                DUMP_FIELD(cell_destination);
                DUMP_FIELD(cell_name);
                SUBFIELD_END();
            }
        };

        WITH(FRMR, uint32_t, ref_id)
        WITH_OPT(UNAM, uint8_t, ref_blocked)
        WITH_OPT(XSCL, float, ref_scale)
        WITH_OPT(ANAM, std::string, npc_id)
        WITH_OPT(BNAM, std::string, global_var_name)
        WITH_OPT(CNAM, std::string, faction_id)
        WITH_OPT(INDX, uint32_t, faction_rank)
        WITH_OPT(XSOL, std::string, soul_id) // ID of soul in soul gem.
        WITH_OPT(XCHG, float, enchantment_charge)
        WITH_OPT(INTV, INTV, remaining_usage)
        WITH_OPT(NAM9, uint32_t, value) // No indication what this value is.
        WITH_VEC(DODT, DoorInfo, door_infos)
        WITH_OPT(FLTV, uint32_t, lock_difficulty)
        WITH_OPT(KNAM, std::string, key_name)
        WITH_OPT(TNAM, std::string, trap_name)
        WITH_OPT(ZNAM, uint8_t, ref_disabled) // Appears to be ignored.
        WITH_OPT(DATA, pos_and_rot, ref_position)

        struct FormReference
            : SubR<with_FRMR, with_NAME, with_opt_UNAM, with_opt_XSCL,
                   with_opt_ANAM, with_opt_BNAM, with_opt_CNAM, with_opt_INDX,
                   with_opt_XSOL, with_opt_XCHG, with_opt_INTV, with_opt_NAM9,
                   with_vec_DODT, with_opt_FLTV, with_opt_KNAM, with_opt_TNAM,
                   with_opt_ZNAM, with_opt_DATA> {
            FormReference(ESMRecord::iterator &field) : SubR(field) {}
        };
    } // namespace frmr
    using frmr::FormReference;

    WITH(DATA, DATA, data);
    WITH_OPT(INTV, int32_t, intv) // Some random value?
    WITH_OPT(RGNN, std::string, region_name)
    WITH_OPT(NAM5, int32_t, map_color)
    WITH_OPT(WHGT, float, water_height)
    WITH_OPT(AMBI, AMBI, ambient_light)
    WITH_VEC(MVRF, MovedReference, moved_refs)

    // Two vectors use the same start. Rename them.
    namespace detail1 {
        WITH_VEC(FRMR, FormReference, persistent_refs)
    }
    namespace detail2 {
        WITH_VEC(FRMR, FormReference, temp_refs)
    }

    using with_persistent_refs = detail1::with_vec_FRMR;
    using with_temp_refs = detail2::with_vec_FRMR;

    WITH(NAM0, uint32_t, temp_children_count)

    struct CELL : R<with_NAME, with_DATA, with_opt_INTV, with_opt_RGNN,
                    with_opt_NAM5, with_opt_WHGT, with_opt_AMBI, with_vec_MVRF,
                    with_persistent_refs, with_NAM0, with_temp_refs> {
        CTOR(CELL)
    };
} // namespace cell

using CELL = cell::CELL;
