// 原弹45..50；保留分配别名、轨迹数组跨邻接字段读取与每处binary64落点。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FloorToInt32.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/PatternTools.hpp"
namespace kaikeidou {
inline void update_stage3_boss_projectile_final(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,
    std::uint64_t px,std::uint64_t py,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 const auto r=[&](std::int64_t n){return p.reals[static_cast<std::size_t>(n)];};
 const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t delayed){
  emit_projectiles(pool,{{kind,group,color,0,255,delayed,41},b.position.x,b.position.y,1,0,speed,angle,absolute,LaunchPattern::Straight},px,py,p,random,precision);
 };
 if(behavior == ProjectileBehavior::SwallowForecast||behavior == ProjectileBehavior::RandomBend){
  b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));
  if(behavior == ProjectileBehavior::SwallowForecast){if(b.age==80){
   const auto base=m.store(m.sub(m.add(m.mul(trig::sine(r(0)),m.constant(0.45)),m.constant(angle::halfPi)),m.constant(0.2)));
   const auto angle=m.store(m.add(m.mul(random.real_number(fp::bits(400.0),precision),m.constant(0.001)),m.load(base)));
   emit(10,0,{{0,255,255}},r(2),angle,1,0);b.state = 0;
  }return;}
  const auto y=fp::real(b.position.y);if(y< -12.||y>460.){b.state = 0;return;}
  const auto lower=m.add(m.sub(m.constant(192.0),m.load(r(1))),m.integer(b.counters[0]));const auto upper=m.add(m.add(m.constant(192.0),m.load(r(1))),m.integer(b.counters[0]));
  if(compare(lower,m.load(b.position.x))>0||compare(upper,m.load(b.position.x))<0){
   constexpr std::array<std::array<std::uint32_t,3>,12> colors{{{{0,0,255}},{{128,0,255}},{{255,0,255}},{{255,0,128}},{{255,0,0}},{{255,128,0}},{{255,255,0}},{{128,255,0}},{{0,255,0}},{{0,255,128}},{{0,255,255}},{{0,128,255}}}};
   const auto color=colors.at(random.integer_bits(11,precision,true));const auto speed=m.store(m.add(m.mul(random.real_number(fp::bits(300.0),precision),m.constant(0.001)),m.integer(1)));
   emit(20,3,color,speed,0,0,1);b.state = 0;
  }return;
 }
 if(behavior == ProjectileBehavior::ShortTrail||behavior == ProjectileBehavior::LongTrail){
  const auto age=b.age;auto segment=signedWord(floor_to_int32(m.store(m.div(m.integer(age),m.constant(5.0)))));
  const auto position=m.store(m.add(m.integer(static_cast<std::uint32_t>(signedWord(age)%5)),m.load(b.values[0])));
  std::int64_t next=segment+1;if(behavior == ProjectileBehavior::LongTrail){if(segment==3)next=7;else if(segment>3){segment+=3;next=segment+1;}}
  const auto lerp=[&](std::int64_t start){return m.store(m.add(m.mul(m.div(m.sub(m.load(r(start+next)),m.load(r(start+segment))),m.constant(5.0)),m.load(position)),m.load(r(start+segment))));};
  b.position.x = lerp(10);b.position.y = lerp(20);const auto dx=m.store(m.sub(m.load(r(10+next)),m.load(r(10+segment))));const auto dy=m.store(m.sub(m.load(r(20+next)),m.load(r(20+segment))));b.angle = m.store(trig::atan2(dy,dx));
  if(b.age==29)b.state = 0;return;
 }
 if(behavior == ProjectileBehavior::Storm){
  const bool low=signedWord(p.difficulty)<=1;
  const auto angle=[&](){if(low)return r(0);const auto a=m.mul(m.integer(b.counters[0]),m.load(r(0)));return m.store(m.add(a,a));};
  auto base=m.store(m.add(m.constant(192.0),m.load(r(2))));const auto cosine=trig::cosine(angle());
  auto center=m.store(m.add(m.mul(m.mul(m.integer(b.counters[0]),m.load(r(1))),cosine),m.load(base)));const auto outer_cosine=trig::cosine(m.store(m.add(m.load(b.values[0]),m.load(r(10)))));
  b.position.x = m.store(m.add(m.mul(m.add(m.load(b.values[1]),m.load(r(12))),outer_cosine),m.load(center)));
  base=m.store(m.add(m.constant(224.0),m.load(r(3))));const auto sine=trig::sine(angle());auto radius=m.mul(m.integer(b.counters[0]),m.load(r(1)));if(low)radius=m.mul(radius,m.constant(0.0001));
  center=m.store(m.add(m.mul(radius,sine),m.load(base)));const auto outer_sine=trig::sine(m.store(m.add(m.load(b.values[0]),m.load(r(10)))));
  b.position.y = m.store(m.add(m.mul(m.add(m.load(b.values[1]),m.load(r(12))),outer_sine),m.load(center)));return;
 }
 if(behavior == ProjectileBehavior::Biwa){
  const auto first=m.store(m.add(m.mul(trig::sine(b.values[0]),m.load(b.values[5])),m.load(b.values[4])));
  const auto second=trig::sine(b.values[2]);b.position.y = m.store(m.add(m.add(m.mul(second,m.load(b.values[5])),m.load(first)),m.load(r(0))));
  b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[1])));b.values[2] = m.store(m.add(m.load(b.values[2]),m.load(b.values[3])));return;
 }
 THKKD_THROW((std::out_of_range("Stage3 final projectile outside 45..50")));
}
}
