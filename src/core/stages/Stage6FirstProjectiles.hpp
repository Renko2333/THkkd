// 原5F3690..5F386C，行为85两次独立取模和阶段末半径跳变。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6FirstArithmetic.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_stage6_first_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
 using namespace stage6_first_detail;if(behavior!=85)THKKD_THROW((std::out_of_range("Stage6 first projectile outside85")));const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];

 if(remainder(b.age,b.counters[0])<=signed_word(b.counters[1])){const auto cosine=math.cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[3])),m.load(b.values[0])));const auto sine=math.sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[3])),m.load(b.values[1])));b.values[3] = m.store(m.add(m.load(b.values[3]),m.load(b.values[4])));if(remainder(b.age,b.counters[0])==signed_word(b.counters[1]))b.values[3] = m.store(m.add(m.load(b.values[3]),m.load(b.values[5])));}
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x< -24.||y< -24.||x>408.||y>472.)b.state = 0;
}
}
