// 关底弹的记录视图与原改色/fabs边界，-1槽映射既有副弹池末240字节。
#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/FiniteDivide.hpp"
namespace kaikeidou {
inline void final_projectile_recolor(ProjectilePools& pools, std::uint32_t index, std::uint32_t r, std::uint32_t g, std::uint32_t b) {
    ProjectileLinks(pools)[index].color = {r, g, b};
}
inline std::uint64_t final_projectile_degrees(std::uint64_t angle,unsigned precision){using namespace binary_float;return to_binary64(divide(multiply(binary64(angle),binary64(crt_sse2::bits(angle::pi)),precision),binary64(crt_sse2::bits(180.0)),precision));}
inline std::uint64_t final_projectile_pick(std::uint32_t difficulty,const std::array<std::uint64_t,6>& values){return values[difficulty<6?difficulty:3];}

}
