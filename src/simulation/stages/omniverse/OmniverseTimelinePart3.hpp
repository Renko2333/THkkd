#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part3(){
 if(t().subphase==0){begin(3,6,50.0);return;}if(t().subphase!=1)return;
 if(frame()==0){actions.beginAttack(60,14000,spells::Creation);s.boss.clock.graceSeconds=6;return;}
 if(frame()==60){effect(12,{{0,255,0}});return;}if(frame()==80){effect(12,{{0,0,255}});return;}if(frame()==100){effect(12,{{255,0,0}});return;}
 if(frame()==140){
  constexpr double speeds[6]{40.0,115.0,190.0,265.0,280.0,355.0};
  constexpr double limits[4]{0.0465,0.031,1.85,0.9};
  for(unsigned i=0;i<6;++i){const auto slot=allocate(18,1,i<2?std::array<std::uint32_t,3>{{0,255,0}}:i<4?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},2,1);if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
   b.values[0] = crt_sse2::bits(angle::halfPi);b.values[1] = 0;b.values[2] = 0;b.values[3] = crt_sse2::bits(speeds[i]);if(i<4)b.values[4] = crt_sse2::bits(limits[i]);b.counters[0] = i<4?(i%2?0xffffffffu:1u):(i==4?0xffffffffu:1u);
   auto value=cosine(b.values[0]);if(i>=2&&i<4)value=cosine(m.store(m.add(m.mul(value,m.constant(1.5)),m.constant(angle::halfPi))));
   b.position.x = m.store(m.add(m.mul(value,i<4?m.load(b.values[1]):m.constant(200.0)),m.constant(192.0)));
   if(i<4){if(i>=2)value=cosine(b.values[0]);value=sine(i<2?b.values[0]:m.store(m.add(m.mul(value,m.constant(1.5)),m.constant(angle::halfPi))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(50.0)));}
   else b.position.y = m.store(m.add(m.constant(50.0),m.load(b.values[1])));
   b.angle = crt_sse2::bits(angle::halfPi);b.behavior = 199+i/2;b.clearProtected = 1;
  }return;
 }
 if(signed_frame()<500)return;
 if(signedRemainder(frame(),200)==100){effect(12,{{255,255,0}});return;}
 if(signedRemainder(frame(),200)<140||signedRemainder(frame(),200)>169)return;
 if(signedRemainder(frame(),200)==140){const auto value=random_integer(1);real(0)=value?0:crt_sse2::bits(angle::pi);const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(enemy().position.x)));const auto dy=m.store(m.sub(m.load(s.player.position.y),m.load(enemy().position.y)));real(1)=m.store(trig::atan2(dy,dx));}
 real(0)=m.store(m.add(m.load(real(0)),m.constant(0.1)));const auto slot=allocate(15,3,{{64,64,0}},2,0);if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
 b.values[0] = real(0);b.values[1] = real(1);b.values[2] = crt_sse2::bits(0.3);b.values[3] = crt_sse2::bits(2.0);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.speed = crt_sse2::bits(6.0);b.angle = real(1);b.behavior = 212;
}
}
