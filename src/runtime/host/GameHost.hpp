#pragma once
#include "runtime/host/PlatformBackend.hpp"
#include "runtime/replay/Replay.hpp"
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
    struct ConfigFile {
        std::fstream stream;
        std::string write_path;
    };
    std::map<U, ConfigFile> config_files_;
    std::string save_write_path_;
    U next_handle_ = 0x70000000u;
    struct VideoClock { U origin = 0; bool playing = false; };
    std::array<VideoClock, MediaPosition::slots.size()> movies_{};
    U music_start_ = 0;
    MusicPresentationContext menu_music_{};
    bool converting_ = false;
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
    bool isolated = false;
    bool skip_pixels = false;
    bool silent = false;
    MediaPosition position() const;
    void position(const MediaPosition&);
    void reset_music_clock() { music_start_ = world_.replay.cursor; }
    void reset_media() { movies_ = {}; reset_music_clock(); }
    static constexpr U initial_seed = 0x6d2b79f5u;
    U platform_seed = initial_seed;
    void reset_motion() { motion_ = {}; }
    void sync_media(bool restore = true);
    void conversion_audio(bool enabled);
    void saved(const std::string& path) { if (backend_) backend_->on_file_saved(path.c_str()); }

    GameHost(GameState& state, std::string save_root, IPlatformBackend* backend);

    using GamePlatformServices::invoke;
    MenuScenePlatformResult invoke(const MenuSceneRequest&, MenuReplayFormatMemory* = nullptr) override;
    ApplicationStartupPlatformResult invoke(const ApplicationStartupRequest&) override;
    void close_config(U handle);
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

RenderQueue& shared_render_queue();

} // namespace kaikeidou
