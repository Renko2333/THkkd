// 原弹52；清state后仍更新碰撞组标志。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/stages/Stage4MidbossArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage4_midboss_projectile(ProjectilePools& pool,std::uint32_t index,StageState& p,RandomPrecision precision){
 using namespace stage4_midboss_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));
 const auto y=crt_sse2::real(b.position.y);if(y>464.||y< -16.)b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];
}
}
