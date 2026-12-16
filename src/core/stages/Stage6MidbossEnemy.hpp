// 原敌106..108；对象读写与随机调用依原顺序执行。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "simulation/BattleInput.hpp"
#include "core/shared/CircleCollision.hpp"
namespace kaikeidou {
inline void update_stage6_midboss_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,StageState& p,BossActor& allocation,BossClock& damage,bool focused,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t o){return m.load(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};const auto real=[](std::uint64_t v){return crt_sse2::real(v);};
 static constexpr std::array<std::array<std::uint32_t,3>,12> colors{{{{255,0,128}},{{255,0,0}},{{255,128,0}},{{255,255,0}},{{128,255,0}},{{0,255,0}},{{0,255,128}},{{0,255,255}},{{0,128,255}},{{0,0,255}},{{128,0,255}},{{255,0,255}}}};
 if(behavior==106||behavior==107){const auto sine=trig::sine(e.parameters.values[0]);const auto first=m.store(m.add(m.mul(sine,m.constant(behavior==106?130.0:150.0)),m.constant(192.0)));if(behavior==107)e.position.x = first;const auto second=trig::sine(e.parameters.values[2]);if(behavior==106)put(e.position.x,m.add(m.mul(second,m.constant(50.0)),m.load(first)));else put(e.position.y,m.add(m.mul(second,m.constant(40.0)),m.constant(70.0)));put(e.parameters.values[0],m.add(q(e.parameters.values[0]),q(e.parameters.values[1])));put(e.parameters.values[2],m.add(q(e.parameters.values[2]),q(e.parameters.values[3])));if(real(e.parameters.values[1])<real(crt_sse2::bits(behavior==106?0.0112:0.009)))put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(2e-05)));if(real(e.parameters.values[3])<real(crt_sse2::bits(behavior==106?0.007:0.005)))put(e.parameters.values[3],m.add(q(e.parameters.values[3]),m.constant(2e-05)));
  if(behavior==106){if(!signedRemainder(e.age,6)){auto x=e.position.x;if(real(x)>real(crt_sse2::bits(392.0)))x=m.store(m.sub(m.load(x),m.constant(400.0)));if(real(x)<real(crt_sse2::bits(-8.0)))x=m.store(m.add(m.load(x),m.constant(400.0)));for(unsigned j=0;j<12;++j){const auto slot=allocate_projectile(pool,{21,0,colors[j],0,255,0,41});if(slot!=-1){auto& b=pool.bullets[slot];b.position.x = x;b.position.y = crt_sse2::bits(-8.0);b.values[0] = crt_sse2::bits(1.9);b.behavior = 90;b.counters[0] = j==0;}x=m.store(m.add(m.load(x),m.constant(33.0)));if(real(x)>real(crt_sse2::bits(392.0)))x=m.store(m.sub(m.load(x),m.constant(400.0)));}}
   if(!signedRemainder(p.frame,30)){p.integers[3]=1-p.integers[3];pool.sounds.raise(SoundCue::Switch);if(!p.integers[3]){allocation.opacity=0;damage.immunity=1;}}
   if(p.integers[3]==1){std::uint32_t safe=1;for(const auto& b:pool.bullets){if(b.state==1&&b.counters[0]==1&&circles_overlap(b.position.x,b.position.y,player.position.x,player.position.y,crt_sse2::bits(28.0),0x3ff0000000000000ull,m.precision)){safe=0;break;}}allocation.opacity=safe?0:255;damage.immunity=safe;}return;
  }
  p.reals[0]=m.store(m.mul(m.div(m.sub(q(e.position.x),m.load(player.position.x)),m.constant(384.0)),m.constant(50.0)));p.reals[1]=m.store(m.add(m.load(p.reals[1]),m.constant(1.0)));if(real(p.reals[1])==real(crt_sse2::bits(6.0)))p.reals[1]=crt_sse2::bits(-6.0);
  if(!signedRemainder(e.age,140)){p.integers[0]=1-p.integers[0];const auto line=[&](bool reverse){const auto r=random.real_number(crt_sse2::bits(1600.0),precision);auto x=m.store(reverse?m.sub(m.constant(400.0),m.div(r,m.constant(100.0))):m.add(m.div(r,m.constant(100.0)),m.constant(-16.0)));for(unsigned guard=0;reverse?real(x)>=real(crt_sse2::bits(-16.0)):real(x)<=real(crt_sse2::bits(400.0));++guard){if(guard>4096)THKKD_THROW((std::out_of_range("Stage6 midboss finite line iteration")));const auto slot=allocate_projectile(pool,{21,0,reverse?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},0,255,0,41});if(slot!=-1){auto& b=pool.bullets[slot];b.counters[1] = reverse?0xffffffffu:1;b.values[1] = crt_sse2::bits(-58.0);b.values[2] = x;b.position.x = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[1])),m.load(b.values[2])));b.position.y = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[0])),m.load(b.values[1])));b.values[0] = crt_sse2::bits(0.9);b.behavior = 91;b.counters[0] = reverse?1:0;}x=m.store(reverse?m.sub(m.load(x),m.constant(12.0)):m.add(m.load(x),m.constant(12.0)));}};
   if(!p.integers[0])line(false);line(true);if(p.integers[0]==1)line(false);
  }
  if(!signedRemainder(p.frame,50)){p.integers[3]=1-p.integers[3];pool.sounds.raise(SoundCue::Switch);}bool vulnerable=false;if(signedWord(e.age)>=240)vulnerable=real(magnitudeBits(p.reals[0]))<=real(crt_sse2::bits(4.0));allocation.opacity=vulnerable?255:0;damage.immunity=vulnerable?0:1;return;
 }
 if(behavior!=108)THKKD_THROW((std::out_of_range("Stage6 midboss enemy behavior")));
 const auto cosine=trig::cosine(p.reals[0]);put(e.position.x,m.add(m.mul(cosine,m.load(p.reals[1])),m.constant(192.0)));const auto sine=trig::sine(p.reals[0]);put(e.position.y,m.add(m.mul(sine,m.load(p.reals[1])),m.constant(224.0)));
 if(focused){if(real(p.reals[3])<real(crt_sse2::bits(0.02)))p.reals[3]=m.store(m.add(m.load(p.reals[3]),m.constant(5e-05)));p.reals[0]=m.store(m.sub(m.load(p.reals[0]),m.load(p.reals[3])));}else{if(real(p.reals[3])>real(crt_sse2::bits(0.0035)))p.reals[3]=m.store(m.sub(m.load(p.reals[3]),m.constant(5e-05)));p.reals[0]=m.store(m.sub(m.load(p.reals[0]),m.load(p.reals[3])));}
 p.reals[1]=m.store(m.add(m.load(p.reals[1]),m.load(p.reals[2])));p.reals[2]=m.store(m.mul(m.load(p.reals[2]),m.constant(0.97)));
 if(!signedRemainder(e.age,10))for(unsigned j=0;j<12;++j){const auto slot=allocate_projectile(pool,{0,1,colors[(j+11)%12],0,255,0,41});if(slot==-1)continue;auto& b=pool.bullets[slot];const auto base=m.store(m.sub(m.mul(m.integer(j),m.constant(0.5235987755983)),m.constant(0.26179938779915)));const auto r=random.real_number(crt_sse2::bits(2094.0),precision);b.values[0] = m.store(m.add(m.div(r,m.constant(4000.0)),m.load(base)));b.values[1] = crt_sse2::bits(36.0);const auto speed=random.real_number(crt_sse2::bits(1000.0),precision);b.values[2] = m.store(m.add(m.div(speed,m.constant(1000.0)),m.constant(1.7)));const auto bc=trig::cosine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(bc,m.load(b.values[1])),m.constant(192.0)));const auto bs=trig::sine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(bs,m.load(b.values[1])),m.constant(224.0)));b.behavior = 92;b.counters[0] = j;}
 if(!signedRemainder(p.frame,10)){++p.integers[3];if(p.integers[3]==12)p.integers[3]=0;}
 const auto ex=m.store(m.sub(q(e.position.x),m.constant(192.0))),ey=m.store(m.sub(q(e.position.y),m.constant(224.0)));const auto angle=trig::atan2(ey,ex);const auto px=m.store(m.sub(m.constant(192.0),m.load(player.position.x))),py=m.store(m.sub(m.constant(224.0),m.load(player.position.y)));const auto saved=m.store(angle);const auto other=trig::atan2(py,px);const auto diff=m.store(m.sub(m.load(saved),other));const auto absolute=magnitudeBits(diff);const bool vulnerable=real(absolute)<=real(crt_sse2::bits(0.5235987755983));allocation.opacity=vulnerable?255:0;damage.immunity=vulnerable?0:1;
}
}
