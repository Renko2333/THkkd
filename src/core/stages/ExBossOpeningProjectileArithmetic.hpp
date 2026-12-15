// 本批复用公共精度算术与原5E4BB0缓动。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/player/OptionsMotion.hpp"
namespace kaikeidou {
namespace ex_boss_opening_projectile_detail {
inline std::int64_t signed_word(std::uint32_t n){return n>>31?std::int64_t(n)-0x100000000ll:n;}

}
}
