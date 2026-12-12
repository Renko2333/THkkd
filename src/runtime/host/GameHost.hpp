#pragma once
#include "runtime/host/PlatformBackend.hpp"
#include "runtime/input/DirectMovement.hpp"
#define update_replay_gameplay_movement direct_update_replay_gameplay_movement
#include "GamePlatformServices.hpp"
#undef update_replay_gameplay_movement
#include "runtime/input/DirectInput.hpp"
#include "runtime/render/NativeDisplayRuntime.hpp"
#include "runtime/render/NativeHotRender.hpp"
#include <fstream>
#include <map>
#include <memory>
#include <string>

namespace kaikeidou {

class GameHost final : public GamePlatformServices, public ApplicationStartupServices {
    using Bytes = std::vector<std::uint8_t>;
    std::string save_root_;
    IPlatformBackend* backend_ = nullptr;
    std::fstream save_file_;
    std::map<U, std::fstream> files_, config_files_;
    std::map<U, std::string> recording_paths_;
    std::map<U, std::string> config_write_paths_;
    std::string save_write_path_;
    U next_handle_ = 0x70000000u, next_allocation_ = 0x2000000u;
    NativeDisplayCtx native_ctx_{};
    MotionTracker motion_{};
    bool ctx_bound_ = false;
    bool rendering_snapshot_ = false, suppress_drawing_ = false;

    bool try_data_path(std::string_view name, std::string& out_path) const;
    bool try_memory_string(U address, std::string& text) const;
    void ensure_ctx_bound();
    void draw_scene(U entry);
    std::int32_t call_backend(const MenuSceneRequest& r) const;

public:
    unsigned frames = 0;
    bool exiting = false;
    bool high_refresh = false;
    bool always_hitbox = false;
    RenderQueue& render_queue;
    DirectMotionState& direct_motion;
    std::string replay_override;

    GameHost(GameState& state, std::string save_root, IPlatformBackend* backend);

    using GamePlatformServices::invoke;
    MenuScenePlatformResult invoke(const MenuSceneRequest&, MenuReplayFormatMemory* = nullptr) override;
    ApplicationStartupPlatformResult invoke(const ApplicationStartupRequest&) override;
    CombinedGameHostPlatform combined_platform() {
        return {*this, *this, pause_platform(), *this, *this, *this};
    }

    bool open(std::string_view name, bool writing) override;
    std::size_t read(std::uint8_t* dst, std::size_t size) override;
    void write(const std::uint8_t* src, std::size_t size) override;
    void close() override;

    void begin_gameplay() override;
    void present_gameplay() override;
    void finish_gameplay() override { suppress_drawing_ = false; }
};

extern DirectMotionState* g_active_direct_motion;
RenderQueue& shared_render_queue();
DirectMotionState& shared_direct_motion();

} // namespace kaikeidou
