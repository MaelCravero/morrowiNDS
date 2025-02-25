#pragma once

#include <string>

/// Each ESMRecord and ESMSubRecord has a 4 character name.
struct ESMName {
    char chars[4];

    inline std::string str() const {
        char str[5] = {chars[0], chars[1], chars[2], chars[3], 0};
        return std::string(str);
    }
};

inline bool operator==(const ESMName &name, const char *other) {
    return name.chars[0] == other[0] && name.chars[1] == other[1] &&
           name.chars[2] == other[2] && name.chars[3] == other[3];
}

inline bool operator!=(const ESMName &name, const char *other) {
    return !(name == other);
}
