#include "native/application/Installation.hpp"
#include "resources/archive/DxaArchive.hpp"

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
    AssetStore store(stage_.u8string());
    store.cancelled = cancelled;
    std::string error;
    if (!store.import_from_paths(paths, error, progress)) return error.empty() ? "资源导入失败" : error;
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
