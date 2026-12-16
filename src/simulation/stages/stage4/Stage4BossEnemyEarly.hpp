// 原敌73..76；保留随机取得位置、分配失败、逐次除法与阶段公共尾部。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/stage4/Palette.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
namespace kaikeidou {
inline void update_stage4_boss_enemy_early(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,std::uint64_t px,std::uint64_t py,
 StageState& p,BossActor& allocation,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t o){return m.load(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};
 const auto make=[&](std::uint32_t group){return allocate_projectile(pool,{21,0,stage4::patternColor(p,group),0,255,1,41});};
 const auto vertical=[&](std::uint64_t speed){return fp::real(e.position.y)<=fp::real(py)?speed:speed^fp::signMask;};
 if(behavior == EnemyBehavior::FourthBossEntrance){const auto sine=trig::sine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(sine,q(e.parameters.values[2])),m.constant(192.0)));e.position.y = easeAllowZero(e.position.y,e.parameters.values[1],e.parameters.values[3],m.precision);put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.06)));put(e.parameters.values[2],m.mul(q(e.parameters.values[2]),m.constant(0.98)));if(signedWord(allocation.opacity)<=254){allocation.opacity+=2;if(signedWord(allocation.opacity)>=256)allocation.opacity=255;}return;}
 if(behavior == EnemyBehavior::MirageFirstNonspell||behavior == EnemyBehavior::MirageSecondNonspell){
  const auto sx=trig::sine(e.parameters.values[0]);const auto scale=m.mul(sx,m.constant(behavior == EnemyBehavior::MirageFirstNonspell?90.0:60.0));const auto first_x=m.store(behavior == EnemyBehavior::MirageFirstNonspell?m.add(scale,m.constant(192.0)):m.sub(m.constant(192.0),scale));const auto tx=trig::sine(m.store(m.mul(q(e.parameters.values[1]),m.constant(0.3))));const auto x=m.store(m.add(m.mul(tx,m.constant(30.0)),m.load(first_x)));e.position.x = easeAllowZero(e.position.x,x,fp::bits(50.0),m.precision);
  const auto sy=trig::sine(m.store(m.mul(q(e.parameters.values[0]),m.constant(0.2))));const auto yscale=m.mul(sy,m.constant(20.0));const auto first_y=m.store(behavior == EnemyBehavior::MirageFirstNonspell?m.sub(m.constant(100.0),yscale):m.add(yscale,m.constant(100.0)));const auto ty=trig::sine(e.parameters.values[1]);const auto y=m.store(m.add(m.mul(ty,m.constant(20.0)),m.load(first_y)));e.position.y = easeAllowZero(e.position.y,y,fp::bits(20.0),m.precision);put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.01)));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(0.006)));
 }
 if(behavior == EnemyBehavior::MirageFirstNonspell){
  if(!signedRemainder(e.age,e.parameters.counters[0])){auto group=random.integer_bits(1,precision,true);auto start=m.mul(random.real_number(fp::bits(160.0),precision),m.constant(0.1));start.negative=!start.negative;auto x=m.store(start);
   const auto emit=[&](){const auto index=make(group);if(index<0)return;auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = x;b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = vertical(fp::bits(1.2));b.behavior = ProjectileBehavior::ColorGate;b.counters[0] = group;};
   while(fp::real(x)<=400.){if(signedWord(p.difficulty)<=1){emit();x=m.store(m.add(m.load(x),q(e.parameters.values[2])));emit();group=1-group;}else{emit();group=1-group;}x=m.store(m.add(m.load(x),q(e.parameters.values[2])));}
  }
 }else if(behavior == EnemyBehavior::MirageSecondNonspell){
  if(signedWord(e.age)>=100&&!signedRemainder(e.age,e.parameters.counters[0])){const auto index=make(0);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = px;b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = vertical(e.parameters.values[2]);b.behavior = ProjectileBehavior::ColorGate;b.counters[0] = 0;}}
  for(const auto period : {e.parameters.counters[1], e.parameters.counters[2]}) if(!signedRemainder(e.age, period)){const auto index=make(1);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];const auto x=random.real_number(fp::bits(4000.0),precision);b.position.x = m.store(m.add(m.mul(x,m.constant(0.1)),m.constant(-8.0)));b.position.y = e.position.y;const auto vx=random.real_number(fp::bits(200.0),precision);b.velocity.x = m.store(m.add(m.mul(vx,m.constant(0.001)),m.constant(-0.1)));b.velocity.y = vertical(e.parameters.values[3]);b.behavior = ProjectileBehavior::ColorGate;b.counters[0] = 1;}}
 }else if(behavior == EnemyBehavior::MirageThirdNonspell){
  const auto first=signedRemainder(e.age,e.parameters.counters[0]);const bool second=first!=0&&signedRemainder(e.age,e.parameters.counters[0])==6;
  if(!first||second){std::uint64_t angle=0;for(std::uint32_t i=0;signedWord(i)<=signedWord(e.parameters.counters[1]);++i){const auto index=make(second?1u:0u);if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = fp::bits(192.0);b.position.y = fp::bits(224.0);b.behavior = ProjectileBehavior::MirageVolley;b.values[0] = m.store(second?m.sub(q(e.parameters.values[1]),m.load(angle)):m.add(q(e.parameters.values[0]),m.load(angle)));b.values[1] = p.reals[second?1:0];b.values[2] = 0;b.values[3] = p.reals[2];b.counters[0] = second?1u:0u;}angle=m.store(m.add(m.load(angle),q(e.parameters.values[2])));}auto& angleOrigin = e.parameters.values[second ? 1 : 0]; angleOrigin = m.store(m.add(m.load(angleOrigin), m.load(e.parameters.values[second ? 4 : 3])));}
 }else THKKD_THROW((std::out_of_range("Stage4 early enemy outside73..76")));
 if(!signedRemainder(p.frame,100)){p.integers[3]=1-p.integers[3];pool.sounds.raise(SoundCue::Switch);}
}
}
