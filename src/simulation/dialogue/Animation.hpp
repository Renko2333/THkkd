#pragma once
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/dialogue/State.hpp"
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue {
inline std::uint64_t sum(std::uint64_t a, std::uint64_t b, unsigned precision) {
    using namespace binary_float;
    return to_binary64(add(binary64(a), binary64(b), precision));
}
inline std::uint64_t difference(std::uint64_t a, std::uint64_t b, unsigned precision) {
    return sum(a, b ^ fp::signMask, precision);
}

inline void move(Position& position, unsigned speaker, bool right, unsigned precision) {
    using fp::bits;
    const auto x = fp::real(position.x);
    bool change = speaker == 3;
    if (speaker == 1)
        change = x < (right ? 344.0 : 80.0);
    else if (speaker == 2)
        change = x > (right ? 304.0 : 40.0);
    else if (speaker == 4)
        change = right ? x < 454.0 : x > -70.0;
    if (!change) return;
    const auto dx = bits(speaker == 3 ? 15.0 : 5.0);
    const auto dy = bits(speaker == 3 ? 12.0 : 4.0);
    const bool addX = right ? speaker != 2 : speaker == 1;
    const bool addY = right ? speaker != 2 : speaker != 1;
    position.x = addX ? sum(position.x, dx, precision) : difference(position.x, dx, precision);
    position.y = addY ? sum(position.y, dy, precision) : difference(position.y, dy, precision);
}

inline void animatePortraits(DialogueFields& f, unsigned precision) {
    if (!f.speaker) return;
    const auto left = [&] {
        if (f.players[0] == keep) return;
        if (f.playerGroup())
            for (unsigned i : {2u, 1u})
                if (f.players[i] != keep) move(f.left[i], f.speaker, false, precision);
        move(f.left[0], f.speaker, false, precision);
    };
    const auto right = [&] {
        if (f.opponents[0] == keep) return;
        if (f.opponentGroup())
            for (unsigned i : {2u, 1u})
                if (f.opponents[i] != keep) move(f.right[i], f.speaker, true, precision);
        move(f.right[0], f.speaker, true, precision);
    };
    if (f.speaker == 1) {
        right();
        left();
    } else {
        left();
        right();
    }
}

inline void show(DialogueState& state, const Line& line) {
    using fp::bits;
    auto& f = state.fields;
    switch (line.cue) {
    case Cue::None: break;
    case Cue::Player:
        if (line.portrait != keep) f.players[0] = line.portrait;
        f.speaker = 1;
        f.playerFaces[0] = line.expression;
        break;
    case Cue::Boss:
        if (line.portrait != keep) f.opponents[0] = line.portrait;
        f.speaker = 2;
        f.opponentFaces[0] = line.expression;
        break;
    case Cue::Exit: f.speaker = 3; break;
    case Cue::Wait: f.wait = line.event == Event::Stage1 ? 85u : line.event == Event::Stage2 ? 64u : 128u; break;
    case Cue::BossText:
    case Cue::Bubble: f.speaker = 2; break;
    case Cue::DimBoss:
        f.wait = 64;
        f.speaker = 4;
        f.opponentFaces[0] = 4;
        break;
    case Cue::SplitBoss:
        f.opponents[0] = 8;
        f.wait = 52;
        f.rightOffset = bits(-100.0);
        break;
    case Cue::FirstBossEnter:
    case Cue::FirstBoss:
    case Cue::SecondBossEnter:
    case Cue::SecondBoss: {
        const auto i = (line.cue == Cue::FirstBossEnter || line.cue == Cue::FirstBoss) ? 1 : 2;
        const bool enter = line.cue == Cue::FirstBossEnter || line.cue == Cue::SecondBossEnter;
        if (enter) f.wait = 1;
        f.speaker = 2;
        f.opponents[i] = 7;
        f.opponentFaces[i] = 0;
        if (enter) f.right[i] = {bits(384.0), bits(408.0)};
        break;
    }
    case Cue::SplitPlayer:
        f.wait = 64;
        f.players[0] = 3;
        f.speaker = 4;
        f.activePlayer = line.portrait;
        f.playerFaces[0] = 4;
        f.leftOffset = 0;
        break;
    case Cue::FirstPlayerEnter:
    case Cue::FirstPlayer:
    case Cue::SecondPlayerEnter:
    case Cue::SecondPlayer: {
        const auto i = (line.cue == Cue::FirstPlayerEnter || line.cue == Cue::FirstPlayer) ? 1 : 2;
        const bool enter = line.cue == Cue::FirstPlayerEnter || line.cue == Cue::SecondPlayerEnter;
        if (enter) f.wait = 1;
        f.players[i] = line.portrait;
        f.speaker = 1;
        f.activePlayer = line.portrait;
        f.playerFaces[i] = 0;
        if (enter) f.left[i] = {0, bits(408.0)};
        break;
    }
    case Cue::LeadSpeak:
    case Cue::FirstSpeak:
    case Cue::SecondSpeak:
        f.speaker = 1;
        f.activePlayer = line.portrait;
        f.playerFaces[line.cue == Cue::LeadSpeak ? 0 : line.cue == Cue::FirstSpeak ? 1 : 2] = line.expression;
        break;
    case Cue::DimGroup:
        f.wait = 240;
        f.speaker = 4;
        break;
    case Cue::BossGroup:
        f.speaker = 2;
        f.opponentFaces.fill(3);
        break;
    }
}
}
