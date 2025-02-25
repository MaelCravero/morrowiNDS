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
        inline void lower_case(std::string &s) {
            std::transform(s.begin(), s.end(), s.begin(),
                           [](char c) { return std::tolower(c); });
        }

        inline std::filesystem::path sanitize_png(std::string &s) {
            std::replace(s.begin(), s.end(), '\\', '_');
            lower_case(s);
            std::filesystem::path p(s);
            p.replace_extension();
            p += "_png.grf";

            return p;
        }
    } // namespace

    inline std::filesystem::path model(std::string m) {
        return models_dir / (m + ".dl");
    }

    inline std::filesystem::path texture(std::string t) {
        return textures_dir / sanitize_png(t);
    }

    inline std::filesystem::path icon(std::string i) {
        return icons_dir / sanitize_png(i);
    }

    inline std::filesystem::path nif(std::string m) {
        lower_case(m);
        return files_dir / m;
    }

}; // namespace fs
