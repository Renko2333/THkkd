#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile216(){
 auto& b=pool.bullets[index];ease(b.position.x,b.values[1],b.values[0]);ease(b.position.y,b.values[2],b.values[0]);
 if(b.age==0){const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(b.position.y)));auto target=atan2(dy,dx);auto angle=m.store(m.sub(target,m.mul(m.load(b.values[3]),m.constant(3.0))));
  for(unsigned arm=0;arm<7;++arm){for(unsigned j=0;j<8;++j){const auto green=random_integer(127);const auto slot=allocate(9,0,{{255,green,0}},2,0);if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));auto value=cosine(angle);child.position.x = m.store(m.add(m.mul(value,m.constant(40.0)),m.load(b.position.x)));value=sine(angle);child.position.y = m.store(m.add(m.mul(value,m.constant(40.0)),m.load(b.position.y)));child.behavior = ProjectileBehavior::LightShard;value=cosine(angle);child.velocity.x = m.store(value);value=sine(angle);child.velocity.y = m.store(value);child.speed = fp::bits(3.0);child.values[0] = m.store(m.integer(7u-j));child.age = 0u-2u*j;}angle=m.store(m.add(m.load(angle),m.load(b.values[3])));}
  b.values[3] = m.store(m.sub(m.load(b.values[3]),m.constant(0.002)));return;
 }
 if(b.age==40){b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.99)));b.values[1] = s.player.position.x;const auto value=rnd(600.0);b.values[2] = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(30.0)));return;}
 if(b.age==b.counters[0]){b.age = 0xffffffffu;b.counters[0] = b.counters[0]-1u;}
}
inline void Engine::projectile224(){
 if(signedWord(frame())<340||signedRemainder(frame(),300)!=40)return;auto& b=pool.bullets[index];const auto color=random_integer(4);constexpr std::array<std::array<std::uint32_t,3>,5> colors{{{{255,0,0}},{{0,0,255}},{{0,255,0}},{{0,255,255}},{{255,127,0}}}};
 if(color>=colors.size())THKKD_THROW((std::out_of_range("Omniverse random color outside original initialized domain")));
 const auto effect_index=spawnColoredEffect(s.effects,pool.sounds,color,100,EnemyBehavior::RevolvingEmitter,fp::bits(192.0),fp::bits(140.0));auto& source=effect(static_cast<std::uint32_t>(effect_index));auto value=rnd(6283.0);auto angle=m.store(m.mul(value,m.constant(0.001)));
 for(unsigned i=0;i<130;++i){
  if(i%10>=3){const auto slot=allocate(1,1,colors[color],2,0);if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.position.x;child.values[1] = b.position.y;child.values[2] = angle;child.values[3] = fp::bits(50.0);child.counters[0] = p().integers[3];value=cosine(child.values[2]);child.position.x = m.store(m.add(m.mul(value,m.load(child.values[3])),m.load(child.values[0])));value=sine(child.values[2]);child.position.y = m.store(m.add(m.mul(m.mul(value,m.load(child.values[3])),m.constant(0.9)),m.load(child.values[1])));child.behavior = ProjectileBehavior::LifeAndDeathShard;child.clearProtected = 1;}}
  else{const auto slot=allocate_enemy(enemies);if(slot!=-1){auto& child=enemy(static_cast<std::uint32_t>(slot));child.kind = source.enemyKind;child.maxHp = source.enemyHp;child.hp = child.maxHp;child.behavior = source.enemyBehavior;child.parameters.values[0] = b.position.x;child.parameters.values[1] = b.position.y;child.parameters.values[2] = angle;child.parameters.values[3] = fp::bits(50.0);child.parameters.counters[0] = p().integers[3];value=cosine(child.parameters.values[2]);child.position.x = m.store(m.add(m.mul(value,m.load(child.parameters.values[3])),m.load(child.parameters.values[0])));value=sine(child.parameters.values[2]);child.position.y = m.store(m.add(m.mul(m.mul(value,m.load(child.parameters.values[3])),m.constant(0.9)),m.load(child.parameters.values[1])));}}
  angle=m.store(m.add(m.load(angle),m.constant(0.04833219467061231)));
 }
 p().integers[3]=0u-p().integers[3];
}
}
