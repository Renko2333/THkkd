#pragma once
#include "core/stages/Stage6BossTimelineArithmetic.hpp"
namespace kaikeidou {
inline void ex_boss_late_timeline_color(ProjectilePools& pool,std::uint32_t slot,std::uint32_t red,std::uint32_t green,std::uint32_t blue){ProjectileLinks links(pool);auto& b=links[slot];b.color[0] = red;b.color[1] = green;b.color[2] = blue;}
}
