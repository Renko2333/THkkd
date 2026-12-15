#pragma once
#include <cstdint>

namespace kaikeidou {
enum class Loadout : std::uint32_t { ReimuA, ReimuB, ReimuC, MarisaA, MarisaB, MarisaC, SanaeA, SanaeB, SanaeC };

constexpr Loadout loadout(std::uint32_t character, std::uint32_t weapon) {
    return static_cast<Loadout>(character * 3 + weapon);
}
}
