#pragma once
#include "game/progression/Progress.hpp"
#include <filesystem>
#include <memory>

namespace kaikeidou {
inline constexpr char progressName[] = "scorethkkd.dat";
bool ensureProgressFile(const std::filesystem::path& root);
bool readProgress(const std::filesystem::path& path, Progress& progress);
class ProgressStore {
public:
    explicit ProgressStore(const std::string& root);
    ~ProgressStore();
    bool load(Progress& progress);
    void save(const Progress& progress);
    bool flush();
    const std::filesystem::path& path() const { return file; }

private:
    struct Writer;
    std::filesystem::path file;
    std::unique_ptr<Writer> writer;
};
}
