#pragma once
#include "runtime/menu/Settings.hpp"
#include <android/asset_manager.h>
#include <jni.h>
#include <atomic>
#include <mutex>
#include <string>

namespace bridge {
struct SharedBridge {
    std::mutex mu;
    AAssetManager* asset_mgr = nullptr;
    jobject global_asset_mgr_ref = nullptr;
    std::string assets_dir, saves_dir;
    std::atomic<bool> env_ready{false}, cancel_import{false};
    std::atomic<int> progress{0};
    std::string replay, message;
    std::vector<std::string> legacy;
    bool reload = false;
};

extern SharedBridge g_bridge;
bool choose_document(kaikeidou::HostAction action, const std::string& path);
}
