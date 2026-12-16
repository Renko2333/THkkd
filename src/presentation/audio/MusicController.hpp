#pragma once
#include "presentation/audio/TrackNames.hpp"
#include "presentation/audio/MusicState.hpp"
#include <array>

namespace kaikeidou {
class IPlatformBackend;

class MusicController {
    using U = std::uint32_t;
    MusicState& state_;
    IPlatformBackend& audio_;
    const U& volume_;
    std::array<U, std::size(tracks)> sources_{};
    U handle_ = 0;
    bool training_ = false;
    bool paused_ = false;

    void start(U track, bool announce);

public:
    MusicController(MusicState& state, IPlatformBackend& audio, const U& volume)
        : state_(state), audio_(audio), volume_(volume) {}

    void prepare();
    void start_session(bool liveTraining) {
        training_ = liveTraining;
        paused_ = false;
    }
    U handle() const { return handle_; }
    bool battle(U track, bool announce);
    void menu(U track) { start(track, false); }
    void pause();
    void resume();
    void restore(U track, bool restorePosition);
    void updateVolume();
};
}
