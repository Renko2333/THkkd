#pragma once
#include <android/asset_manager.h>
#include <jni.h>
#include <atomic>
#include <mutex>
#include <string>

namespace bridge {
struct SharedBridge {
    std::atomic<bool> settings_dirty{true};
    std::atomic<bool> replay_pending{false};
    std::atomic<bool> modal{false};
    std::atomic<bool> cancel_import{false};
    std::mutex mu;
    AAssetManager* asset_mgr = nullptr;
    jobject global_asset_mgr_ref = nullptr;
    std::string assets_dir;
    std::string saves_dir;

    std::atomic<bool> env_ready{false};
    std::atomic<bool> reload_game{false};
    std::atomic<bool> restart_stage{false};
    std::atomic<bool> edit_layout_req{false};

    std::atomic<bool> opt_high_refresh{true};
    std::atomic<bool> opt_always_hitbox{true};
    std::atomic<bool> opt_music{true};
    std::atomic<int> opt_sensitivity{100};
    std::atomic<bool> opt_slow_toggle{true};
    std::atomic<bool> opt_unlimited_touch{true};
    std::atomic<bool> opt_double_tap_bomb{true};

    std::string pending_replay_path;
};

extern SharedBridge g_bridge;
void call_java_activity_void(const char* method_name);
}
