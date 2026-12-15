#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace thkkd {
class UserData {
public:
    explicit UserData(const std::string& root) : root_(std::filesystem::u8path(root)) {}
    std::vector<std::string> replays() const;
    std::string export_zip(const std::string& output, unsigned& skipped) const;
    std::string import_saves(const std::vector<std::string>& files, std::vector<std::string>& legacy) const;
    std::string import_replay(const std::string& source, std::string& relative) const;
    static bool is_replay(std::string_view relative);

private:
    std::filesystem::path root_;
};
}
