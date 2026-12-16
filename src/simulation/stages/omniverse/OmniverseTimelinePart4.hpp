#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part4(){
 if(t().subphase==0){begin(4,8,80.0);return;}if(t().subphase!=1)return;
 if(frame()==0){actions.beginAttack(60,10000,spells::Samsara);integer(0)=0;integer(1)=65;integer(2)=1;integer(3)=120;integer(4)=1;s.boss.actor.opacity=0;s.boss.clock.immunity=1;return;}
 if(frame()==60){effect_at(10,{{0,0,255}},crt_sse2::bits(364.0),crt_sse2::bits(112.0));effect_at(10,{{0,0,255}},crt_sse2::bits(364.0),crt_sse2::bits(336.0));return;}
 if(frame()==80){effect_at(10,{{0,255,0}},crt_sse2::bits(96.0),crt_sse2::bits(20.0));effect_at(10,{{0,255,0}},crt_sse2::bits(288.0),crt_sse2::bits(20.0));return;}
 if(frame()==100){effect_at(10,{{255,0,0}},crt_sse2::bits(20.0),crt_sse2::bits(112.0));effect_at(10,{{255,0,0}},crt_sse2::bits(20.0),crt_sse2::bits(336.0));return;}
 if(frame()==120){effect_at(10,{{255,0,255}},crt_sse2::bits(96.0),crt_sse2::bits(428.0));effect_at(10,{{255,0,255}},crt_sse2::bits(288.0),crt_sse2::bits(428.0));return;}
 if(signed_frame()<160)return;
 if(signedRemainder(frame(),120)==0){s.projectiles.sounds.raise(SoundCue::Switch);++integer(0);if(integer(0)==4){integer(0)=0;integer(1)-=2;integer(3)-=2;s.boss.actor.opacity=0;s.boss.clock.immunity=1;}else if(integer(0)==3){s.boss.actor.opacity=255;s.boss.clock.immunity=0;}}
 --integer(2);if(integer(2)==0){integer(2)=integer(1);
  for(unsigned lane=0;lane<3;++lane){auto value=rnd(1200.0);auto position=m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(-8.0)));while(ge(m.constant(lane==1?392.0:456.0),m.load(position))){
   const auto slot=allocate(21,0,lane==0?std::array<std::uint32_t,3>{{0,0,255}}:lane==1?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{255,0,0}});
   if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = lane==1?position:crt_sse2::bits(lane==0?394.0:-10.0);b.position.y = lane==1?crt_sse2::bits(-10.0):position;(lane==1?b.velocity.y:b.velocity.x) = lane==0?crt_sse2::bits(-1.0):0x3ff0000000000000ull;b.behavior = 203+lane;}
   position=m.store(m.add(m.load(position),m.constant(12.0)));
  }}
 }
 --integer(4);if(integer(4)!=0)return;integer(4)=integer(3);
 for(unsigned side=0;side<2;++side){const auto value=rnd(1000.0);auto x=m.store(side==0?m.add(m.mul(value,m.constant(0.01)),m.constant(-8.0)):m.sub(m.constant(392.0),m.mul(value,m.constant(0.01))));auto y=crt_sse2::bits(458.0);
  while(side==0?ge(m.constant(392.0),m.load(x)):le(m.constant(-8.0),m.load(x))){const auto slot=allocate(21,0,{{255,0,255}});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = x;b.position.y = y;b.velocity.y = crt_sse2::bits(-0.8);b.behavior = 206;}x=m.store(side==0?m.add(m.load(x),m.constant(10.0)):m.sub(m.load(x),m.constant(10.0)));y=m.store(m.add(m.load(y),m.constant(7.0)));}
 }
}
}
