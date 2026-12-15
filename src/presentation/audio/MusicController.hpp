#pragma once
#include "core/shared/MusicPresentation.hpp"

namespace kaikeidou {
class MusicController {
public:
    MusicController(MusicPresentationContext& state, MusicPresentationServices& audio,
                    const std::uint32_t& volume, const std::uint32_t& screen, const std::uint32_t& scene)
        : state_(state), audio_(audio), volume_(volume), screen_(screen), scene_(scene) {}

    void start_session(bool live_training) {
        training_ = live_training;
        paused_ = false;
    }

    void request(std::uint32_t track, std::uint32_t restart) {
        if (training_) {
            if (track == 17) return;
            if (track == state_.current_track) {
                announce_music(state_.banner, track);
                return;
            }
        }
        switch_music(track, restart, state_, screen_, scene_, volume_, 24, audio_);
        paused_ = false;
    }

    void pause() {
        audio_.stop_sound(state_.audio_handle);
        paused_ = true;
    }

    void resume() {
        if (!paused_) return;
        audio_.play_sound(state_.audio_handle, 3, 0);
        paused_ = false;
    }

    void restore(std::uint32_t track, bool restore_position) {
        if (training_ && (!track || state_.current_track == track)) {
            resume();
            return;
        }
        if (state_.current_track != track || restore_position)
            switch_music(track, 1, state_, screen_, scene_, volume_, 24, audio_);
        else resume();
        paused_ = false;
    }

private:
    MusicPresentationContext& state_;
    MusicPresentationServices& audio_;
    const std::uint32_t& volume_;
    const std::uint32_t& screen_;
    const std::uint32_t& scene_;
    bool training_ = false;
    bool paused_ = false;
};
}
