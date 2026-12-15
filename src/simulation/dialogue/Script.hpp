#pragma once
#include <cstdint>
#include <string_view>

namespace kaikeidou::dialogue {
enum class Cue : std::uint8_t {
    None,
    Player,
    Boss,
    Exit,
    Wait,
    Bubble,
    BossText,
    DimBoss,
    SplitBoss,
    FirstBossEnter,
    FirstBoss,
    SecondBossEnter,
    SecondBoss,
    SplitPlayer,
    FirstPlayerEnter,
    FirstPlayer,
    SecondPlayerEnter,
    SecondPlayer,
    LeadSpeak,
    FirstSpeak,
    SecondSpeak,
    DimGroup,
    BossGroup
};

enum class Event : std::uint8_t {
    None,
    Title,
    Stage1,
    Stage2,
    Stage4,
    Stage6,
    Extra,
    ExtraTrio,
    ExtraOrbs,
    ExtraRewards
};

inline constexpr unsigned keep = 0xffffffffu;

struct Line {
    Cue cue = Cue::None;
    unsigned expression = 0;
    unsigned portrait = keep;
    std::string_view first;
    std::string_view second;
    Event event = Event::None;
    unsigned music = 0;
    bool playingOnly = false;
};

struct Script {
    const Line* lines = nullptr;
    unsigned length = 0;

    constexpr Script() = default;
    template <std::size_t N> constexpr Script(const Line (&data)[N]) : lines(data), length(N) {}
};

inline constexpr Line empty{};

struct Entrance {
    double x, y, targetX, targetY;
};
inline constexpr Entrance entrance(Event event) {
    switch (event) {
    case Event::Stage1:
    case Event::Stage2: return {172, -40, 192, 80};
    case Event::Stage4: return {192, 488, 0, 100};
    case Event::Stage6: return {192, -30, 192, 120};
    case Event::Extra: return {192, -30, 192, 80};
    case Event::ExtraTrio: return {192, -30, 192, 30};
    default: return {};
    }
}
}
