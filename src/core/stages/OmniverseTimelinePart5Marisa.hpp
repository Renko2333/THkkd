#pragma once
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part5_marisa(){
 if(frame()==0){actions.beginAttack(60,600,spells::TreeOfKnowledge);s.protection.graceSeconds=4;return;}
 if(frame()==60){effect_at(10,{{0,0,255}},crt_sse2::bits(192.0),crt_sse2::bits(384.0));enemy().parameters.values[1] = crt_sse2::bits(-200.0);return;}
 const auto item_header=[&](Item& b){b.active = 1;b.reward = 3;b.age = 50;b.homing = 0;};const auto item_motion=[&](Item& b){b.drift.x = 0;b.drift.y = 0;b.fallSpeed = crt_sse2::bits(1.5);};
 if(frame()==100){secondary(0).phase = 1;for(unsigned col=0;col<5;++col)for(unsigned row=0;row<5;++row){const auto slot=find_free_item(s.items);if(slot==-1)continue;auto& b=item(static_cast<std::uint32_t>(slot));item_header(b);b.kind = col==0||col==4?3u:col==1||col==3?0u:4u;b.position.x = m.store(m.integer(172+col*10));b.position.y = m.store(m.integer(0u-20u-row*10));item_motion(b);}integer(0)=0;integer(1)=0;integer(2)=0;integer(3)=0;return;}
 if(signed_frame()<160)return;
 if(frame()==160){enemy().position.x = crt_sse2::bits(-200.0);enemy().parameters.values[0] = enemy().position.x;}
 else if(frame()==260){std::uint64_t direction=0;if(s.options_context.weapon==0){std::uint64_t high=0,low=crt_sse2::bits(384.0);for(unsigned i=0;i<4;++i){const auto x=s.options.options[i].position.x;if(lt(m.load(high),m.load(x)))high=x;if(gt(m.load(low),m.load(x)))low=x;}direction=m.store(m.sub(m.sub(m.load(high),m.constant(192.0)),m.sub(m.constant(192.0),m.load(low))));if(compare(m.load(0),m.load(direction))==0){auto value=random.real_number(0x3ff0000000000000ull,precision);direction=m.store(m.sub(m.add(value,value),m.constant(1.0)));}}
  else{auto value=random.real_number(0x3ff0000000000000ull,precision);direction=m.store(m.sub(m.add(value,value),m.constant(1.0)));}
  if(lt(m.load(0),m.load(direction))){enemy().position.x = crt_sse2::bits(-200.0);enemy().parameters.values[0] = crt_sse2::bits(30.0);}else{enemy().position.x = crt_sse2::bits(584.0);enemy().parameters.values[0] = crt_sse2::bits(354.0);}enemy().position.y = crt_sse2::bits(416.0);enemy().parameters.values[1] = crt_sse2::bits(416.0);s.boss_presentation.spell_ring_reals[0]=enemy().position.x;s.boss_presentation.spell_ring_reals[1]=enemy().position.y;
 }
 if(signedRemainder(frame(),20)==0){const auto slot=find_free_item(s.items);if(slot!=-1){auto& b=item(static_cast<std::uint32_t>(slot));item_header(b);b.kind = integer(0)==0?0u:integer(0)==1?3u:4u;b.position.x = s.player.position.x;b.position.y = crt_sse2::bits(-20.0);item_motion(b);}
  const auto color=integer(0)==0?std::array<std::uint32_t,3>{{255,0,0}}:integer(0)==1?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{0,255,0}};const auto y=crt_sse2::bits(-20.0),x=s.player.position.x;emit({{9,2,color,2,255,0,41},x,y,1,0,crt_sse2::bits(1.5),crt_sse2::bits(angle::halfPi),1,0});const auto old=integer(0);++integer(0);if(old==2)integer(0)=0;
 }
 if(signedRemainder(frame(),80)==40){const auto slot=find_free_item(s.items);if(slot!=-1){auto& b=item(static_cast<std::uint32_t>(slot));item_header(b);if(integer(2)==0){b.kind = 5;b.position.x = crt_sse2::bits(100.0);}else{b.kind = 7;b.position.x = crt_sse2::bits(284.0);}b.position.y = crt_sse2::bits(-100.0);item_motion(b);auto value=rnd(6283.0);auto angle=m.store(m.mul(value,m.constant(0.001)));const bool first=integer(2)==0;const auto color=first?std::array<std::uint32_t,3>{{0,255,255}}:std::array<std::uint32_t,3>{{255,255,0}};
   for(unsigned i=0;i<9;++i){value=sine(angle);const auto y=m.store(m.add(m.mul(value,m.constant(60.0)),m.load(b.position.y)));value=cosine(angle);const auto x=m.store(m.add(m.mul(value,m.constant(60.0)),m.load(b.position.x)));emit({{1,2,color,2,255,0,41},x,y,1,0,crt_sse2::bits(1.5),crt_sse2::bits(angle::halfPi),1,0});angle=m.store(m.add(m.load(angle),m.constant(0.6981317007977333)));}
   const auto y=b.position.y,x=b.position.x;emit({{2,2,color,2,255,0,41},x,y,1,0,crt_sse2::bits(1.5),crt_sse2::bits(angle::halfPi),1,0});
  }integer(2)=1u-integer(2);
 }
 auto speed=crt_sse2::bits(2.0);while(signedWord(integer(1))>=1){const auto y=enemy().position.y,x=enemy().position.x;emit({{10,1,{{255,0,127}},0,255,0,41},x,y,4,crt_sse2::bits(0.65),speed,0,0,0});--integer(1);speed=m.store(m.add(m.load(speed),m.constant(0.3)));}
 speed=crt_sse2::bits(1.7);while(signedWord(integer(3))>=1){const auto y=enemy().position.y,x=enemy().position.x;emit({{11,1,{{127,0,255}},0,255,0,41},x,y,3,crt_sse2::bits(0.5),speed,0,0,0});--integer(3);speed=m.store(m.add(m.load(speed),m.constant(0.7)));enemy().parameters.values[1] = m.store(m.sub(m.load(enemy().parameters.values[1]),m.constant(0.7)));}
}
}
