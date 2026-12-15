#pragma once
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part3(){
 if(t().subphase==0){begin(3,6,0x6d1a88);return;}if(t().subphase!=1)return;
 if(frame()==0){name(0x6c5b68);services.configure_phase(1,60,14000,156);s.protection.field_a7eab0=6;return;}
 if(frame()==60){effect(12,{{0,255,0}});return;}if(frame()==80){effect(12,{{0,0,255}});return;}if(frame()==100){effect(12,{{255,0,0}});return;}
 if(frame()==140){
  constexpr std::uint32_t speeds[6]{0x6d1ae8,0x6d2d48,0x6d1fe8,0x6d2d40,0x6d1f60,0x6d2d38};
  constexpr std::uint32_t limits[4]{0x6d2d50,0x6d2528,0x6d27b8,0x6d18f0};
  for(unsigned i=0;i<6;++i){const auto slot=allocate(18,1,i<2?std::array<std::uint32_t,3>{{0,255,0}}:i<4?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},2,1);if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
   b.values[0] = constant(0x6d1b60);b.values[1] = 0;b.values[2] = 0;b.values[3] = constant(speeds[i]);if(i<4)b.values[4] = constant(limits[i]);b.counters[0] = i<4?(i%2?0xffffffffu:1u):(i==4?0xffffffffu:1u);
   auto value=cosine(b.values[0]);if(i>=2&&i<4)value=cosine(m.store(m.add(m.mul(value,m.c(0x6d1ad0)),m.c(0x6d1b60))));
   b.position.x = m.store(m.add(m.mul(value,i<4?m.q(b.values[1]):m.c(0x6d1ab0)),m.c(0x6d1a60)));
   if(i<4){if(i>=2)value=cosine(b.values[0]);value=sine(i<2?b.values[0]:m.store(m.add(m.mul(value,m.c(0x6d1ad0)),m.c(0x6d1b60))));b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1a88)));}
   else b.position.y = m.store(m.add(m.c(0x6d1a88),m.q(b.values[1])));
   b.angle = constant(0x6d1b60);b.behavior = 199+i/2;b.clearProtected = 1;
  }return;
 }
 if(signed_frame()<500)return;
 if(remainder(frame(),200)==100){effect(12,{{255,255,0}});return;}
 if(remainder(frame(),200)<140||remainder(frame(),200)>169)return;
 if(remainder(frame(),200)==140){const auto value=random_integer(1);real(0)=value?0:constant(0x6d1860);const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(enemy().position.x)));const auto dy=m.store(m.sub(m.q(s.player.position.y),m.q(enemy().position.y)));real(1)=m.store(math.atan2(dy,dx));}
 real(0)=m.store(m.add(m.q(real(0)),m.c(0x6d1960)));const auto slot=allocate(15,3,{{64,64,0}},2,0);if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
 b.values[0] = real(0);b.values[1] = real(1);b.values[2] = constant(0x6d1920);b.values[3] = constant(0x6d1948);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.speed = constant(0x6d1908);b.angle = real(1);b.behavior = 212;
}
}
