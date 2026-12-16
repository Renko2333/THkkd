// 原六面关底前组敌109..113；保留效果颜色返回值与服务后字段重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/effects/EffectPool.hpp"
namespace kaikeidou {
inline void update_stage6_boss_early_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,EffectPool& effects,const PlayerState& player,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t off){return m.load(off);};const auto put=[&](std::uint64_t& off,binary_float::Number value){off = m.store(value);};const auto value=[&](std::uint64_t off){return fp::real(off);};
 const auto aim=[&](){const auto dx=m.store(m.sub(m.load(player.position.x),q(e.position.x)));const auto dy=m.store(m.sub(m.load(player.position.y),q(e.position.y)));return trig::atan2(dy,dx);};
 if(behavior == EnemyBehavior::AlternatingSpray||behavior == EnemyBehavior::DoubleSpray){
  e.position.x = easeToward(e.position.x, e.parameters.values[0], fp::bits(20.0), m.precision);e.position.y = easeToward(e.position.y, e.parameters.values[1], fp::bits(20.0), m.precision);
  const auto effect=[&](bool blue){const auto y=e.position.y,x=e.position.x;const auto color=packedColor(blue?0u:255u,0,blue?255u:0u);allocate_effect(effects,pool.sounds,{12,color,x,y});};
  const auto shot=[&](bool blue,bool dynamic_sign){const auto slot=allocate_projectile(pool,{18,0,{{blue?0u:255u,0,blue?255u:0u}},2,255,0,41});if(slot==-1)return;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.counters[0] = dynamic_sign?e.parameters.counters[0]:blue?1u:0xffffffffu;const auto direction=aim();b.values[0] = m.store(dynamic_sign?m.sub(direction,m.mul(m.integer(b.counters[0]),m.constant(1.9))):blue?m.sub(direction,m.constant(1.9)):m.add(direction,m.constant(1.9)));b.values[1] = fp::bits(4.0);b.values[2] = dynamic_sign?m.store(m.mul(m.integer(b.counters[0]),m.constant(0.03))):fp::bits(blue?0.03:-0.03);b.position.x = e.position.x;b.position.y = e.position.y;b.behavior = ProjectileBehavior::BirthArc;b.clearProtected = 1;};
  if(e.age==(behavior == EnemyBehavior::AlternatingSpray?40u:20u)){effect(behavior == EnemyBehavior::DoubleSpray||e.parameters.counters[0]==1);e.animation = 3;e.animationTicks = 0;e.animationFrame = 0;}
  else if(behavior == EnemyBehavior::DoubleSpray&&e.age==40)effect(false);
  else if(e.age==80){e.animation = 0;if(behavior == EnemyBehavior::AlternatingSpray)shot(e.parameters.counters[0]==1,true);else{shot(true,false);shot(false,false);}}
  else if(e.age==p.integers[3]-60u){put(e.parameters.values[0],m.add(random.real_number(fp::bits(30.0),precision),m.constant(177.0)));put(e.parameters.values[1],m.add(random.real_number(fp::bits(20.0),precision),m.constant(70.0)));}
  else if(e.age==p.integers[3]){e.age = 0;if(behavior == EnemyBehavior::AlternatingSpray)e.parameters.counters[0] = 0u-e.parameters.counters[0];}return;
 }
 if(behavior == EnemyBehavior::Birth){
  if(signedWord(e.age)<=29){if(e.age==0){const auto base=m.store(m.sub(aim(),m.constant(0.2)));const auto angle=m.store(m.add(m.mul(random.real_number(fp::bits(400.0),precision),m.constant(0.001)),m.load(base)));const auto cosine=trig::cosine(angle);put(e.velocity.x,m.mul(cosine,m.load(p.reals[1])));const auto sine=trig::sine(angle);put(e.velocity.y,m.mul(sine,m.load(p.reals[1])));}put(e.position.x,m.add(m.div(m.mul(m.integer(e.age),q(e.velocity.x)),m.constant(30.0)),q(e.position.x)));put(e.position.y,m.add(m.div(m.mul(m.integer(e.age),q(e.velocity.y)),m.constant(30.0)),q(e.position.y)));}
  else{put(e.position.x,m.add(q(e.position.x),q(e.velocity.x)));put(e.position.y,m.add(q(e.position.y),q(e.velocity.y)));}
  if(value(e.position.x)< -30.||value(e.position.x)>414.||value(e.position.y)< -30.||value(e.position.y)>478.)e.active = 0;return;
 }
 if(behavior == EnemyBehavior::Evolution){put(e.position.x,m.add(q(e.position.x),q(e.velocity.x)));put(e.position.y,m.add(q(e.position.y),q(e.velocity.y)));if(value(e.position.x)<20.||value(e.position.x)>364.)put(e.velocity.x,m.mul(q(e.velocity.x),m.constant(-1.0)));if(value(e.position.y)<20.||value(e.position.y)>428.)put(e.velocity.y,m.mul(q(e.velocity.y),m.constant(-1.0)));
  if(e.age==60)e.kind = 103;else if(e.age==120)e.kind = 102;else if(e.age==180)e.kind = 104;else if(e.age==240)e.kind = 100;else if(e.age==300)e.kind = 105;
  if(e.kind==105&&signedRemainder(e.age,e.parameters.counters[0])==0){const auto speed=fp::bits(signedWord(p.difficulty)<=1?2.5:2.7);const auto y=e.position.y,x=e.position.x;emit_projectiles(pool,{{12,0,{{230,20,255}},0,255,1,41},x,y,3,fp::bits(2.0943951023932),speed,0,0,LaunchPattern::Straight},player,p,random,precision);}return;
 }
 if(behavior == EnemyBehavior::TrenchVertical){put(e.position.y,m.add(q(e.position.y),m.constant(2.0)));if(signedRemainder(e.age,e.parameters.counters[0])==0){const auto slot=allocate_projectile(pool,{0,1,{{0,64,255}},0,255,1,41});if(slot!=-1){auto& b=pool.bullets[static_cast<std::size_t>(slot)];const auto x=m.store(m.add(q(e.position.x),m.constant(16.0)));const auto x_random=random.real_number(fp::bits(32.0),precision);b.position.x = m.store(m.sub(m.load(x),x_random));const auto y=m.store(m.add(q(e.position.y),m.constant(16.0)));const auto y_random=random.real_number(fp::bits(32.0),precision);b.position.y = m.store(m.sub(m.load(y),y_random));b.values[0] = e.parameters.values[0];b.values[1] = e.parameters.values[1];b.values[2] = e.parameters.values[2];b.behavior = ProjectileBehavior::BirthTarget;}}if(value(e.position.y)>478.)e.active = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 boss early enemy outside109..113")));
}
}
