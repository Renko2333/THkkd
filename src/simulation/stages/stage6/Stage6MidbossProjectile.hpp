// 原普通弹90..92、副弹87/88，保留副弹阶段写入和发弹前颜色转换顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/PatternTools.hpp"
namespace kaikeidou {
inline void update_stage6_midboss_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto real=[](std::uint64_t v){return fp::real(v);};
 auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::SirenFall){b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[0])));if(real(b.position.y)>real(fp::bits(456.0)))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];}
 else if(behavior == ProjectileBehavior::SirenLine){b.position.x = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[1])),m.load(b.values[2])));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[0])));b.position.y = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[0])),m.load(b.values[1])));if(real(b.values[1])>real(fp::bits(506.0)))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];}
 else if(behavior == ProjectileBehavior::SirenOrbit){const auto cosine=trig::cosine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.constant(192.0)));const auto sine=trig::sine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.constant(224.0)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[2])));if(real(b.values[1])>real(fp::bits(310.0)))b.state = 0;}
 else THKKD_THROW((std::out_of_range("Stage6 midboss projectile behavior")));
}
}
