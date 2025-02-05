#pragma once

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <type_traits>

#define DUMP_FIELD(fmt, ...) fprintf(stderr, "    " fmt "\n", __VA_ARGS__);

#define DUMP(F)                                                                \
    if (field->name == #F) {                                                   \
        field->data_as<F>().dump();                                            \
    } else

#define DUMP_ZSTRING(F)                                                        \
    if (field->name == #F) {                                                   \
        fprintf(stderr, "    \"%s\"\n",                                        \
                reinterpret_cast<const char *>(field->data));                  \
    } else

#define DUMP_DEFAULT()                                                         \
    { assert(false && "Unrecognized field"); }

template <typename T, bool hex = false> struct SimpleField {
    T value;

    void dump() const {
        if constexpr (hex) {
            DUMP_FIELD("Value: 0x%08lx", value);
        } else if constexpr (std::is_same<T, uint32_t>()) {
            DUMP_FIELD("Value: %ld", value);
        } else if constexpr (std::is_same<T, uint8_t>()) {
            DUMP_FIELD("Value: %d", value);
        } else if constexpr (std::is_same<T, float>()) {
            DUMP_FIELD("Value: %f", value);
        } else {
            static_assert(false, "Unsupported type");
        }
        // fprintf(stderr, F, value);
    }
};
