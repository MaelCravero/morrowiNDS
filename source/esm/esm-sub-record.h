#pragma once

#include "esm/esm-name.h"
#include <cstring>

/// Unparsed sub record from ESM file.
struct ESMSubRecord {
    ESMName name;
    // NOTE: wiki says this size should be 4 bytes, but this messes things up (a
    // lot). I think it's only supposed to be 1 byte here, or at least this is
    // what seems to make the most sense when parsing. No idea what the
    // remaining 3 bytes are for...
    uint8_t size;
    uint32_t blank : 24;
    uint8_t data[];

    void dump() const;

    /// Unsafe cast of data.
    template <typename T> T data_as() const {
        static_assert(std::is_trivially_copyable<T>());

        T res;
        std::memcpy(&res, data, size);
        return res;
    }

    inline const char *data_as_string() const {
        return reinterpret_cast<const char *>(data);
    }
};

template <> inline std::string ESMSubRecord::data_as<std::string>() const {
    std::string res = data_as_string();
    // Try to handle non-terminated strings
    if (res.size() > size)
        res.resize(size);
    return res;
}
