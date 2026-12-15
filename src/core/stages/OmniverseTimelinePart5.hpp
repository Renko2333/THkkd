#pragma once
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part5(){
 if(t().subphase==0){
  if(character()!=0&&character()!=1){begin(5,10,0x6d2d20);return;}
  const bool marisa=character()==1;
  if(frame()==1){begin(5,10,marisa?0x6d1d00:0x6d1af0);}
  else if(frame()==60){auto& b=secondary(0);b.active = 1;s.projectiles.sound_triggers[18]=1;b.position.x = constant(0x6d1a60);b.position.y = constant(marisa?0x6d1cb0:0x6d1af0);b.radius = constant(0x6d1e38);b.targetRadius = constant(marisa?0x6d1e48:0x6d2580);b.color[0] = marisa?constant(0x6d1920):0x3ff0000000000000ull;b.color[1] = constant(marisa?0x6d19c0:0x6d1920);b.color[2] = marisa?0x3ff0000000000000ull:constant(0x6d1920);b.behavior = marisa?208u:80u;b.touching = 0;b.phase = 0;enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
  else if(frame()==140)services.begin_boss_effect();else if(frame()==190){if(!marisa)secondary(0).phase = 1;secondary(0).radius = secondary(0).targetRadius;t().subphase=1;reset(0xffffffffu);}return;
 }
 if(t().subphase!=1)return;if(character()==0)part5_reimu();else if(character()==1)part5_marisa();else part5_sanae();
}
inline void Engine::part5_reimu(){
 if(frame()==0){name(0x6c5b94);services.configure_phase(1,60,28000,158);real(0)=constant(0x6d1de0);real(1)=0;real(2)=constant(0x6d1de0);integer(0)=0;return;}
 if(frame()==60){effect(12,{{255,0,0}});const auto y=s.player.position.y,x=s.player.position.x;effect_at(13,{{255,0,255}},x,y);return;}if(signed_frame()<100)return;
 if(remainder(frame(),5)==0){const auto slot=allocate(9,0,{{255,0,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = real(2);b.values[1] = constant(0x6d2580);b.values[2] = real(1);b.values[3] = 0;b.values[4] = 0;b.counters[0] = 0;if(remainder(frame(),10)==0)b.counters[1] = 0;else if(remainder(frame(),10)==5)b.counters[1] = 1;auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1a60)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1af0)));b.behavior = 207;b.clearProtected = 1;}real(2)=m.store(m.sub(m.q(real(2)),m.c(0x6d2d18)));}
 if(remainder(frame(),25)==0){const auto slot=allocate(9,0,{{255,0,255}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));const auto dx=m.store(m.sub(m.q(s.player.position.x),m.c(0x6d1a60))),dy=m.store(m.sub(m.q(s.player.position.y),m.c(0x6d1af0)));b.values[0] = m.store(math.atan2(dy,dx));b.values[1] = constant(0x6d2240);b.values[2] = real(1);b.values[3] = 0;b.values[4] = 0;b.counters[0] = 0;b.counters[1] = 2;auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1a60)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1af0)));b.behavior = 207;b.clearProtected = 1;}}
 real(0)=m.store(m.sub(m.q(real(0)),m.c(0x6d1810)));real(1)=m.store(m.add(m.q(real(1)),m.c(0x6d1928)));
}
}
