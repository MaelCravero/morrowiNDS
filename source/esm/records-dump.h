#pragma once

// Dumping macros and functions.

#include <optional>
#include <string>
#include <vector>

#include "vec3.h"

static int indent = 0;

#define D(FMT, ...)                                                            \
    do {                                                                       \
        for (auto x = 0; x < indent; x++)                                      \
            fprintf(stderr, "  ");                                             \
        fprintf(stderr, "%s: " FMT "\n", id.c_str(), __VA_ARGS__);             \
    } while (0)

#define DUMP_CUSTOM(ID, FMT, ...)                                              \
    do {                                                                       \
        for (auto x = 0; x < indent; x++)                                      \
            fprintf(stderr, "  ");                                             \
        fprintf(stderr, ID ": " FMT "\n", __VA_ARGS__);                        \
    } while (0)

template <typename T> inline void dump_field(std::string id, T value) {
    if constexpr (std::is_same<T, int32_t>() || std::is_same<T, uint32_t>()) {
        D("%ld", value);
    } else if constexpr (std::is_same<T, uint64_t>() ||
                         std::is_same<T, int64_t>()) {
        D("%lld", value);
    } else if constexpr (std::is_same<T, float>()) {
        D("%f", value);
    } else if constexpr (std::is_same<T, std::string>()) {
        D("%s", value.c_str());
    } else if constexpr (std::is_convertible<T, const char *>()) {
        D("%s", value);
    } else if constexpr (std::is_convertible<T, int>()) {
        D("%d", value);
    } else {
        value.dump(id);
    }
}

template <typename T>
inline void dump_field(std::string id, std::optional<T> value) {
    if (value.has_value())
        dump_field(id, *value);
}

template <typename T>
inline void dump_field(std::string id, std::vector<T> value) {
    if (value.empty())
        return;

    for (auto e : value)
        dump_field(id, e);
}

inline void dump_field(std::string id, uint32_t value, bool hex = false) {
    if (hex)
        D("0x%08lx", value);
    else
        D("%ld", value);
}

inline void dump_field(std::string id, ESMVec3 value) {
    D("{%.2f, %.2f, %.2f}", value.x, value.y, value.z);
}

inline void dump_field(std::string id, ESMRot3 value) {
    D("{%.2f, %.2f, %.2f}", *value.x, *value.y, *value.z);
}

#define DUMP_FIELD(x) dump_field(#x, x)
#define DUMP_FIELD_HEX(x) dump_field(#x, x, true)

#define SUBFIELD_START()                                                       \
    D("%s", "");                                                               \
    indent++

#define SUBFIELD_END() indent--
