#pragma once
#include "game/session/PlatformBackend.hpp"
#include "game/replay/Replay.hpp"
#include "game/input/DirectMovement.hpp"
#include "GameState.hpp"
#include "core/math/GameMath.hpp"
#include "core/stages/StageBackgroundServices.hpp"
#include "presentation/audio/MusicController.hpp"
#include "game/input/DirectInput.hpp"
#include "presentation/render/NativeDisplayRuntime.hpp"
#include "presentation/render/MotionTracker.hpp"
#include <fstream>
#include <memory>
#include <string>

namespace kaikeidou {

class GameHost final : public SaveIO, public StageBackgroundServices, public MusicPresentationServices {
    using U = std::uint32_t;
    GameState& world_;
    std::string save_root_;
    IPlatformBackend& backend_;
    std::fstream save_file_;
    std::string save_write_path_;
    struct VideoClock {
        U origin = 0;
        bool playing = false;
    };
    std::array<VideoClock, MediaPosition::slots.size()> movies_{};
    U music_start_ = 0;
    NativeDisplayCtx native_ctx_{};
    MotionTracker motion_{};
    bool ctx_bound_ = false;

    bool try_data_path(std::string_view name, std::string& out_path) const;
    void ensure_ctx_bound();

public:
    GameStartEntryMemory* memory = nullptr;
    RecoveredGameMath math;
    unsigned frames = 0;
    bool exiting = false;
    bool high_refresh = false;
    bool always_hitbox = false;
    RenderQueue& render_queue;
    DirectMotionState& direct_motion;
    MusicController music;
    void play_track(U track, U mode) { music.request(track, mode); }
    bool isolated = false;
    bool skip_pixels = false;
    bool silent = false;
    MediaPosition position() const;
    void position(const MediaPosition&);
    void reset_music_clock() { music_start_ = world_.replay.cursor; }
    void reset_media() {
        movies_ = {};
        reset_music_clock();
    }
    static constexpr U initial_seed = 0x6d2b79f5u;
    U platform_seed = initial_seed;
    void reset_motion() { motion_ = {}; }
    void sync_media(bool restore = true);
    void sync_video();
    void finish_frame();
    void saved(const std::string& path) { backend_.on_file_saved(path.c_str()); }

    GameHost(GameState& state, std::string save_root, IPlatformBackend& backend, RenderQueue& queue,
             DirectMotionState& input);

    U physical_input_count(U binding) const { return world_.scene.logical_input[binding]; }
    int input_count(U binding) const {
        if (!world_.replay.mode) return static_cast<int>(physical_input_count(binding));
        const auto bit = binding == 11 ? 7u : binding;
        return (world_.fire.replay_buttons >> bit) & 1u;
    }
    U text_width(U font, std::string_view text) { return backend_.textWidth(font, text); }
    U platform_random(U maximum) override;
    U load_graph(std::string_view path, U) override { return backend_.loadGraph(path); }
    int delete_graph(U graph, U) override;
    int movie_seek(U handle, U position) override;
    int movie_play(U handle, U mode, U flag) override;
    int movie_pause(U handle, U) override;
    bool movie_playing(U handle) { return backend_.moviePlaying(handle); }
    int set_viewport_matrix(const std::array<U, 16>& matrix) override;
    int set_create_sound_data_type(U) override { return 0; }
    int load_sound(std::string_view path, U, U) override { return static_cast<int>(backend_.loadSound(path)); }
    int delete_sound(U handle, U) override {
        backend_.releaseSound(handle);
        return 0;
    }
    int stop_sound(U handle) override {
        backend_.stopSound(handle);
        return 0;
    }
    int set_volume(U volume, U handle) override {
        backend_.setVolume(handle, volume);
        return 0;
    }
    int play_sound(U handle, U type, U restart) override;
    bool sound_playing(U handle) { return backend_.soundPlaying(handle); }
    U draw_line(U x1, U y1, U x2, U y2, U color, U width);
    U draw_circle(U x, U y, U radius, U color, U fill);
    void draw_pixel(U x, U y, U color) {
        if (!skip_pixels) render_queue.draw_pixel(x, y, color);
    }
    bool open(std::string_view name, bool writing) override;
    std::size_t read(std::uint8_t* dst, std::size_t size) override;
    void write(const std::uint8_t* src, std::size_t size) override;
    void close() override;

    void load_assets();
    void present_gameplay();
};

} // namespace kaikeidou
