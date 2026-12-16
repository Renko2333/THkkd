#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part5(){
 if(t().subphase==0){
  if(character()!=0&&character()!=1){begin(5,10,54.0);return;}
  const bool marisa=character()==1;
  if(frame()==1){begin(5,10,marisa?120.0:224.0);}
  else if(frame()==60){auto& b=secondary(0);b.active = 1;s.projectiles.sounds.raise(SoundCue::Bubble);b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(marisa?384.0:224.0);b.radius = crt_sse2::bits(800.0);b.targetRadius = crt_sse2::bits(marisa?32.0:176.0);b.color[0] = marisa?crt_sse2::bits(0.3):0x3ff0000000000000ull;b.color[1] = crt_sse2::bits(marisa?0.5:0.3);b.color[2] = marisa?0x3ff0000000000000ull:crt_sse2::bits(0.3);b.behavior = marisa?208u:80u;b.touching = 0;b.phase = 0;enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
  else if(frame()==140)actions.beginBossEffect();else if(frame()==190){if(!marisa)secondary(0).phase = 1;secondary(0).radius = secondary(0).targetRadius;t().subphase=1;reset(0xffffffffu);}return;
 }
 if(t().subphase!=1)return;if(character()==0)part5_reimu();else if(character()==1)part5_marisa();else part5_sanae();
}
inline void Engine::part5_reimu(){
 if(frame()==0){actions.beginAttack(60,28000,spells::BirthdayEve);real(0)=crt_sse2::bits(-angle::halfPi);real(1)=0;real(2)=crt_sse2::bits(-angle::halfPi);integer(0)=0;return;}
 if(frame()==60){effect(12,{{255,0,0}});const auto y=s.player.position.y,x=s.player.position.x;effect_at(13,{{255,0,255}},x,y);return;}if(signed_frame()<100)return;
 if(signedRemainder(frame(),5)==0){const auto slot=allocate(9,0,{{255,0,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = real(2);b.values[1] = crt_sse2::bits(176.0);b.values[2] = real(1);b.values[3] = 0;b.values[4] = 0;b.counters[0] = 0;if(signedRemainder(frame(),10)==0)b.counters[1] = 0;else if(signedRemainder(frame(),10)==5)b.counters[1] = 1;auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(192.0)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(224.0)));b.behavior = 207;b.clearProtected = 1;}real(2)=m.store(m.sub(m.load(real(2)),m.constant(0.4587989505128286)));}
 if(signedRemainder(frame(),25)==0){const auto slot=allocate(9,0,{{255,0,255}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));const auto dx=m.store(m.sub(m.load(s.player.position.x),m.constant(192.0))),dy=m.store(m.sub(m.load(s.player.position.y),m.constant(224.0)));b.values[0] = m.store(trig::atan2(dy,dx));b.values[1] = crt_sse2::bits(170.0);b.values[2] = real(1);b.values[3] = 0;b.values[4] = 0;b.counters[0] = 0;b.counters[1] = 2;auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(192.0)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(224.0)));b.behavior = 207;b.clearProtected = 1;}}
 real(0)=m.store(m.sub(m.load(real(0)),m.constant(0.04)));real(1)=m.store(m.add(m.load(real(1)),m.constant(0.025)));
}
}
