#pragma once
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6_marisa(){
 const auto clone=[&](std::uint32_t effect_index,std::uint64_t angle,std::uint64_t speed){const auto slot=allocate_enemy(s.enemies);if(slot==-1)return;auto& e=enemy_at(static_cast<std::uint32_t>(slot));auto& f=effect_view(effect_index);e.kind = f.enemyKind;e.maxHp = f.enemyHp;e.hp = e.maxHp;e.behavior = f.enemyBehavior;e.position.x = f.position.x;e.position.y = f.position.y;auto value=cosine(angle);e.velocity.x = m.store(m.mul(value,m.load(speed)));value=sine(angle);e.velocity.y = m.store(m.mul(value,m.load(speed)));};
 if(frame()==0){actions.beginAttack(60,0,spells::DefyingFate);real(0)=crt_sse2::bits(-1.4707963267949);integer(0)=0;}
 else if(frame()==60)effect_at(10,{{0,0,255}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));
 else if(frame()==110)enemy().parameters.values[1] = crt_sse2::bits(-200.0);
 else if(signed_frame()>=100&&signed_frame()<=320){if(frame()==200){enemy().position.x = crt_sse2::bits(-200.0);enemy().parameters.values[0] = enemy().position.x;}
  if(signedRemainder(frame(),20)==0){auto value=rnd(200.0);const auto y=m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(214.0)));value=rnd(200.0);const auto x=m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(182.0)));const auto effect_index=spawnColoredEffect(s.effects,s.runtime.effect_prefix,s.projectiles.sound_triggers,1,0x540be3ff,142,x,y);
   for(unsigned i=0;i<2;++i){const auto angle=real(0);value=rnd(100.0);const auto speed=m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(1.2)));clone(static_cast<std::uint32_t>(effect_index),angle,speed);value=rnd(100.0);real(0)=m.store(m.add(m.add(m.mul(value,m.constant(0.001)),m.constant(0.4)),m.load(real(0))));}
  }
 }else if(frame()==2400){enemy().position.x = crt_sse2::bits(192.0);enemy().parameters.values[0] = enemy().position.x;enemy().parameters.values[1] = crt_sse2::bits(80.0);}
 else if(frame()==2600){const auto value=rnd(6283.0);auto angle=m.store(m.mul(value,m.constant(0.001)));for(unsigned i=0;i<60;++i){const auto slot=allocate(2,1,{{0,0,0}},0,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;auto trig=cosine(angle);b.velocity.x = m.store(m.mul(trig,m.constant(0.35)));trig=sine(angle);b.velocity.y = m.store(m.mul(trig,m.constant(0.29)));b.behavior = 213;b.clearProtected = 1;}angle=m.store(m.add(m.load(angle),m.constant(0.10471975511966)));}}
 else if(signed_frame()>=2700&&signedRemainder(frame(),50)==0){const auto color=random_integer(4);const auto y=enemy().position.y,x=enemy().position.x;const auto effect_index=spawnColoredEffect(s.effects,s.runtime.effect_prefix,s.projectiles.sound_triggers,color,0x540be3ff,143,x,y);auto angle=real(0);for(unsigned i=0;i<5;++i){clone(static_cast<std::uint32_t>(effect_index),angle,0x3ff0000000000000ull);angle=m.store(m.add(m.load(angle),m.constant(1.2566370614359201)));}const auto value=rnd(100.0);real(0)=m.store(m.add(m.add(m.mul(value,m.constant(0.001)),m.constant(0.4)),m.load(real(0))));}
 if(signed_frame()<400||signed_frame()>2600)return;
 if(signedRemainder(frame(),300)==100){effect_at(10,{{0,0,255}},crt_sse2::bits(8.0),crt_sse2::bits(8.0));effect_at(10,{{0,0,255}},crt_sse2::bits(8.0),crt_sse2::bits(440.0));effect_at(10,{{0,0,255}},crt_sse2::bits(376.0),crt_sse2::bits(8.0));effect_at(10,{{0,0,255}},crt_sse2::bits(376.0),crt_sse2::bits(440.0));}
 else if(signedRemainder(frame(),300)==140){for(unsigned corner=0;corner<4;++corner)emit({{2,0,{{0,0,255}},2,255,1,41},crt_sse2::bits(corner<2?8.0:376.0),crt_sse2::bits(corner%2?440.0:8.0),1,0,crt_sse2::bits(2.0),0,0,0});}
}
}
