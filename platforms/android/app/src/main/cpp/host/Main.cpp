#include "Bridge.hpp"
#include "native/application/GameSession.hpp"
#include <SDL3/SDL_main.h>
#include <android/asset_manager.h>

using namespace bridge;

namespace {
bool read_asset_bytes(AAssetManager* mgr, const char* asset_path, std::vector<std::uint8_t>& out) {
    if (!mgr) return false;
    AAsset* asset = AAssetManager_open(mgr, asset_path, AASSET_MODE_BUFFER);
    if (!asset) return false;
    const off_t sz = AAsset_getLength(asset);
    if (sz <= 0) {
        AAsset_close(asset);
        return false;
    }
    out.resize(static_cast<std::size_t>(sz));
    const int rd = AAsset_read(asset, out.data(), static_cast<std::size_t>(sz));
    AAsset_close(asset);
    return rd == sz;
}

int run(SDL_Window* window) {
    while (!g_bridge.env_ready.load(std::memory_order_acquire)) {
        SDL_Event event;
        if (SDL_WaitEventTimeout(&event, 16) && event.type == SDL_EVENT_QUIT) return 0;
    }
    AAssetManager* manager;
    std::string assets, saves;
    {
        std::lock_guard lock(g_bridge.mu);
        manager = g_bridge.asset_mgr;
        assets = g_bridge.assets_dir;
        saves = g_bridge.saves_dir;
    }
    std::vector<std::uint8_t> fallback;
    read_asset_bytes(manager, "fonts/unifont.otf", fallback);
    thkkd::GameSession game(window, assets, saves);
    if (!game.initialize({
        "/system/fonts/NotoSansCJK-Regular.ttc", "/system/fonts/NotoSansSC-Regular.otf",
        "/system/fonts/DroidSansFallback.ttf", "/system/fonts/Roboto-Regular.ttf"
    }, std::move(fallback))) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Graphics initialization: %s", SDL_GetError());
        return 1;
    }

    using Action = kaikeidou::HostAction;
    Action pending = Action::None;
    std::string message, path;
    auto select = [&](Action action) {
        if (choose_document(action, path)) pending = action;
        else message = "无法打开文件选择器";
    };
    bool background = false;
    game.start();
    for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_TERMINATING:
                g_bridge.cancel_import = true;
                return 0;
            case SDL_EVENT_WILL_ENTER_BACKGROUND: background = true; break;
            case SDL_EVENT_DID_ENTER_FOREGROUND:
            case SDL_EVENT_WINDOW_RESTORED: background = false; break;
            case SDL_EVENT_USER: {
                bool reload;
                std::string replay;
                std::vector<std::string> legacy;
                {
                    std::lock_guard lock(g_bridge.mu);
                    reload = g_bridge.reload;
                    replay.swap(g_bridge.replay);
                    legacy.swap(g_bridge.legacy);
                    message = std::move(g_bridge.message);
                }
                if (message == "已取消") message.clear();
                if (reload) {
                    if (!game.start()) message = "无法载入游戏资源";
                    else if (pending == Action::ImportSaves) {
                        pending = Action::None;
                        game.restored(std::move(legacy));
                        continue;
                    }
                }
                pending = Action::None;
                if (game.running()) game.complete(std::move(message),std::move(replay));
                continue;
            }
            }
            if (pending != Action::None) {
                if (pending == Action::Assets && game.import_pressed(event,true)) g_bridge.cancel_import = true;
            } else if (!game.running() && game.import_pressed(event)) select(Action::Assets);
            else if (!game.running() && event.type == SDL_EVENT_KEY_DOWN &&
                     (event.key.scancode == SDL_SCANCODE_AC_BACK || event.key.scancode == SDL_SCANCODE_ESCAPE ||
                      event.key.scancode == SDL_SCANCODE_X)) return 0;
            else if (!game.event(event)) return 1;
        }
        const bool paused = background || pending != Action::None || game.editing() || !game.running();
        if (!game.suspend(paused)) return 1;
        if (background) { SDL_Delay(20); continue; }
        if (pending != Action::None) {
            const bool assets = pending == Action::Assets;
            const char* title = assets ? "正在导入资源" : pending == Action::ExportSaves ||
                pending == Action::ExportReplay ? "正在导出" : "正在读取文件";
            game.present_import(title,g_bridge.progress,assets);
            SDL_Delay(16);
            continue;
        }
        if (!game.running()) {
            game.present_import(message);
            SDL_Delay(24);
            continue;
        }
        if (game.editing()) {
            game.present_still();
            continue;
        }
        const int result = game.frame();
        if (result > 0) return 0;
        if (result < 0) message = "运行中断，请重新选择资源";
        const auto action = game.take_action(path);
        if (action != Action::None) select(action);
    }
}
}

int SDL_main(int, char*[]) {
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "1");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) return 1;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 0);

    SDL_Window* window = SDL_CreateWindow("東方海恵堂", 1280, 720,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_FULLSCREEN);
    const int result = window ? run(window) : 1;
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
    return result;
}
