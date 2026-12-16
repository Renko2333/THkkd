#pragma once
#include "simulation/Position.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include <array>

namespace kaikeidou {
struct DialogueFields {
    std::uint32_t mode = 0, elapsed = 0, line = 0, wait = 0, speaker = 0;
    std::array<std::uint32_t, 3> players{}, opponents{}, playerFaces{}, opponentFaces{};
    std::uint32_t activePlayer = 0;
    std::array<Position, 3> left{};
    std::uint64_t leftOffset = 0;
    std::array<Position, 3> right{};
    std::uint64_t rightOffset = 0, rightScale = 0;

    bool playerGroup() const { return players[0] == 3; }
    bool opponentGroup() const { return speaker == 4 ? opponents[0] != 7 : opponents[0] == 8; }
};
static_assert(sizeof(DialogueFields) == 192);

struct DialogueState {
    DialogueFields fields;
    std::uint32_t titleTicks = 0, titleOpacity = 0;
};

inline void initialize_dialogue(DialogueState& state, std::uint32_t mode) noexcept {
    using crt_sse2::bits;
    auto& f = state.fields;
    f.mode = mode;
    f.line = 1;
    f.elapsed = f.wait = f.speaker = 0;
    f.players.fill(0xffffffffu);
    f.opponents.fill(0xffffffffu);
    f.playerFaces[0] = f.opponentFaces[0] = 0;
    f.left[0] = {0, bits(348.0)};
    f.right[0] = {bits(384.0), bits(408.0)};
    f.leftOffset = f.rightOffset = bits(999.0);
    f.rightScale = bits(1.0);
    state.titleTicks = state.titleOpacity = 0;
}
}
