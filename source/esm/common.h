#pragma once

#include "esm/records-dump.h"
#include "esm/records-mixins.h"
#include "esm/records-parse.h"
#include "esm/records.h"
#include "vec3.h"

/// Position and rotation. Frequently paired together.
struct pos_and_rot {
    ESMVec3 pos;
    ESMRot3 rot;

    inline void dump(std::string id) {
        SUBFIELD_START();
        DUMP_FIELD(pos);
        DUMP_FIELD(rot);
        SUBFIELD_END();
    }
};
