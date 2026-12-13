#pragma once
#include "native/application/Options.hpp"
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

    thkkd::GameOptions options{};
    std::string pending_replay_path;
};

extern SharedBridge g_bridge;
void call_java_activity_void(const char* method_name);
}
