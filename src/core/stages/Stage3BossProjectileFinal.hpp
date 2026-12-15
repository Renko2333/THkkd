// 原弹45..50；保留分配别名、轨迹数组跨邻接字段读取与每处binary64落点。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage3BossFinalArithmetic.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage3_boss_projectile_final(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,
    std::uint64_t px,std::uint64_t py,StageState& p,BossStageContext& boss,StagePatternContext& extra,
    Stage3BossTimelineContext& context,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage3_boss_final_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 const auto r=[&](std::int64_t n){return real(n,p,boss,extra,context);};
 const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t delayed){
  emit_projectiles(pool,{{kind,group,color,0,255,delayed,41},b.position.x,b.position.y,1,0,speed,angle,absolute,0},px,py,p,random,precision,math);
 };
 if(behavior==45||behavior==50){
  b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));
  if(behavior==45){if(b.age==80){
   const auto base=m.store(m.sub(m.add(m.mul(math.sine(r(0)),m.c(0.45)),m.c(angle::halfPi)),m.c(0.2)));
   const auto angle=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(400.0),precision),m.c(0.001)),m.q(base)));
   emit(10,0,{{0,255,255}},r(2),angle,1,0);b.state = 0;
  }return;}
  const auto y=crt_sse2::real(b.position.y);if(y< -12.||y>460.){b.state = 0;return;}
  const auto lower=m.add(m.sub(m.c(192.0),m.q(r(1))),m.i(b.counters[0]));const auto upper=m.add(m.add(m.c(192.0),m.q(r(1))),m.i(b.counters[0]));
  if(compare(lower,m.q(b.position.x))>0||compare(upper,m.q(b.position.x))<0){
   constexpr std::array<std::array<std::uint32_t,3>,12> colors{{{{0,0,255}},{{128,0,255}},{{255,0,255}},{{255,0,128}},{{255,0,0}},{{255,128,0}},{{255,255,0}},{{128,255,0}},{{0,255,0}},{{0,255,128}},{{0,255,255}},{{0,128,255}}}};
   const auto color=colors.at(random.integer_bits(11,precision,true));const auto speed=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(300.0),precision),m.c(0.001)),m.i(1)));
   emit(20,3,color,speed,0,0,1);b.state = 0;
  }return;
 }
 if(behavior==46||behavior==47){
  const auto age=b.age;auto segment=signed_word(stage3_boss_final_floor(m.store(m.div(m.i(age),m.c(5.0)))));
  const auto position=m.store(m.add(m.i(static_cast<std::uint32_t>(signed_word(age)%5)),m.q(b.values[0])));
  std::int64_t next=segment+1;if(behavior==47){if(segment==3)next=7;else if(segment>3){segment+=3;next=segment+1;}}
  const auto lerp=[&](std::int64_t start){return m.store(m.add(m.mul(m.div(m.sub(m.q(r(start+next)),m.q(r(start+segment))),m.c(5.0)),m.q(position)),m.q(r(start+segment))));};
  b.position.x = lerp(10);b.position.y = lerp(20);const auto dx=m.store(m.sub(m.q(r(10+next)),m.q(r(10+segment))));const auto dy=m.store(m.sub(m.q(r(20+next)),m.q(r(20+segment))));b.angle = m.store(math.atan2(dy,dx));
  if(b.age==29)b.state = 0;return;
 }
 if(behavior==48){
  const bool low=signed_word(p.difficulty)<=1;
  const auto angle=[&](){if(low)return r(0);const auto a=m.mul(m.i(b.counters[0]),m.q(r(0)));return m.store(m.add(a,a));};
  auto base=m.store(m.add(m.c(192.0),m.q(r(2))));const auto cosine=math.cosine(angle());
  auto center=m.store(m.add(m.mul(m.mul(m.i(b.counters[0]),m.q(r(1))),cosine),m.q(base)));const auto outer_cosine=math.cosine(m.store(m.add(m.q(b.values[0]),m.q(r(10)))));
  b.position.x = m.store(m.add(m.mul(m.add(m.q(b.values[1]),m.q(r(12))),outer_cosine),m.q(center)));
  base=m.store(m.add(m.c(224.0),m.q(r(3))));const auto sine=math.sine(angle());auto radius=m.mul(m.i(b.counters[0]),m.q(r(1)));if(low)radius=m.mul(radius,m.c(0.0001));
  center=m.store(m.add(m.mul(radius,sine),m.q(base)));const auto outer_sine=math.sine(m.store(m.add(m.q(b.values[0]),m.q(r(10)))));
  b.position.y = m.store(m.add(m.mul(m.add(m.q(b.values[1]),m.q(r(12))),outer_sine),m.q(center)));return;
 }
 if(behavior==49){
  const auto first=m.store(m.add(m.mul(math.sine(b.values[0]),m.q(b.values[5])),m.q(b.values[4])));
  const auto second=math.sine(b.values[2]);b.position.y = m.store(m.add(m.add(m.mul(second,m.q(b.values[5])),m.q(first)),m.q(r(0))));
  b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(b.values[1])));b.values[2] = m.store(m.add(m.q(b.values[2]),m.q(b.values[3])));return;
 }
 THKKD_THROW((std::out_of_range("Stage3 final projectile outside 45..50")));
}
}
