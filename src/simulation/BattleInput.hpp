#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class BattleKey : std::uint32_t {
    Down = 1,
    Left = 2,
    Right = 4,
    Up = 8,
    Bomb = 16,
    Shoot = 32,
    Advance = 64,
    Focus = 128
};

struct BattleInput {
    std::uint32_t buttons = 0;
    std::uint32_t recorded = 0;

    bool down(BattleKey key) const { return (buttons & static_cast<std::uint32_t>(key)) != 0; }
    void move(BattleKey key) {
        buttons |= static_cast<std::uint32_t>(key);
        recorded |= static_cast<std::uint32_t>(key);
    }
    bool record(BattleKey key) {
        const auto bit = buttons & static_cast<std::uint32_t>(key);
        recorded |= bit;
        return bit != 0;
    }
};
inline constexpr std::array<BattleKey, 6> patternKeys{BattleKey::Left, BattleKey::Right, BattleKey::Up,
                                                      BattleKey::Down, BattleKey::Focus, BattleKey::Shoot};
}
