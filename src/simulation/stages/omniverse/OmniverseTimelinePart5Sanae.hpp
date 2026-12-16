#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part5_sanae(){
 if(signed_frame()>=100){if(signed_frame()>=380){const auto target=s.player.position.x;extended::ease(enemy().parameters.values[0],target,crt_sse2::bits(120.0),m.precision);auto value=sine(enemy().parameters.values[2]);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.constant(170.0)),m.constant(224.0)));enemy().parameters.values[2] = m.store(m.add(m.load(enemy().parameters.values[2]),m.load(enemy().parameters.values[3])));if(ge(m.constant(0.015),m.load(enemy().parameters.values[3])))enemy().parameters.values[3] = m.store(m.add(m.load(enemy().parameters.values[3]),m.constant(0.0001)));}const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(enemy().position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(enemy().position.y)));real(0)=m.store(trig::atan2(dy,dx));}
 if(frame()==0){actions.beginAttack(60,20000,spells::Lilith);s.boss.clock.graceSeconds=4;enemy().parameters.values[2] = crt_sse2::bits(-angle::halfPi);enemy().parameters.values[3] = 0;enemy().parameters.values[0] = crt_sse2::bits(192.0);auto value=sine(enemy().parameters.values[2]);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.constant(170.0)),m.constant(224.0)));return;}
 if(frame()==60){effect(12,{{255,255,255}});return;}
 if(frame()==100){
  constexpr double radii[6]{72.8,72.8,80.60000000000001,80.60000000000001,91.0,91.0};constexpr double angles[6]{0.54,-0.54,0.315,-0.315,0.14,-0.14};
  for(unsigned group=0;group<3;++group){const std::array<std::uint32_t,3> color=group==0?std::array<std::uint32_t,3>{{0,127,255}}:group==1?std::array<std::uint32_t,3>{{127,255,0}}:std::array<std::uint32_t,3>{{255,0,127}};const auto rotation=group==0?crt_sse2::bits(-2.0943951023932):group==1?0:crt_sse2::bits(2.0943951023932);
   for(unsigned shape=0;shape<10;++shape){const auto slot=allocate(11,1,color);if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = shape<6?crt_sse2::bits(radii[shape]):m.store(m.integer((shape-5)*26u));b.values[1] = shape<6?crt_sse2::bits(angles[shape]):0;b.values[2] = rotation;auto value=cosine(m.store(m.add(m.add(m.load(real(0)),m.load(b.values[2])),m.load(b.values[1]))));b.position.x = m.store(m.add(m.mul(value,m.load(b.values[0])),m.load(enemy().position.x)));value=sine(m.store(m.add(m.add(m.load(real(0)),m.load(b.values[2])),m.load(b.values[1]))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[0])),m.load(enemy().position.y)));b.behavior = 156;b.clearProtected = 1;}
  }
  const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(enemy().position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(enemy().position.y)));auto angle=m.store(trig::atan2(dy,dx));
  for(unsigned i=0;i<12;++i){const auto slot=allocate(1,0,{{200,0,0}},0,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 211;auto value=cosine(angle);b.velocity.x = m.store(value);value=sine(angle);b.velocity.y = m.store(value);b.speed = 0;b.values[0] = crt_sse2::bits(30.0);b.values[1] = crt_sse2::bits(3.0);}angle=m.store(m.add(m.load(angle),m.constant(0.5235987755983)));}return;
 }
 if(frame()==130){effect(12,{{0,127,255}});return;}if(frame()==180){effect(12,{{127,255,0}});return;}if(frame()==230){effect(12,{{255,0,127}});return;}
 if(frame()!=170&&frame()!=220&&frame()!=270)return;const unsigned group=frame()==170?0u:frame()==220?1u:2u;const auto first=random_integer(1);const auto angle=first?0:crt_sse2::bits(angle::pi);
 constexpr double rates[3]{0.2,0.4,0.3},speeds[3]{3.5,5.0,8.0},scales[3]{5.7,5.6,5.5};
 for(unsigned i=0;i<50;++i){const auto slot=allocate(15,0,group==0?std::array<std::uint32_t,3>{{16,32,64}}:group==1?std::array<std::uint32_t,3>{{32,64,16}}:std::array<std::uint32_t,3>{{64,16,32}},2,0);
  if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = angle;b.values[1] = group==0?crt_sse2::bits(-2.0943951023932):group==1?0:crt_sse2::bits(2.0943951023932);b.values[2] = crt_sse2::bits(rates[group]);b.values[3] = crt_sse2::bits(speeds[group]);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.speed = crt_sse2::bits(scales[group]);b.angle = group==0?m.store(m.sub(m.load(real(0)),m.constant(2.0943951023932))):group==1?real(0):m.store(m.add(m.load(real(0)),m.constant(2.0943951023932)));b.behavior = i==0?209u:210u;b.counters[0] = i==0?group*72u:integer(0);b.age = 0u-i*(group==0?1u:group==1?2u:7u);b.clearProtected = 1;}integer(0)=static_cast<std::uint32_t>(slot);
 }
}
}
