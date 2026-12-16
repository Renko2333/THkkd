#include "presentation/audio/MusicController.hpp"
#include "presentation/audio/TrackNames.hpp"
#include "game/session/PlatformBackend.hpp"

namespace kaikeidou {
void MusicController::start(U track, bool announce) {
    if (handle_) audio_.stopSound(handle_);
    if (track != state_.current_track) {
        if (handle_) audio_.releaseSound(handle_);
        if (announce) state_.banner.announce(track);
        handle_ = audio_.loadSound(tracks[track].file);
        updateVolume();
    }
    audio_.playSound(handle_, 3, true);
    state_.current_track = track;
    paused_ = false;
}

bool MusicController::battle(U track, bool announce) {
    if (training_) {
        if (track == 17) return false;
        if (track == state_.current_track) {
            state_.banner.announce(track);
            return false;
        }
    }
    start(track, announce);
    return true;
}

void MusicController::pause() {
    audio_.stopSound(handle_);
    paused_ = true;
}

void MusicController::resume() {
    if (!paused_) return;
    audio_.playSound(handle_, 3, false);
    paused_ = false;
}

void MusicController::restore(U track, bool restorePosition) {
    if (training_ && (!track || state_.current_track == track)) {
        resume();
        return;
    }
    if (state_.current_track != track || restorePosition)
        start(track, false);
    else
        resume();
}

void MusicController::updateVolume() {
    audio_.setVolume(handle_, soundVolume(volume_));
}
}
