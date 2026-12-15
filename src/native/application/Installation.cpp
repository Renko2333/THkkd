#include "native/application/Installation.hpp"
#include "resources/archive/Import.hpp"
#include <fstream>

namespace thkkd {
namespace fs = std::filesystem;

static fs::path previous(fs::path root) { return root += ".previous"; }

Installation::Installation(fs::path root) : root_(std::move(root)), stage_(root_) {
    stage_ += ".import";
}

Installation::~Installation() {
    std::error_code ec;
    fs::remove_all(stage_, ec);
}

void Installation::recover(const fs::path& root) {
    std::error_code ec;
    if (!fs::exists(root, ec) && fs::exists(previous(root), ec)) fs::rename(previous(root), root, ec);
}

std::string Installation::prepare(const std::vector<std::string>& paths, const std::function<bool()>& cancelled,
                                  const std::function<void(int, int)>& progress) {
    std::error_code ec;
    fs::remove_all(stage_, ec);
    if (ec) return "无法清理临时资源";
    if (!fs::create_directories(stage_, ec) || ec) return "无法创建资源目录";
    std::array<std::ofstream, 2> files;
    for (unsigned i = 0; i < files.size(); ++i) {
        files[i].open(stage_ / archive_names[i], std::ios::binary);
        if (!files[i]) return "无法创建资源文件";
    }
    auto write = [&](unsigned i, const std::uint8_t* data, std::size_t size) {
        return files[i].write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size)).good();
    };
    auto error = import_archives(paths, write, [&](int done, int total) { progress(done * 80 / total, 100); }, cancelled);
    if (!error.empty()) return error;
    for (auto& file : files) {
        file.close();
        if (!file) return "无法保存原包，请检查剩余空间";
    }
    AssetStore store;
    if (!store.mount(stage_.u8string(), error)) return error;
    error = validate_archives(store, [&](int done, int total) { progress(80 + done * 20 / total, 100); }, cancelled);
    if (!error.empty()) return error;
    return cancelled() ? "已取消" : "";
}

std::string Installation::activate() {
    const auto old = previous(root_);
    std::error_code ec;
    if (fs::exists(root_, ec)) {
        fs::remove_all(old, ec);
        if (!ec) fs::rename(root_, old, ec);
        if (ec) return "无法切换资源目录";
    }
    fs::rename(stage_, root_, ec);
    if (ec) {
        recover(root_);
        return "无法保存资源";
    }
    fs::remove_all(old, ec);
    return {};
}
}
