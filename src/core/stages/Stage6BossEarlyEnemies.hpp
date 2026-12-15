// 原六面关底前组敌109..113；保留效果颜色返回值与服务后字段重读。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6BossEarlyArithmetic.hpp"
#include "core/stages/Stage6BossEarlyEmitter.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/EnemyDeathContext.hpp"
namespace kaikeidou {
inline void update_stage6_boss_early_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,EffectPool& effects,const PlayerState& player,
 PatternParameters& p,Random& random,RandomPrecision precision,GameMath& math,EnemyDeathServices& services){
 using namespace stage6_boss_early_detail;const Arithmetic m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t off){return m.q(off);};const auto put=[&](std::uint64_t& off,binary_float::Number value){off = m.store(value);};const auto value=[&](std::uint64_t off){return crt_sse2::real(off);};
 const auto aim=[&](){const auto dx=m.store(m.sub(m.q(player.position.x),q(e.position.x)));const auto dy=m.store(m.sub(m.q(player.position.y),q(e.position.y)));return math.atan2(dy,dx);};
 if(behavior==109||behavior==110){
  e.position.x = ease_option_value(e.position.x, e.parameters.values[0], constant(0x6d1a40), m.precision);e.position.y = ease_option_value(e.position.y, e.parameters.values[1], constant(0x6d1a40), m.precision);
  const auto effect=[&](bool blue){const auto y=e.position.y,x=e.position.x;const auto color=services.color(blue?0u:255u,0,blue?255u:0u);allocate_effect(effects,pool.sound_triggers,{12,color,x,y});};
  const auto shot=[&](bool blue,bool dynamic_sign){const auto slot=allocate_projectile(pool,{18,0,{{blue?0u:255u,0,blue?255u:0u}},2,255,0,41});if(slot==-1)return;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.counters[0] = dynamic_sign?e.parameters.counters[0]:blue?1u:0xffffffffu;const auto direction=aim();b.values[0] = m.store(dynamic_sign?m.sub(direction,m.mul(m.i(b.counters[0]),m.c(0x6d2180))):blue?m.sub(direction,m.c(0x6d2180)):m.add(direction,m.c(0x6d2180)));b.values[1] = constant(0x6d1c18);b.values[2] = dynamic_sign?m.store(m.mul(m.i(b.counters[0]),m.c(0x6d1968))):constant(blue?0x6d1968:0x6d2178);b.position.x = e.position.x;b.position.y = e.position.y;b.behavior = 93;b.clearProtected = 1;};
  if(e.age==(behavior==109?40u:20u)){effect(behavior==110||e.parameters.counters[0]==1);e.animation = 3;e.animationTicks = 0;e.animationFrame = 0;}
  else if(behavior==110&&e.age==40)effect(false);
  else if(e.age==80){e.animation = 0;if(behavior==109)shot(e.parameters.counters[0]==1,true);else{shot(true,false);shot(false,false);}}
  else if(e.age==p.integers[3]-60u){put(e.parameters.values[0],m.add(random.real_number(constant(0x6b25f8),precision),m.c(0x6d2170)));put(e.parameters.values[1],m.add(random.real_number(constant(0x6d1a40),precision),m.c(0x6d1d50)));}
  else if(e.age==p.integers[3]){e.age = 0;if(behavior==109)e.parameters.counters[0] = 0u-e.parameters.counters[0];}return;
 }
 if(behavior==111){
  if(signed_word(e.age)<=29){if(e.age==0){const auto base=m.store(m.sub(aim(),m.c(0x6d1900)));const auto angle=m.store(m.add(m.mul(random.real_number(constant(0x6d1a78),precision),m.c(0x6d1950)),m.q(base)));const auto cosine=math.cosine(angle);put(e.velocity.x,m.mul(cosine,m.q(p.reals[1])));const auto sine=math.sine(angle);put(e.velocity.y,m.mul(sine,m.q(p.reals[1])));}put(e.position.x,m.add(m.div(m.mul(m.i(e.age),q(e.velocity.x)),m.c(0x6b25f8)),q(e.position.x)));put(e.position.y,m.add(m.div(m.mul(m.i(e.age),q(e.velocity.y)),m.c(0x6b25f8)),q(e.position.y)));}
  else{put(e.position.x,m.add(q(e.position.x),q(e.velocity.x)));put(e.position.y,m.add(q(e.position.y),q(e.velocity.y)));}
  if(value(e.position.x)< -30.||value(e.position.x)>414.||value(e.position.y)< -30.||value(e.position.y)>478.)e.active = 0;return;
 }
 if(behavior==112){put(e.position.x,m.add(q(e.position.x),q(e.velocity.x)));put(e.position.y,m.add(q(e.position.y),q(e.velocity.y)));if(value(e.position.x)<20.||value(e.position.x)>364.)put(e.velocity.x,m.mul(q(e.velocity.x),m.c(0x6aca58)));if(value(e.position.y)<20.||value(e.position.y)>428.)put(e.velocity.y,m.mul(q(e.velocity.y),m.c(0x6aca58)));
  if(e.age==60)e.kind = 103;else if(e.age==120)e.kind = 102;else if(e.age==180)e.kind = 104;else if(e.age==240)e.kind = 100;else if(e.age==300)e.kind = 105;
  if(e.kind==105&&remainder(e.age,e.parameters.counters[0])==0){const auto speed=constant(signed_word(p.difficulty)<=1?0x6d1b18:0x6d25a8);const auto y=e.position.y,x=e.position.x;stage6_boss_early_emit(pool,{{12,0,{{230,20,255}},0,255,1,41},x,y,3,constant(0x6d2138),speed,0,0,0},player,p,random,precision,math);}return;
 }
 if(behavior==113){put(e.position.y,m.add(q(e.position.y),m.c(0x6d1948)));if(remainder(e.age,e.parameters.counters[0])==0){const auto slot=allocate_projectile(pool,{0,1,{{0,64,255}},0,255,1,41});if(slot!=-1){auto& b=pool.bullets[static_cast<std::size_t>(slot)];const auto x=m.store(m.add(q(e.position.x),m.c(0x6d1e20)));const auto x_random=random.real_number(constant(0x6d1e48),precision);b.position.x = m.store(m.sub(m.q(x),x_random));const auto y=m.store(m.add(q(e.position.y),m.c(0x6d1e20)));const auto y_random=random.real_number(constant(0x6d1e48),precision);b.position.y = m.store(m.sub(m.q(y),y_random));b.values[0] = e.parameters.values[0];b.values[1] = e.parameters.values[1];b.values[2] = e.parameters.values[2];b.behavior = 99;}}if(value(e.position.y)>478.)e.active = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 boss early enemy outside109..113")));
}
}
