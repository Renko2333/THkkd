#include "native/NativeBackend.hpp"
#include "native/audio/AudioEngine.hpp"
#include "runtime/host/GameRunner.hpp"
#include "runtime/resources/DxaArchive.hpp"
#include "native/graphics/GlesRenderer.hpp"
#include "native/text/TextAtlas.hpp"
#include "TouchInput.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_system.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android/log.h>
#include <jni.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "THkkd", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "THkkd", __VA_ARGS__)

#include "Bridge.hpp"
using namespace bridge;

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
int SDL_main(int /*argc*/, char* /*argv*/[]) {
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "1");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        LOGE("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 0);

    SDL_Window* window = SDL_CreateWindow(
        "東方海恵堂",
        1280, 720,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_FULLSCREEN);
    if (!window) {
        LOGE("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext gl_ctx = SDL_GL_CreateContext(window);
    if (!gl_ctx) {
        LOGE("SDL_GL_CreateContext failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_GL_MakeCurrent(window, gl_ctx);
    SDL_GL_SetSwapInterval(1);

    while (!g_bridge.env_ready.load(std::memory_order_acquire)) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                SDL_GL_DestroyContext(gl_ctx);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return 0;
            }
        }
        SDL_Delay(16);
    }

    AAssetManager* asset_mgr = nullptr;
    std::string assets_dir;
    std::string saves_dir;
    {
        std::lock_guard<std::mutex> lk(g_bridge.mu);
        asset_mgr = g_bridge.asset_mgr;
        assets_dir = g_bridge.assets_dir;
        saves_dir = g_bridge.saves_dir;
    }

    thkkd::TextAtlas text_atlas;
    const std::vector<const char*> system_fonts = {
        "/system/fonts/NotoSansCJK-Regular.ttc",
        "/system/fonts/NotoSansSC-Regular.otf",
        "/system/fonts/DroidSansFallback.ttf",
        "/system/fonts/Roboto-Regular.ttf",
    };
    std::vector<std::uint8_t> fallback;
    read_asset_bytes(asset_mgr, "fonts/unifont.otf", fallback);
    if (!text_atlas.load_fonts(system_fonts, std::move(fallback))) {
        LOGE("Failed loading fonts");
    }

    thkkd::GlesRenderer renderer;
    if (!renderer.init(&text_atlas)) {
        LOGE("GlesRenderer init failed");
        SDL_GL_DestroyContext(gl_ctx);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    int win_w = 1280, win_h = 720;
    SDL_GetWindowSizeInPixels(window, &win_w, &win_h);

    thkkd::AudioEngine audio;
    audio.init();

    thkkd::AssetStore assets(assets_dir);
    kaikeidou::GameRunner core;
    thkkd::NativeBackend platform(core, assets, renderer, text_atlas, audio);
    thkkd::TouchInput input;
    input.set_screen_size(win_w, win_h);
    input.set_config_path(saves_dir + "/touch_layout.cfg");
    input.load_config();
    renderer.set_screen_size(win_w, win_h, input.viewport());

    bool game_started = false;
    bool background = false;
    bool suspended = false;

    auto try_boot_game = [&]() {
        platform.clear_runtime_resources();
        core.stop();
        renderer.invalidate_serial();
        game_started = false;

        if (!assets.is_ready() || !assets.load_index()) {
            return false;
        }
        core.set_high_refresh(g_bridge.opt_high_refresh.load(std::memory_order_acquire));
        core.set_always_hitbox(g_bridge.opt_always_hitbox.load(std::memory_order_acquire));
        audio.set_music_enabled(g_bridge.opt_music.load(std::memory_order_acquire));
        input.set_touch_sensitivity(static_cast<float>(g_bridge.opt_sensitivity.load(std::memory_order_acquire)));

        if (core.start(saves_dir, &platform) != 0) {
            LOGE("GameRunner start failed: %s", core.last_error().c_str());
            return false;
        }
        game_started = true;
        return true;
    };

    if (!try_boot_game()) {
        call_java_activity_void("promptImportFromNative");
    }

    using Clock = std::chrono::steady_clock;
    constexpr std::uint64_t kStepNs = 1000000000ull / 60ull;
    auto prev_time = Clock::now();
    std::uint64_t accum_ns = 0;

    int fps_frames = 0;
    auto fps_timer = Clock::now();
    char fps_str[32]{};

    bool running = true;
    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT || ev.type == SDL_EVENT_TERMINATING) {
                running = false;
                break;
            }
            if (ev.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED || ev.type == SDL_EVENT_WINDOW_RESIZED) {
                SDL_GetWindowSizeInPixels(window, &win_w, &win_h);
                input.set_screen_size(win_w, win_h);
                renderer.set_screen_size(win_w, win_h, input.viewport());
            } else if (ev.type == SDL_EVENT_WILL_ENTER_BACKGROUND) {
                background = true;
            } else if (ev.type == SDL_EVENT_DID_ENTER_FOREGROUND || ev.type == SDL_EVENT_WINDOW_RESTORED) {
                background = false;
            } else if (ev.type == SDL_EVENT_RENDER_DEVICE_RESET) {
                if (SDL_GLContext cur = SDL_GL_GetCurrentContext()) {
                    gl_ctx = cur;
                }
                renderer.init(&text_atlas);
                renderer.set_screen_size(win_w, win_h, input.viewport());
                g_bridge.reload_game.store(true, std::memory_order_release);
            }
            input.handle_event(ev);
        }
        if (!running) break;

        if (g_bridge.edit_layout_req.exchange(false)) input.set_edit_mode(true);
        const bool editing = input.edit_mode() && !background;
        const bool paused = background || g_bridge.modal.load() || editing;
        if (paused != suspended) {
            suspended = paused;
            input.clear_transient();
            if (paused) platform.suspend_media();
            else {
                if (auto cur = SDL_GL_GetCurrentContext()) gl_ctx = cur;
                else SDL_GL_MakeCurrent(window, gl_ctx);
                SDL_GL_SetSwapInterval(1);
                renderer.invalidate_serial();
                platform.resume_media();
                prev_time = Clock::now();
                accum_ns = 0;
            }
        }
        if (paused) {
            if (editing && game_started) {
                renderer.present(core.render_queue(), 0.f,
                    [&](std::uint32_t h, int ds) { return platform.resolve_font(h, ds); },
                    input.overlay_visuals(false), nullptr);
                SDL_GL_SwapWindow(window);
            }
            SDL_Delay(12);
            continue;
        }

        if (g_bridge.reload_game.exchange(false, std::memory_order_acq_rel)) {
            if (!try_boot_game()) call_java_activity_void("promptImportFromNative");
            prev_time = Clock::now();
            accum_ns = 0;
        }

        if (input.consume_menu_sheet_request()) {
            g_bridge.modal.store(true);
            call_java_activity_void("showNativeMenuFromNative");
            continue;
        }

        if (g_bridge.settings_dirty.exchange(false)) {
            core.set_high_refresh(g_bridge.opt_high_refresh.load());
            core.set_always_hitbox(g_bridge.opt_always_hitbox.load());
            audio.set_music_enabled(g_bridge.opt_music.load());
            input.set_touch_sensitivity(static_cast<float>(g_bridge.opt_sensitivity.load()));
            input.set_slow_toggle_mode(g_bridge.opt_slow_toggle.load());
            input.set_unlimited_touch(g_bridge.opt_unlimited_touch.load());
            input.set_double_tap_bomb(g_bridge.opt_double_tap_bomb.load());
        }
        const bool high_ref = core.high_refresh();

        if (!game_started) {
            glViewport(0, 0, win_w, win_h);
            glScissor(0, 0, win_w, win_h);
            glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            SDL_GL_SwapWindow(window);
            SDL_Delay(32);
            continue;
        }

        if (g_bridge.restart_stage.exchange(false, std::memory_order_acq_rel)) {
            if (!core.restart_stage()) call_java_activity_void("restartUnavailable");
            else renderer.invalidate_serial();
        }
        if (g_bridge.replay_pending.exchange(false)) {
            std::string replay_req;
            {
                std::lock_guard<std::mutex> lk(g_bridge.mu);
                if (!g_bridge.pending_replay_path.empty()) {
                    replay_req = std::move(g_bridge.pending_replay_path);
                    g_bridge.pending_replay_path.clear();
                }
            }
            if (!replay_req.empty()) {
                if (core.open_replay(replay_req) != 0) call_java_activity_void("replayFailed");
                else {
                    input.clear_transient();
                    renderer.invalidate_serial();
                }
            }
        }

        const auto now = Clock::now();
        const std::uint64_t elapsed_ns = static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(now - prev_time).count());
        prev_time = now;
        accum_ns = std::min<std::uint64_t>(accum_ns + elapsed_ns, kStepNs * 4ull);

        bool stepped = false;
        while (accum_ns >= kStepNs) {
            accum_ns -= kStepNs;
            const std::uint32_t os = core.read_word(0xa8ce58u);
            const bool instg = (os == 100u);
            const bool notp = (core.read_word(0xa78e2cu) == 0u);
            const bool indlg = (core.read_word(0xa73060u) != 0u);
            const bool gp = instg && notp && !indlg;
            const bool dlg = instg && notp && indlg;
            const bool rep = (core.read_word(0xb4310cu) != 0u);
            input.sync_to_core(core.direct_input(), gp, dlg, rep);
            const int sr = core.step();
            if (sr != 0) {
                if (sr > 0) {
                    running = false;
                } else {
                    LOGE("Core step error: %s", core.last_error().c_str());
                    game_started = false;
                    platform.suspend_media();
                    call_java_activity_void("gameFailed");
                }
                break;
            }
            stepped = true;
        }
        if (!running) break;

        if (!game_started) continue;
        const std::uint32_t cur_os = core.read_word(0xa8ce58u);
        const bool cur_instg = (cur_os == 100u);
        const bool cur_notp = (core.read_word(0xa78e2cu) == 0u);
        const bool cur_indlg = (core.read_word(0xa73060u) != 0u);
        const bool is_gameplay = cur_instg && cur_notp && !cur_indlg;
        const bool is_dialogue = cur_instg && cur_notp && cur_indlg;
        const bool is_replaying = (core.read_word(0xb4310cu) != 0u);
        input.set_scene_flags(is_gameplay, is_dialogue, is_replaying);

        if (high_ref || stepped) {
            platform.sync_videos();
            const float extra = high_ref
                ? static_cast<float>(static_cast<double>(accum_ns) / static_cast<double>(kStepNs))
                : 0.0f;

            const auto& buttons = input.overlay_visuals(is_gameplay);
            const char* fps_ptr = (core.render_header().fps_shown != 0 && fps_str[0] != '\0') ? fps_str : nullptr;
            renderer.present(
                core.render_queue(),
                extra,
                [&](std::uint32_t h, int ds) { return platform.resolve_font(h, ds); },
                buttons,
                fps_ptr);
            SDL_GL_SwapWindow(window);

            ++fps_frames;
            const auto dt_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - fps_timer).count();
            if (dt_ms >= 250) {
                const double fps_val = static_cast<double>(fps_frames) * 1000.0 / static_cast<double>(dt_ms);
                std::snprintf(fps_str, sizeof(fps_str), "%.1fFPS", fps_val);
                fps_frames = 0;
                fps_timer = now;
            }
            if (!high_ref) {
                // Keep 60Hz logic & render cadence on high-refresh panels without busy spinning
                const auto spent_ns = static_cast<std::uint64_t>(
                    std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - now).count());
                if (spent_ns < kStepNs - 1500000ull) {
                    SDL_Delay(static_cast<Uint32>((kStepNs - spent_ns) / 1000000ull));
                }
            }
        } else {
            SDL_Delay(2);
        }
    }

    platform.clear_runtime_resources();
    core.stop();
    input.close_gamepads();
    audio.shutdown();
    renderer.shutdown();
    SDL_GL_DestroyContext(gl_ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
