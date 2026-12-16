#pragma once
#include <cstdint>

namespace kaikeidou {
enum class BossId : std::uint32_t {
    Konoha,
    Naruko,
    Miyo,
    Tubame,
    Kasumi,
    Megumi,
    Mikoto,
    Kanpukugu,
    Count,
    None = UINT32_MAX
};
enum class BossGuard : std::uint32_t { Off, ScoreOnly, IgnoreHits };
enum class BossExit { Collect, Explode, Retreat };
enum class AttackEnd { Defeated, Timeout };
}
