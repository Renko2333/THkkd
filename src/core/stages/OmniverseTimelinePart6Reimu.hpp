#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/OmniverseTimelinePart6GeometryEvents.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6_reimu(){
 if(frame()==0){name(0x6c5bd0);services.configure_phase(1,90,0,161);integer(0)=15;for(std::uint32_t i=1;signed_word(i)<=signed_word(integer(0));++i)enemy_at(i).parameters.counters[0] = 0;return;}
 if(frame()==60){effect(12,{{255,255,255}});return;}if(frame()==110){enemy().parameters.values[1] = crt_sse2::bits(-200.0);return;}if(signed_frame()<160)return;
 if(frame()==200){enemy().position.x = crt_sse2::bits(-200.0);enemy().parameters.values[0] = enemy().position.x;}
 if(signed_frame()<2400)geometry_events(*this);else geometry_late_events();geometry_update();geometry_intersections();
}
inline void Engine::geometry_late_events(){
 if(frame()==2400){enemy().position.x = crt_sse2::bits(-100.0);enemy().position.y = crt_sse2::bits(-100.0);enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(192.0);for(std::uint32_t i=1;signed_word(i)<=signed_word(integer(0));++i)enemy_at(i).parameters.counters[0] = 0;
  auto& b=enemy_at(1);b.parameters.counters[0] = 1;b.parameters.counters[1] = 0;b.parameters.values[0] = 0;b.parameters.values[1] = enemy().position.y;b.parameters.values[2] = crt_sse2::bits(384.0);b.parameters.values[3] = 0;b.parameters.values[4] = 0;
  auto& b2=enemy_at(2);b2.parameters.counters[0] = 1;b2.parameters.counters[1] = 1;b2.parameters.values[0] = enemy().position.x;b2.parameters.values[1] = 0;b2.parameters.values[2] = crt_sse2::bits(448.0);b2.parameters.values[3] = 0;b2.parameters.values[4] = 0;return;
 }
 if(frame()==2500){effect(12,{{255,255,255}});integer(1)=120;integer(2)=1;return;}
 switch(frame()){
 case 2600:case 3200:case 3800:case 4200:{const auto y=s.player.position.y,x=s.player.position.x;effect_at(13,{{255,255,255}},x,y);return;}
 case 2800:case 3100:case 3400:case 3700:case 4000:case 4300:effect(12,{{255,255,255}});return;
 case 2840:case 3140:case 3440:case 3740:case 4040:enemy().parameters.values[0] = s.player.position.x;enemy().parameters.values[1] = s.player.position.y;return;
 case 4340:enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(224.0);return;
 default:break;
 }
 const auto circle=[&](std::uint32_t index,double maximum){auto& b=enemy_at(index);b.parameters.counters[0] = 1;b.parameters.counters[1] = 2;b.parameters.values[0] = s.player.position.x;b.parameters.values[1] = s.player.position.y;b.parameters.values[2] = 0;b.parameters.values[3] = 0;b.parameters.values[4] = 0;b.parameters.values[5] = crt_sse2::bits(maximum);};
 if(frame()==2640)circle(3,300.0);else if(frame()==3240)circle(4,250.0);else if(frame()==3840)circle(5,200.0);else if(frame()==4240){circle(6,150.0);circle(7,100.0);}
}
inline void Engine::geometry_update(){
 const bool early=signed_frame()<2400;
 if(!early&&signed_frame()>=2540){--integer(2);if(integer(2)==0){integer(1)-=2;integer(2)=integer(1);const auto value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.c(0.001)));auto y=enemy().position.y,x=enemy().position.x;emit({{2,0,{{255,255,255}},2,255,1,41},x,y,10,crt_sse2::bits(0.6283185307179601),crt_sse2::bits(2.6),angle,0,0});const auto next=m.store(m.add(m.q(angle),m.c(0.31415926535898003)));y=enemy().position.y;x=enemy().position.x;emit({{2,0,{{255,255,255}},2,255,1,41},x,y,10,crt_sse2::bits(0.6283185307179601),crt_sse2::bits(1.7),next,0,0});}}
 for(std::uint32_t i=1;signed_word(i)<=signed_word(integer(0));++i){auto& b=enemy_at(i);if(b.parameters.counters[0]!=1)continue;
  if(early){b.parameters.values[0] = m.store(m.add(m.q(b.parameters.values[0]),m.q(b.parameters.values[3])));b.parameters.values[1] = m.store(m.add(m.q(b.parameters.values[1]),m.q(b.parameters.values[4])));}
  else if(i==1)b.parameters.values[1] = enemy().position.y;else if(i==2)b.parameters.values[0] = enemy().position.x;else{b.parameters.values[0] = s.player.position.x;b.parameters.values[1] = s.player.position.y;if(gt(m.q(b.parameters.values[5]),m.q(b.parameters.values[2])))b.parameters.values[2] = m.store(m.add(m.q(b.parameters.values[2]),m.c(1.0)));}
  if(b.parameters.counters[1]==0){const auto color=services.color(255,255,255);const auto y2=omniverse_timeline_convert(m.q(b.parameters.values[1]))+16u;const auto x2=omniverse_timeline_convert(m.add(m.q(b.parameters.values[0]),m.q(b.parameters.values[2])))+32u;const auto y1=omniverse_timeline_convert(m.q(b.parameters.values[1]))+16u;const auto x1=omniverse_timeline_convert(m.q(b.parameters.values[0]))+32u;services.draw_line(x1,y1,x2,y2,color,1);}
  else if(b.parameters.counters[1]==1){const auto color=services.color(255,255,255);const auto y2=omniverse_timeline_convert(m.add(m.q(b.parameters.values[1]),m.q(b.parameters.values[2])))+16u;const auto x2=omniverse_timeline_convert(m.q(b.parameters.values[0]))+32u;const auto y1=omniverse_timeline_convert(m.q(b.parameters.values[1]))+16u;const auto x1=omniverse_timeline_convert(m.q(b.parameters.values[0]))+32u;services.draw_line(x1,y1,x2,y2,color,1);}
  else if(b.parameters.counters[1]==2){const auto color=services.color(255,255,255);const auto radius=omniverse_timeline_convert(m.q(b.parameters.values[2]));const auto y=omniverse_timeline_convert(m.q(b.parameters.values[1]))+16u;const auto x=omniverse_timeline_convert(m.q(b.parameters.values[0]))+32u;services.draw_circle(x,y,radius,color,0);}
 }
}
inline void Engine::geometry_intersections(){
 for(std::uint32_t i=1;signed_word(i)<=signed_word(integer(0)-1u);++i){auto& a=enemy_at(i);if(a.parameters.counters[0]!=1)continue;
  for(std::uint32_t j=i+1;signed_word(j)<=signed_word(integer(0));++j){auto& b=enemy_at(j);if(b.parameters.counters[0]!=1)continue;std::uint64_t xs[2]{crt_sse2::bits(-99999.0),crt_sse2::bits(-99999.0)},ys[2]{};
   const auto circle_line=[&](const Enemy& circle,const Enemy& line,bool horizontal){const auto delta=m.store(m.sub(m.q(line.parameters.values[horizontal?1:0]),m.q(circle.parameters.values[horizontal?1:0])));const auto absolute=omniverse_timeline_absolute(delta);if(!le(m.q(absolute),m.q(circle.parameters.values[2])))return;const auto again=omniverse_timeline_absolute(delta);const auto angle=services.acos_bits(m.store(m.div(m.q(again),m.q(circle.parameters.values[2]))));const auto zero=m.q(0);const auto base=horizontal?(le(zero,m.q(delta))?crt_sse2::bits(angle::halfPi):crt_sse2::bits(-angle::halfPi)):(le(zero,m.q(delta))?0:crt_sse2::bits(angle::pi));
    for(unsigned k=0;k<2;++k){auto theta=m.store(k==0?m.add(m.q(base),m.q(angle)):m.sub(m.q(base),m.q(angle)));auto value=cosine(theta);xs[k]=m.store(m.add(m.mul(value,m.q(circle.parameters.values[2])),m.q(circle.parameters.values[0])));theta=m.store(k==0?m.add(m.q(base),m.q(angle)):m.sub(m.q(base),m.q(angle)));value=sine(theta);ys[k]=m.store(m.add(m.mul(value,m.q(circle.parameters.values[2])),m.q(circle.parameters.values[1])));}
   };
   if(a.parameters.counters[1]==0){if(b.parameters.counters[1]==1){xs[0]=b.parameters.values[0];ys[0]=a.parameters.values[1];}else if(b.parameters.counters[1]==2)circle_line(b,a,true);}
   else if(a.parameters.counters[1]==1){if(b.parameters.counters[1]==0){xs[0]=a.parameters.values[0];ys[0]=b.parameters.values[1];}else if(b.parameters.counters[1]==2)circle_line(b,a,false);}
   else if(a.parameters.counters[1]==2){if(b.parameters.counters[1]==0)circle_line(a,b,true);else if(b.parameters.counters[1]==1)circle_line(a,b,false);}
   for(unsigned k=0;k<2;++k)if(ge(m.q(xs[k]),m.c(0.0))&&ge(m.c(384.0),m.q(xs[k]))&&ge(m.q(ys[k]),m.c(0.0))&&ge(m.c(448.0),m.q(ys[k])))emit({{4,0,{{255,255,255}},0,255,1,41},xs[k],ys[k],1,0,crt_sse2::bits(1.5),0,0,0});
  }
 }
}
}
