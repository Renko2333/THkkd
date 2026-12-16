// 原弹68..70；定帧退场与首帧背景偏移保留原读取顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/background/State.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_stage5_first_projectile(ProjectileBehavior behavior,ProjectilePools& pool,std::size_t index,const BackgroundState& background,
 const std::uint32_t& frame,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets.at(index);
 if(behavior == ProjectileBehavior::VortexTrio){if(signedWord(b.age)<signedWord(b.counters[0])){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(b.age==b.counters[0]-1u){b.values[0] = m.store(m.sub(m.load(b.position.x),m.load(background.reals[5])));b.values[1] = m.store(m.sub(m.load(b.position.y),m.load(background.reals[6])));}}else{b.position.x = m.store(m.add(m.load(background.reals[5]),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(background.reals[6]),m.load(b.values[1])));}if(frame==b.counters[1])pool.bullets[index].clear(BulletClear::All);return;}
 if(behavior == ProjectileBehavior::VortexPair){if(b.age==0){b.values[0] = m.store(m.sub(m.load(b.position.x),m.load(background.reals[5])));b.values[1] = m.store(m.sub(m.load(b.position.y),m.load(background.reals[6])));}else{b.position.x = m.store(m.add(m.load(background.reals[5]),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(background.reals[6]),m.load(b.values[1])));}if(frame==b.counters[1])pool.bullets[index].clear(BulletClear::All);return;}
 if(behavior == ProjectileBehavior::VortexWave){if(signedWord(b.age)<0)return;auto sine=trig::sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(sine,m.constant(0.5)),m.load(b.speed)),m.constant(4.0)),m.load(b.values[1])));b.values[0] = m.store(m.add(m.div(m.mul(m.constant(0.09),m.load(b.speed)),m.constant(4.0)),m.load(b.values[0])));auto cosine=trig::cosine(b.angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.speed)),m.load(b.position.x)));sine=trig::sine(b.angle);b.position.y = m.store(m.add(m.mul(sine,m.load(b.speed)),m.load(b.position.y)));const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(x< -40.||y< -40.||x>424.||y>488.)b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage5 first projectile outside 68..70")));
}
}
