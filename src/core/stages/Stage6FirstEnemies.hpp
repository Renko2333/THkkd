// 原六面首段敌99..103；两路发射保留独立随机、参数与玩家坐标重读。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6FirstArithmetic.hpp"
#include "core/stages/Stage6FirstEmitter.hpp"
#include "core/entities/BossStageContext.hpp"
namespace kaikeidou {
inline void update_stage6_first_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,
 PatternParameters& p,const BossStageContext& context,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage6_first_detail;const Arithmetic m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t off){return m.q(off);};const auto put=[&](std::uint64_t& off,binary_float::Number v){off = m.store(v);};const auto value=[&](std::uint64_t off){return crt_sse2::real(off);};
 const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t configuration){const auto y=e.position.y,x=e.position.x;stage6_first_emit(pool,{{kind,0,color,0,255,1,41},x,y,count,spacing,speed,angle,absolute,configuration},player,p,random,precision,math);};
 if(behavior==99){
  if(signed_word(e.age)<=119){e.position.x = ease_option_value(e.position.x, constant(0x6d1a60), constant(0x6d1a40), m.precision);const auto divisor=m.store(m.i(120u-e.age));e.position.y = ease_option_value(e.position.y, constant(0x6d1af0), divisor, m.precision);return;}
  if(signed_word(e.age)>=1600){put(e.position.x,m.sub(q(e.position.x),m.c(0x6d1c90)));const auto target=m.store(m.add(q(e.position.y),m.c(0x6d1898)));e.position.y = ease_option_value(e.position.y, target, constant(0x6d1aa8), m.precision);if(value(e.position.x)< -20.)e.active = 0;return;}
  if(remainder(e.age,120)==0||remainder(e.age,120)==10||remainder(e.age,120)==20||remainder(e.age,120)==30){
   if(remainder(e.age,120)==0){put(e.parameters.values[0],m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));put(e.parameters.values[1],m.mul(q(e.parameters.values[1]),m.c(0x6d2228)));}
   put(e.parameters.values[0],m.add(q(e.parameters.values[0]),q(e.parameters.values[1])));
   for(std::uint32_t i=0;signed_word(i)<signed_word(e.parameters.counters[0]);++i){const auto slot=allocate_projectile(pool,{1,0,{{64,64,255}},0,255,1,41});if(slot==-1)continue;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.values[0] = e.position.x;b.values[1] = e.position.y;b.counters[0] = 60;b.counters[1] = 40;b.values[2] = m.store(m.add(m.mul(m.div(m.c(0x6d2208),m.i(e.parameters.counters[0])),m.i(i)),q(e.parameters.values[0])));b.values[3] = constant(0x6d1d18);b.values[4] = constant(0x6d2220);b.values[5] = 0;b.behavior = 85;const auto cosine=math.cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[3])),m.q(b.values[0])));const auto sine=math.sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[3])),m.q(b.values[1])));}
  }return;
 }
 if(behavior==100){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));if(signed_word(e.age)<=20)put(e.parameters.values[0],m.mul(q(e.parameters.values[0]),m.c(0x6d1b10)));if(e.age==30){emit(10,{{96,96,255}},p.integers[2],context.extra_reals[0],p.reals[1],0,0,2);const auto speed=m.store(m.sub(m.q(p.reals[1]),m.c(0x6d1900)));const auto spacing=context.extra_reals[0]^0x8000000000000000ull;emit(10,{{96,96,255}},p.integers[3],spacing,speed,0,0,2);}if(value(e.position.x)< -20.||value(e.position.x)>404.)e.active = 0;return;}
 if(behavior==101){put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[0])));put(e.parameters.values[0],m.sub(q(e.parameters.values[0]),q(e.parameters.values[1])));if(value(e.parameters.values[0])<=0.&&e.parameters.counters[0]==0){e.parameters.counters[0] = 1;
  if(e.parameters.counters[1]==0){if(p.difficulty==3)emit(1,{{0,0,255}},1,0,constant(0x6d1868),0,0,0);emit(1,{{64,0,255}},1,0,constant(0x6d1ad0),0,0,0);emit(1,{{128,0,255}},1,0,constant(0x6d1948),0,0,0);if(signed_word(p.difficulty)>=1){emit(1,{{192,0,255}},1,0,constant(0x6d1b18),0,0,0);if(signed_word(p.difficulty)>=2)emit(1,{{255,0,255}},1,0,constant(0x6d1ad8),0,0,0);}}
  else{if(signed_word(p.difficulty)>=1){if(signed_word(p.difficulty)>=2){if(p.difficulty==3)emit(20,{{0,255,255}},2,constant(0x6d1a00),constant(0x6d2a08),0,0,0);emit(20,{{0,192,255}},2,constant(0x6d18f0),constant(0x6d2a00),0,0,0);}emit(20,{{0,128,255}},2,constant(0x6d18b0),constant(0x6d29f8),0,0,0);}emit(20,{{0,64,255}},2,constant(0x6d1920),constant(0x6d29f0),0,0,0);emit(20,{{0,0,255}},1,0,constant(0x6d1b18),0,0,0);}
 }if(value(e.position.y)< -20.)e.active = 0;return;}
 if(behavior==102||behavior==103){const bool right=behavior==103;put(e.position.x,right?m.add(q(e.position.x),q(e.parameters.values[0])):m.sub(q(e.position.x),q(e.parameters.values[0])));if(remainder(e.age,e.parameters.counters[0])==0){const std::array<std::uint32_t,3> color=right?std::array<std::uint32_t,3>{{255,128,128}}:std::array<std::uint32_t,3>{{128,128,255}};
   auto a=m.div(random.real_number(constant(0x6d2168),precision),m.c(0x6d1e50));auto angle=m.store(right?m.sub(m.c(0x6d29d8),a):m.add(a,m.c(0x6d29e8)));emit(0,color,1,0,p.reals[0],angle,1,0);
   a=m.div(random.real_number(constant(0x6d2168),precision),m.c(0x6d1e50));angle=m.store(right?m.add(a,m.c(0x6d29d0)):m.sub(m.c(0x6d29e0),a));emit(0,color,1,0,p.reals[0],angle,1,0);
  }if(right?value(e.position.x)>404.:value(e.position.x)< -20.)e.active = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 first enemy outside99..103")));
}
}
