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

thkkd::GameOptions current_options() {
    std::lock_guard lock(g_bridge.mu);
    g_bridge.settings_dirty.store(false, std::memory_order_relaxed);
    return g_bridge.options;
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
    if (!game.initialize(current_options(), {
        "/system/fonts/NotoSansCJK-Regular.ttc", "/system/fonts/NotoSansSC-Regular.otf",
        "/system/fonts/DroidSansFallback.ttf", "/system/fonts/Roboto-Regular.ttf"
    }, std::move(fallback))) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Graphics initialization: %s", SDL_GetError());
        return 1;
    }

    bool background = false;
    if (!game.start()) call_java_activity_void("promptImportFromNative");
    for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_TERMINATING: return 0;
            case SDL_EVENT_WILL_ENTER_BACKGROUND: background = true; break;
            case SDL_EVENT_DID_ENTER_FOREGROUND:
            case SDL_EVENT_WINDOW_RESTORED: background = false; break;
            }
            if (!game.event(event)) {
                g_bridge.modal = true;
                call_java_activity_void("gameFailed");
            }
        }
        if (g_bridge.settings_dirty.load(std::memory_order_acquire)) game.configure(current_options());
        if (g_bridge.edit_layout_req.load() && g_bridge.edit_layout_req.exchange(false)) game.edit_layout();
        const bool editing = game.editing() && !background;
        const bool paused = background || g_bridge.modal.load() || editing;
        if (!game.suspend(paused)) {
            g_bridge.modal = true;
            call_java_activity_void("gameFailed");
            continue;
        }
        if (paused) {
            if (editing && game.running()) game.present_still();
            else SDL_Delay(12);
            continue;
        }
        if (g_bridge.reload_game.load() && g_bridge.reload_game.exchange(false) && !game.start()) {
            call_java_activity_void("promptImportFromNative");
        }
        if (game.wants_settings()) {
            g_bridge.modal = true;
            call_java_activity_void("showNativeMenuFromNative");
            continue;
        }
        if (!game.running()) {
            game.present_still();
            SDL_Delay(32);
            continue;
        }
        if (g_bridge.restart_stage.load() && g_bridge.restart_stage.exchange(false) && !game.restart()) {
            call_java_activity_void("restartUnavailable");
        }
        if (g_bridge.replay_pending.load()) {
            std::string path;
            {
                std::lock_guard lock(g_bridge.mu);
                g_bridge.replay_pending = false;
                path.swap(g_bridge.pending_replay_path);
            }
            if (!game.open_replay(path)) call_java_activity_void("replayFailed");
        }
        const int result = game.frame();
        if (result > 0) return 0;
        if (result < 0) {
            g_bridge.modal = true;
            call_java_activity_void("gameFailed");
        }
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
