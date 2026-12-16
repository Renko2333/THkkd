// 原5F3690..5F386C，行为85两次独立取模和阶段末半径跳变。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_stage6_first_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,RandomPrecision precision){
 if(behavior != ProjectileBehavior::SixthStageGuard)THKKD_THROW((std::out_of_range("Stage6 first projectile outside85")));const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];

 if(signedRemainder(b.age,b.counters[0])<=signedWord(b.counters[1])){const auto cosine=trig::cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[3])),m.load(b.values[0])));const auto sine=trig::sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[3])),m.load(b.values[1])));b.values[3] = m.store(m.add(m.load(b.values[3]),m.load(b.values[4])));if(signedRemainder(b.age,b.counters[0])==signedWord(b.counters[1]))b.values[3] = m.store(m.add(m.load(b.values[3]),m.load(b.values[5])));}
 const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(x< -24.||y< -24.||x>408.||y>472.)b.state = 0;
}
}
