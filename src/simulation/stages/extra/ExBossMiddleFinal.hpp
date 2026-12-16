// EX关底9..15的17个普通/次弹行为；保留固定槽读取及缓存敌索引。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_ex_boss_middle_final_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,EnemyPool& enemies,PlayerState& player,const StageState& p,const BossAttack& phase,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};


 const auto c=[](double a){return a;};
 auto& zero=pool.bubbles[0];
 auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::ReverseOrbit){b.angle = m.store(m.add(m.mul(m.integer(b.counters[0]),m.load(p.reals[0])),m.constant(0.1963495408493625)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(fp::real(b.position.y)>fp::real(b.values[9]))b.state = 0;return;}
 if(behavior == ProjectileBehavior::NestedOrbit){b.angle = m.store(m.add(m.mul(m.load(b.values[0]),m.load(b.values[2])),m.load(b.angle)));if(fp::real(b.values[2])<1.)b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(0.01)));const auto target=m.store(m.add(m.load(player.position.x),m.load(b.values[1])));b.position.x = easeToward(b.position.x,target,fp::bits(30.0),m.precision);return;}
 if(behavior == ProjectileBehavior::ChickenAndEgg){
  const auto position=[&](){auto angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[2])),m.load(zero.position.x)));angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[2])),m.load(zero.position.y)));};
  if(b.counters[0]==0){b.values[2] = easeToward(b.values[2],p.reals[2],fp::bits(15.0),m.precision);position();return;}
  if(b.counters[0]!=1)return;
  b.values[2] = easeToward(b.values[2],fp::bits(80.0),fp::bits(10.0),m.precision);
  if(fp::real(b.values[2])<=c(150.0)){
   b.values[2] = fp::bits(150.0);b.counters[0] = 0;const bool alternate=b.counters[1]!=0;
   for(unsigned j=0;j<6;++j){
    const auto direction=m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[0])),m.constant(angle::pi)));
    auto angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));auto trig=trig::sine(angle);const auto y=m.store(m.add(m.mul(trig,m.constant(120.0)),m.load(zero.position.y)));
    angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));trig=trig::cosine(angle);const auto x=m.store(m.add(m.mul(trig,m.constant(120.0)),m.load(zero.position.x)));
    emit_projectiles(pool,{{10,2,{{255,alternate?0u:255u,0}},0,255,1,41},x,y,alternate?7u:8u,fp::bits(0.4),fp::bits(alternate?1.1:1.5),direction,1,LaunchPattern::Straight},player,p,random,precision);
   }
   if(alternate)b.counters[1] = 0;
  }
  position();return;
 }
 if(behavior == ProjectileBehavior::EggHoming){const auto dx=m.store(m.sub(m.load(zero.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(zero.position.y),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));const auto distance=finite_square_root(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision);const auto speed=m.store(m.mul(distance,m.constant(0.01)));auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.x)));trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.y)));return;}
 if(behavior == ProjectileBehavior::ParallelMaze||behavior == ProjectileBehavior::ParallelMazeReverse){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));
  if(behavior == ProjectileBehavior::ParallelMaze){if(fp::real(b.position.x)>=c(392.0))b.position.x = m.store(m.sub(m.load(b.position.x),m.constant(400.0)));}else if(fp::real(b.position.x)<=c(-8.0))b.position.x = m.store(m.add(m.load(b.position.x),m.constant(400.0)));
  if(fp::real(b.position.y)>c(464.0))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];return;
 }
 if(behavior == ProjectileBehavior::GridBlack||behavior == ProjectileBehavior::GridWhite){const bool ordinary=behavior == ProjectileBehavior::GridBlack?b.gridCell()==0xffffffffu:pool.bullets[index-200u].gridCell()==1;b.position.x = m.store(m.integer(b.counters[0]*48u+(ordinary?24u:0u-2976u)));const auto& anchor=pool.bullets[1000];b.position.y = m.store(m.add(m.add(m.load(anchor.values[9]),m.constant(24.0)),m.integer(b.counters[1]*48u)));return;}
 if(behavior == ProjectileBehavior::GravityOrbit||behavior == ProjectileBehavior::CosmicDance||behavior == ProjectileBehavior::DanseDrift){
  if(behavior == ProjectileBehavior::GravityOrbit)b.angle = m.store(m.add(m.load(p.reals[0]),m.load(b.values[2])));
  auto enemy_index=phase.enemyIndex;auto angle=behavior == ProjectileBehavior::GravityOrbit?m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[2])),m.load(b.values[1]))):b.values[0];auto trig=trig::cosine(angle);
  b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[behavior == ProjectileBehavior::GravityOrbit?0:1])),m.load(enemies.slot(enemy_index).position.x)));
  enemy_index=phase.enemyIndex;angle=behavior == ProjectileBehavior::GravityOrbit?m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[2])),m.load(b.values[1]))):b.values[0];trig=trig::sine(angle);
  b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[behavior == ProjectileBehavior::GravityOrbit?0:1])),m.load(enemies.slot(enemy_index).position.y)));
  if(behavior == ProjectileBehavior::CosmicDance){b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.0038)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(1.4)));if(fp::real(b.values[1])>c(420.0))b.state = 0;}
  else if(behavior == ProjectileBehavior::DanseDrift){b.values[0] = m.store(m.sub(m.load(b.values[0]),m.constant(0.006)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.75)));if(fp::real(b.values[1])>c(300.0))b.state = 0;}return;
 }
 if(behavior == ProjectileBehavior::GravityDrift){auto trig=trig::cosine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(trig,m.load(p.reals[1])),m.load(b.position.x)));trig=trig::sine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(trig,m.load(p.reals[1])),m.load(b.position.y)));if(b.age==420)b.state = 0;return;}
 if(behavior == ProjectileBehavior::DanseOrbit){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(signedWord(b.age)<=50){b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.97)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.97)));return;}
  if(fp::real(b.velocity.y)>=0.){if(fp::real(b.position.y)>c(480.0))b.state = 0;}else if(fp::real(b.position.y)<c(-32.0))b.state = 0;
  if(fp::real(b.velocity.x)>=0.){if(fp::real(b.position.x)>c(416.0))b.state = 0;}else if(fp::real(b.position.x)<c(-32.0))b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle final behavior outside verified closure")));
}
}
