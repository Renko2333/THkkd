#pragma once
#include <filesystem>

namespace desktop {
struct DataPaths {
    std::filesystem::path assets, saves;

    explicit DataPaths(const std::filesystem::path& root)
#ifdef _WIN32
        : assets(root), saves(root) {}
#else
        : assets(root / "assets"), saves(root / "saves") {}
#endif
};
}
