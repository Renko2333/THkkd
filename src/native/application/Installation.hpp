#pragma once
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace thkkd {
class Installation {
public:
    explicit Installation(std::filesystem::path root);
    ~Installation();
    static void recover(const std::filesystem::path& root);
    std::string prepare(const std::vector<std::string>& paths, const std::function<bool()>& cancelled,
                        const std::function<void(int, int)>& progress);
    std::string activate();

private:
    std::filesystem::path root_, stage_;
};
}
