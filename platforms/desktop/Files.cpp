#include "Files.hpp"
#include <chrono>

namespace desktop {
namespace fs = std::filesystem;

static void SDLCALL chosen(void* opaque, const char* const* files, int) {
    auto* request = static_cast<Request*>(opaque);
    if (!files) request->error = "无法打开系统文件选择器";
    else for (auto p = files; *p; ++p) request->files.emplace_back(*p);
    SDL_Event event{};
    event.type = SDL_EVENT_USER;
    event.user.data1 = request;
    if (!SDL_PushEvent(&event)) delete request;
}

void choose_files(SDL_Window* window, Request request) {
    static constexpr SDL_DialogFileFilter resources[] = {{"游戏资源", "dxa;zip"}};
    static constexpr SDL_DialogFileFilter recording[] = {{"录像", "rpy"}};
    static constexpr SDL_DialogFileFilter archives[] = {{"存档", "zip;dat;txt"}};
    static constexpr SDL_DialogFileFilter backup[] = {{"存档", "zip"}};
    const auto action = request.action;
    auto* result = new Request(std::move(request));
    if (action == Action::Download || action == Action::Export) {
        const bool replay = action == Action::Download;
        const auto name = replay ? fs::u8path(result->replay).filename().u8string() : "THkkd-saves.zip";
        SDL_ShowSaveFileDialog(chosen, result, window, replay ? recording : backup, 1, name.c_str());
    } else {
        const auto* filter = action == Action::Assets ? resources : action == Action::Restore ? archives : recording;
        SDL_ShowOpenFileDialog(chosen, result, window, filter, 1, nullptr, action != Action::Replay);
    }
}

Files::Files(fs::path root) : root_(std::move(root)), data_((root_ / "saves").u8string()) {}
Files::~Files() {
    cancel();
    if (job_.valid()) job_.wait();
}

void Files::start(Request request) {
    cancelled_ = false;
    progress_ = 0;
    job_ = std::async(std::launch::async, [this, request = std::move(request)] { return execute(request); });
}

bool Files::ready() const {
    return job_.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
}

Result Files::execute(const Request& request) {
    const auto& files = request.files;
    Result result{request.action};
    switch (request.action) {
    case Action::Assets:
        result.install = std::make_unique<thkkd::Installation>(root_ / "assets");
        result.error = result.install->prepare(files, [this] { return cancelled_.load(); },
            [this](int done, int total) { progress_ = done * 100 / total; });
        break;
    case Action::Replay:
        result.error = data_.import_replay(files.front(), result.replay);
        break;
    case Action::Restore:
        result.error = data_.import_saves(files);
        break;
    case Action::Export:
    case Action::Download: {
        auto dest = fs::u8path(files.front());
        if (!dest.has_extension()) dest += request.action == Action::Download ? ".rpy" : ".zip";
        auto temp = dest;
        temp += "." + std::to_string(SDL_GetTicksNS()) + ".tmp";
        std::error_code ec;
        if (request.action == Action::Export) result.error = data_.export_zip(temp.u8string(), result.skipped);
        else fs::copy_file(root_ / "saves" / fs::u8path(request.replay), temp, ec);
        if (result.error.empty() && !ec) fs::rename(temp, dest, ec);
        if (ec) {
            fs::remove(temp, ec);
            result.error = "无法导出，请检查目标位置和可用空间";
        }
        break;
    }
    case Action::Erase: {
        std::error_code ec;
        fs::remove(root_ / "saves" / fs::u8path(request.replay), ec);
        if (ec) result.error = "无法删除录像";
        break;
    }
    default: break;
    }
    return result;
}
}
