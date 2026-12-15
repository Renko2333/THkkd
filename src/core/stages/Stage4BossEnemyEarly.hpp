// 原敌73..76；保留随机取得位置、分配失败、逐次除法与阶段公共尾部。
#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4BossEarlyArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
namespace kaikeidou {
inline void update_stage4_boss_enemy_early(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,std::uint64_t px,std::uint64_t py,
 PatternParameters& p,const BossStageContext& boss,const StagePatternContext& extra,const Stage4PatternContext& fourth,const std::uint32_t& integer5,
 BossAllocationContext& allocation,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage4_boss_early_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};const auto q=[&](std::uint64_t o){return m.q(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};
 const auto make=[&](std::uint32_t group){return allocate_projectile(pool,{21,0,color(p,extra,fourth,integer5,group),0,255,1,41});};
 const auto vertical=[&](std::uint64_t speed){return crt_sse2::real(e.position.y)<=crt_sse2::real(py)?speed:speed^0x8000000000000000ull;};
 if(behavior==73){const auto sine=math.sine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(sine,q(e.parameters.values[2])),m.c(0x6d1a60)));e.position.y = stage4_boss_early_approach(e.position.y,e.parameters.values[1],e.parameters.values[3],m.precision);put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.c(0x6d1e00)));put(e.parameters.values[2],m.mul(q(e.parameters.values[2]),m.c(0x6d1940)));if(signed_word(allocation.field_a7ea5c)<=254){allocation.field_a7ea5c+=2;if(signed_word(allocation.field_a7ea5c)>=256)allocation.field_a7ea5c=255;}return;}
 if(behavior==74||behavior==75){
  const auto sx=math.sine(e.parameters.values[0]);const auto scale=m.mul(sx,m.c(behavior==74?0x6d1b38:0x6d1aa8));const auto first_x=m.store(behavior==74?m.add(scale,m.c(0x6d1a60)):m.sub(m.c(0x6d1a60),scale));const auto tx=math.sine(m.store(m.mul(q(e.parameters.values[1]),m.c(0x6d1920))));const auto x=m.store(m.add(m.mul(tx,m.c(0x6b25f8)),m.q(first_x)));e.position.x = stage4_boss_early_approach(e.position.x,x,constant(0x6d1a88),m.precision);
  const auto sy=math.sine(m.store(m.mul(q(e.parameters.values[0]),m.c(0x6d1900))));const auto yscale=m.mul(sy,m.c(0x6d1a40));const auto first_y=m.store(behavior==74?m.sub(m.c(0x6b25b8),yscale):m.add(yscale,m.c(0x6b25b8)));const auto ty=math.sine(e.parameters.values[1]);const auto y=m.store(m.add(m.mul(ty,m.c(0x6d1a40)),m.q(first_y)));e.position.y = stage4_boss_early_approach(e.position.y,y,constant(0x6d1a40),m.precision);put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.c(0x6a7708)));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.c(0x6d1aa0)));
 }
 if(behavior==74){
  if(!remainder(e.age,e.parameters.counters[0])){auto group=random.integer_bits(1,precision,true);auto start=m.mul(random.real_number(constant(0x6d18c0),precision),m.c(0x6d1960));start.negative=!start.negative;auto x=m.store(start);
   const auto emit=[&](){const auto index=make(group);if(index<0)return;auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = x;b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = vertical(constant(0x6d1a00));b.behavior = 52;b.counters[0] = group;};
   while(crt_sse2::real(x)<=400.){if(signed_word(p.difficulty)<=1){emit();x=m.store(m.add(m.q(x),q(e.parameters.values[2])));emit();group=1-group;}else{emit();group=1-group;}x=m.store(m.add(m.q(x),q(e.parameters.values[2])));}
  }
 }else if(behavior==75){
  if(signed_word(e.age)>=100&&!remainder(e.age,e.parameters.counters[0])){const auto index=make(0);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = px;b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = vertical(e.parameters.values[2]);b.behavior = 52;b.counters[0] = 0;}}
  for(const auto period : {e.parameters.counters[1], e.parameters.counters[2]}) if(!remainder(e.age, period)){const auto index=make(1);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];const auto x=random.real_number(constant(0x6d2188),precision);b.position.x = m.store(m.add(m.mul(x,m.c(0x6d1960)),m.c(0x6d1a30)));b.position.y = e.position.y;const auto vx=random.real_number(constant(0x6d1ab0),precision);b.velocity.x = m.store(m.add(m.mul(vx,m.c(0x6d1950)),m.c(0x6d22a0)));b.velocity.y = vertical(e.parameters.values[3]);b.behavior = 52;b.counters[0] = 1;}}
 }else if(behavior==76){
  const auto first=remainder(e.age,e.parameters.counters[0]);const bool second=first!=0&&remainder(e.age,e.parameters.counters[0])==6;
  if(!first||second){std::uint64_t angle=0;for(std::uint32_t i=0;signed_word(i)<=signed_word(e.parameters.counters[1]);++i){const auto index=make(second?1u:0u);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = constant(0x6d1a60);b.position.y = constant(0x6d1af0);b.behavior = 54;b.values[0] = m.store(second?m.sub(q(e.parameters.values[1]),m.q(angle)):m.add(q(e.parameters.values[0]),m.q(angle)));b.values[1] = p.reals[second?1:0];b.values[2] = 0;b.values[3] = boss.extra_reals[0];b.counters[0] = second?1u:0u;}angle=m.store(m.add(m.q(angle),q(e.parameters.values[2])));}auto& angleOrigin = e.parameters.values[second ? 1 : 0]; angleOrigin = m.store(m.add(m.q(angleOrigin), m.q(e.parameters.values[second ? 4 : 3])));}
 }else THKKD_THROW((std::out_of_range("Stage4 early enemy outside73..76")));
 if(!remainder(p.game_frame,100)){p.integers[3]=1-p.integers[3];pool.sound_triggers[44]=1;}
}
}
