#pragma once

#include <algorithm>
#include <filesystem>

/// Filesystem information. Can't name it filesystem.h since it would conflict
/// with a libnds header.

namespace fs {

    // Misc files. Contains the .esm and .nif metadata.
    static const std::filesystem::path files_dir("files");

    // 3D models and meshes.
    static const std::filesystem::path models_dir("models");

    // Textures.
    static const std::filesystem::path textures_dir("textures");

    // Icons, also used for billboards.
    static const std::filesystem::path icons_dir("icons");

    namespace {
        inline void sanitize(std::string &s) {
            std::replace(s.begin(), s.end(), '\\', '_');
        }
    } // namespace

    inline std::filesystem::path model(std::string m) {
        return models_dir / (m + ".dl");
    }

    inline std::filesystem::path texture(std::string t) {
        sanitize(t);
        std::filesystem::path p(t);
        p.replace_extension();
        p += "_png.grf";
        return textures_dir / p;
    }

    inline std::filesystem::path icon(std::string i) {
        sanitize(i);
        return icons_dir / i;
    }

}; // namespace fs
