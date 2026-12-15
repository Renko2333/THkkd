// 原弹54..56；55的完整线性尾界6061E6及跳表，保留子弹与源槽别名后的字段重读。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4BossEarlyArithmetic.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage4_boss_projectile_early(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,std::uint64_t px,std::uint64_t py,
 StageState& p,const BossStageContext& boss,const StagePatternContext& extra,const Stage4PatternContext& fourth,const std::uint32_t& integer5,
 Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage4_boss_early_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};auto& b=pool.bullets[index];
 if(behavior==54){const auto cx=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cx,m.q(b.values[2])),m.c(192.0)));const auto sy=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sy,m.q(b.values[2])),m.c(224.0)));b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(b.values[1])));b.values[2] = m.store(m.add(m.q(b.values[2]),m.q(b.values[3])));if(crt_sse2::real(b.values[2])>330.)b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];return;}
 if(behavior==55){
  const auto reset=[&](std::uint32_t state){b.counters[2] = state;b.age = 0;b.values[1] = 0;};
  switch(b.counters[2]){
   case 0xfffffffeu:if(b.age==60)reset(3);return;
   case 0xffffffffu:if(b.age==60)reset(1);return;
   case 0:b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0.95)));if(b.age==60){reset(1);if(signed_word(p.difficulty)>=2)b.values[3] = m.store(m.mul(m.q(b.values[3]),m.c(-1.0)));}break;
   case 1:b.position.y = b.values[2];b.values[2] = m.store(m.add(m.q(b.values[2]),m.c(1.0)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(boss.extra_reals[1])));if(crt_sse2::real(b.values[2])>=404.){b.counters[2] = 2;b.age = 0;}break;
   case 2:b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0.95)));if(b.age==60)reset(3);break;
   case 3:b.position.y = b.values[2];b.values[2] = m.store(m.sub(m.q(b.values[2]),m.c(1.0)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(boss.extra_reals[1])));if(crt_sse2::real(b.values[2])<=44.){b.counters[2] = 0;b.age = 0;}break;
   default:break;
  }
  b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(b.values[3])));if(remainder(b.age,p.integers[3]))return;const bool easy=signed_word(p.difficulty)<=1;
  const auto child=allocate_projectile(pool,{21,2,color(p,extra,fourth,integer5,b.counters[1]),0,255,1,41});if(child<0)return;auto& c=pool.bullets[static_cast<std::size_t>(child)];
  const auto cosine=math.cosine(b.values[0]);c.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[1])),easy?m.q(b.position.x):m.c(192.0)));const auto sine=math.sine(b.values[0]);c.position.y = m.store(m.add(m.mul(m.mul(sine,m.q(b.values[1])),m.c(easy?0.2:0.3)),m.q(b.position.y)));c.behavior = 56;c.contactDisabled = 1;c.counters[0] = b.counters[0];c.counters[1] = b.counters[1];c.values[0] = easy?b.position.x:crt_sse2::bits(192.0);c.values[1] = b.position.y;return;
 }
 if(behavior!=56)THKKD_THROW((std::out_of_range("Stage4 early projectile outside54..56")));const auto age=signed_word(b.age);if(age<=179)return;
 if(age<=239){if(b.age==180){b.contactDisabled = 0;std::uint64_t angle=0;bool angled=false;
   if(b.counters[0]==0){const auto dx=m.store(m.sub(m.q(px),m.q(b.values[0]))),dy=m.store(m.sub(m.q(py),m.q(b.values[1])));angle=m.store(m.add(math.atan2(dy,dx),m.q(p.reals[1])));p.reals[1]=m.store(m.add(m.q(p.reals[1]),m.c(angle::halfPi)));angled=true;}
   else if(b.counters[0]==2){angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));angled=true;}
   if(angled){const auto cosine=math.cosine(angle);b.velocity.x = m.store(m.mul(cosine,m.q(boss.extra_reals[0])));const auto sine=math.sine(angle);b.velocity.y = m.store(m.mul(sine,m.q(boss.extra_reals[0])));}
   else if(b.counters[0]==1){const auto cosine=math.cosine(p.reals[0]);b.velocity.x = m.store(m.mul(cosine,m.add(m.q(boss.extra_reals[0]),m.c(0.4))));const auto sine=math.sine(p.reals[0]);b.velocity.y = m.store(m.mul(sine,m.add(m.q(boss.extra_reals[0]),m.c(0.4))));p.reals[0]=m.store(m.sub(m.q(p.reals[0]),m.c(3.2415926535898003)));}
  }
  b.position.x = m.store(m.add(m.div(m.mul(m.i(b.age-180u),m.q(b.velocity.x)),m.c(60.0)),m.q(b.position.x)));b.position.y = m.store(m.add(m.div(m.mul(m.i(b.age-180u),m.q(b.velocity.y)),m.c(60.0)),m.q(b.position.y)));return;
 }
 b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(y>456.||x< -8.||x>392.||y< -8.)b.state = 0;
}
}
