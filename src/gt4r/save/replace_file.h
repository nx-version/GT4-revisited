#pragma once

// A file written beside its place, then put there: after a failure or a power cut the file is the old one or the new one.

#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace gt4r::save {

#if defined(__SWITCH__)
// libnx renames onto no existing file: the old one waits under this name until the new one is in its place.
inline constexpr const char* kOldSuffix = ".gt4r-old";
#endif

// `from` becomes `to`; on failure `to` is as it was and `ec` says why.
inline void replace_file(const std::filesystem::path& from, const std::filesystem::path& to, std::error_code& ec) {
#if defined(__SWITCH__)
    std::error_code ignored;
    if (std::filesystem::exists(to, ignored)) {
        const std::filesystem::path old = to.string() + kOldSuffix;
        std::filesystem::remove(old, ignored);
        std::filesystem::rename(to, old, ec);
        if (ec) return;
        std::filesystem::rename(from, to, ec);
        if (ec) std::filesystem::rename(old, to, ignored);
        else std::filesystem::remove(old, ignored);
        return;
    }
#endif
    std::filesystem::rename(from, to, ec);
}

#if defined(__SWITCH__)
// At the start: a file a cut left under its waiting name goes back where nothing took its place.
inline void recover_replaced_files(const std::string& folder) {
    namespace fs = std::filesystem;
    const std::string suffix = kOldSuffix;
    std::vector<fs::path> old;
    std::error_code ec;
    for (fs::recursive_directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
        const fs::path name = it->path().filename();
        // (no saves under these, and thousands of files in a texture pack or a dump)
        if (it.depth() == 0 && (name == "mods" || name == "textures")) it.disable_recursion_pending();
        else if (it->path().string().ends_with(suffix)) old.push_back(it->path());
    }
    for (const fs::path& p : old) {
        const std::string name = p.string();
        const fs::path place = name.substr(0, name.size() - suffix.size());
        std::error_code ignored;
        if (fs::exists(place, ignored)) fs::remove(p, ignored);
        else fs::rename(p, place, ignored);
    }
}
#endif

} // namespace gt4r::save
