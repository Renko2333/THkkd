// 原弹54..56；55的完整线性尾界6061E6及跳表，保留子弹与源槽别名后的字段重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/stage4/Palette.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
namespace kaikeidou {
inline void update_stage4_boss_projectile_early(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,std::uint64_t px,std::uint64_t py,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::MirageVolley){const auto cx=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cx,m.load(b.values[2])),m.constant(192.0)));const auto sy=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sy,m.load(b.values[2])),m.constant(224.0)));b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[1])));b.values[2] = m.store(m.add(m.load(b.values[2]),m.load(b.values[3])));if(fp::real(b.values[2])>330.)b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];return;}
 if(behavior == ProjectileBehavior::MirageSeed){
  const auto reset=[&](std::uint32_t state){b.counters[2] = state;b.age = 0;b.values[1] = 0;};
  switch(b.counters[2]){
   case 0xfffffffeu:if(b.age==60)reset(3);return;
   case 0xffffffffu:if(b.age==60)reset(1);return;
   case 0:b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.95)));if(b.age==60){reset(1);if(signedWord(p.difficulty)>=2)b.values[3] = m.store(m.mul(m.load(b.values[3]),m.constant(-1.0)));}break;
   case 1:b.position.y = b.values[2];b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(1.0)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(p.reals[3])));if(fp::real(b.values[2])>=404.){b.counters[2] = 2;b.age = 0;}break;
   case 2:b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.95)));if(b.age==60)reset(3);break;
   case 3:b.position.y = b.values[2];b.values[2] = m.store(m.sub(m.load(b.values[2]),m.constant(1.0)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(p.reals[3])));if(fp::real(b.values[2])<=44.){b.counters[2] = 0;b.age = 0;}break;
   default:break;
  }
  b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[3])));if(signedRemainder(b.age,p.integers[3]))return;const bool easy=signedWord(p.difficulty)<=1;
  const auto child=allocate_projectile(pool,{21,2,stage4::patternColor(p,b.counters[1]),0,255,1,41});if(child<0)return;auto& c=pool.bullets[static_cast<std::size_t>(child)];
  const auto cosine=trig::cosine(b.values[0]);c.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),easy?m.load(b.position.x):m.constant(192.0)));const auto sine=trig::sine(b.values[0]);c.position.y = m.store(m.add(m.mul(m.mul(sine,m.load(b.values[1])),m.constant(easy?0.2:0.3)),m.load(b.position.y)));c.behavior = ProjectileBehavior::MirageImage;c.contactDisabled = 1;c.counters[0] = b.counters[0];c.counters[1] = b.counters[1];c.values[0] = easy?b.position.x:fp::bits(192.0);c.values[1] = b.position.y;return;
 }
 if(behavior != ProjectileBehavior::MirageImage)THKKD_THROW((std::out_of_range("Stage4 early projectile outside54..56")));const auto age=signedWord(b.age);if(age<=179)return;
 if(age<=239){if(b.age==180){b.contactDisabled = 0;std::uint64_t angle=0;bool angled=false;
   if(b.counters[0]==0){const auto dx=m.store(m.sub(m.load(px),m.load(b.values[0]))),dy=m.store(m.sub(m.load(py),m.load(b.values[1])));angle=m.store(m.add(trig::atan2(dy,dx),m.load(p.reals[1])));p.reals[1]=m.store(m.add(m.load(p.reals[1]),m.constant(angle::halfPi)));angled=true;}
   else if(b.counters[0]==2){angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));angled=true;}
   if(angled){const auto cosine=trig::cosine(angle);b.velocity.x = m.store(m.mul(cosine,m.load(p.reals[2])));const auto sine=trig::sine(angle);b.velocity.y = m.store(m.mul(sine,m.load(p.reals[2])));}
   else if(b.counters[0]==1){const auto cosine=trig::cosine(p.reals[0]);b.velocity.x = m.store(m.mul(cosine,m.add(m.load(p.reals[2]),m.constant(0.4))));const auto sine=trig::sine(p.reals[0]);b.velocity.y = m.store(m.mul(sine,m.add(m.load(p.reals[2]),m.constant(0.4))));p.reals[0]=m.store(m.sub(m.load(p.reals[0]),m.constant(3.2415926535898003)));}
  }
  b.position.x = m.store(m.add(m.div(m.mul(m.integer(b.age-180u),m.load(b.velocity.x)),m.constant(60.0)),m.load(b.position.x)));b.position.y = m.store(m.add(m.div(m.mul(m.integer(b.age-180u),m.load(b.velocity.y)),m.constant(60.0)),m.load(b.position.y)));return;
 }
 b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(y>456.||x< -8.||x>392.||y< -8.)b.state = 0;
}
}
