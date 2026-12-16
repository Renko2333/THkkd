#pragma once
#include "simulation/BattleActions.hpp"
#include "storage/ProgressStore.hpp"
#include "game/session/PlatformBackend.hpp"
#include "game/replay/Replay.hpp"
#include "game/input/DirectMovement.hpp"
#include "GameState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "presentation/audio/MusicController.hpp"
#include "game/input/DirectInput.hpp"
#include "presentation/render/RenderQueue.hpp"
#include "presentation/render/MotionTracker.hpp"
#include <memory>
#include <string>

namespace kaikeidou {

class GameHost final : public BattleEvents, public MusicPresentationServices {
    using U = std::uint32_t;
    GameState& world_;
    const std::vector<std::uint8_t>& samples_;
    ProgressStore progress_;
    IPlatformBackend& backend_;
    struct VideoClock {
        U origin = 0;
        bool playing = false, loaded = false;
    };
    std::array<VideoClock, movieLayers.size()> movies_{};
    U music_start_ = 0;
    MotionTracker motion_{};

public:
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
    std::vector<std::uint8_t> trainingData() { return backend_.trainingData(); }
    void reset_media() {
        for (auto& movie : movies_) {
            movie.origin = 0;
            movie.playing = false;
        }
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
             DirectMotionState& input, const std::vector<std::uint8_t>& samples);

    U physical_input_count(U binding) const { return world_.scene.logical_input[binding]; }
    int input_count(U binding) const {
        if (!world_.replay.mode) return static_cast<int>(physical_input_count(binding));
        const auto bit = binding == 11 ? 7u : binding;
        return (world_.input.recorded >> bit) & 1u;
    }
    U text_width(U font, std::string_view text) { return backend_.textWidth(font, text); }
    U platform_random(U maximum);
    void resetScenery();
    void enterTitle() { resetScenery(); }
    void bindLayer(unsigned index, Scenery image);
    U meshImage(Scenery image) const { return world_.assets.backdrop(image); }
    void openMovie(MovieSlot slot, VideoClip clip);
    void closeMovie(MovieSlot slot) override;
    void playMovie(MovieSlot slot, bool restart) override;
    void pauseMovie(MovieSlot slot) override;
    void restoreScenery();
    void setViewport(const std::array<U, 16>& matrix) override;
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
    void playEffect(SoundCue cue) { backend_.playSound(world_.assets.sounds[static_cast<unsigned>(cue)],1,true); }
    void drawLine(U x1, U y1, U x2, U y2, U color, U width) override;
    void drawCircle(U x, U y, U radius, U color, U fill) override;
    void drawPixel(U x, U y, U color) override {
        if (!skip_pixels) render_queue.draw_pixel(x, y, color);
    }
    bool loadProgress() { return progress_.load(world_.savedata); }
    void saveProgress();
    bool flushProgress() { return progress_.flush(); }
    void load_assets();
    void present_gameplay();
    void movePlayer() override;
    void present() override {
        world_.title.advance();
        present_gameplay();
    }
    void advanceMusic() override;
    void startTitle() override { world_.title.start(); }
    void playMusic(U track, U mode) override { play_track(track, mode); }
    void stopMusic() override { stop_sound(world_.music.audio_handle); }
    void pauseBackground() override;
    void controlMovies(bool restart) override;
    void changeStage() override;
    void announceSpell(SpellCard) override { pauseBackground(); }
    void recordSpell(bool timeout, bool captured) override;
    void stageCleared() override;
    void beginEnding(U character, bool continued) override;
    void returnToTitle() override;
};

} // namespace kaikeidou
