#pragma once
#include <cstdint>

namespace kaikeidou {
enum class ShotType : std::uint32_t { ReimuA, ReimuB, ReimuC, MarisaA, MarisaB, MarisaC, SanaeA, SanaeB, SanaeC };

struct Loadout {
    static constexpr std::uint32_t characters = 3, weapons = 3, count = characters * weapons;
    std::uint32_t character = 0, weapon = 0;

    constexpr bool valid() const { return character < characters && weapon < weapons; }
    constexpr std::uint32_t index() const { return character * weapons + weapon; }
    constexpr ShotType type() const { return static_cast<ShotType>(index()); }
    constexpr bool operator==(Loadout other) const {
        return character == other.character && weapon == other.weapon;
    }
    constexpr bool operator!=(Loadout other) const { return !(*this == other); }
};
}
