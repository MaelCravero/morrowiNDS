#pragma once

#include <cassert>
#include <optional>
#include <string>
#include <vector>

#include "esm/esm-record.h"
#include "esm/records-dump.h"
#include "esm/records-parse.h"
#include "esm/records.h"

// Define mixins for frequent fields to use when defining records.

namespace {
    template <typename T> const T *opt_to_ptr(const std::optional<T> &opt) {
        if (opt.has_value())
            return &*opt;
        else
            return nullptr;
    }
} // namespace

#define MIXIN(NAME, TYPE, ATTR)                                                \
    struct with_##NAME : virtual public IRecord {                              \
        TYPE ATTR;                                                             \
        inline virtual const std::string *get_##ATTR() const override {        \
            return &ATTR;                                                      \
        }                                                                      \
                                                                               \
        with_##NAME(ESMRecord::iterator &field) { FIELD(#NAME, ATTR) }         \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };                                                                         \
    struct with_opt_##NAME : virtual public IRecord {                          \
        std::optional<TYPE> ATTR;                                              \
        inline virtual const std::string *get_##ATTR() const override {        \
            return opt_to_ptr(ATTR);                                           \
        }                                                                      \
                                                                               \
        with_opt_##NAME(ESMRecord::iterator &field) { FIELD_OPT(#NAME, ATTR) } \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };

MIXIN(NAME, std::string, id)
MIXIN(MODL, std::string, model)
MIXIN(FNAM, std::string, name)
MIXIN(ITEX, std::string, icon)
MIXIN(SCRI, std::string, script)

#define WITH(KIND, TYPE, ATTR)                                                 \
    struct with_##KIND {                                                       \
        TYPE ATTR;                                                             \
        with_##KIND(ESMRecord::iterator &field) { FIELD(#KIND, ATTR); }        \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };

#define WITH_OPT(KIND, TYPE, ATTR)                                             \
    struct with_opt_##KIND {                                                   \
        std::optional<TYPE> ATTR;                                              \
        with_opt_##KIND(ESMRecord::iterator &field) {                          \
            FIELD_OPT(#KIND, ATTR);                                            \
        }                                                                      \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };

#define WITH_VEC(KIND, TYPE, ATTR)                                             \
    struct with_vec_##KIND {                                                   \
        std::vector<TYPE> ATTR;                                                \
        with_vec_##KIND(ESMRecord::iterator &field) {                          \
            FIELD_VEC(#KIND, ATTR);                                            \
        }                                                                      \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };

#define WITH_VEC_TRIVIAL(KIND, TYPE, ATTR)                                     \
    struct with_vec_##KIND {                                                   \
        static_assert(std::is_trivially_constructible<TYPE>());                \
        std::vector<TYPE> ATTR;                                                \
        with_vec_##KIND(ESMRecord::iterator &field) {                          \
            FIELD_VEC_TRIVIAL(#KIND, ATTR);                                    \
        }                                                                      \
        inline void _dump() const { DUMP_FIELD(ATTR); }                        \
    };
