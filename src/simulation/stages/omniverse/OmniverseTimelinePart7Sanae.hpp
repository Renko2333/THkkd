#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part7_sanae(){
 if(frame()==0){actions.beginAttack(60,0,spells::MoreLight);}else if(frame()==100)effect(12,{{255,255,255}});if(signed_frame()<140)return;
 const auto initialize=[&](std::uint32_t slot,std::uint64_t angle,double speed){auto& b=bullet(slot);b.behavior = 226;const bool positive=random_integer(1)!=0;auto value=rnd(100.0);value=m.add(m.mul(value,m.constant(0.0001)),m.constant(0.003));if(!positive)value=negated(value);b.values[0] = m.store(value);b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);value=cosine(angle);b.velocity.x = m.store(m.mul(value,m.constant(speed)));value=sine(angle);b.velocity.y = m.store(m.mul(value,m.constant(speed)));value=rnd(6283.0);b.angle = m.store(m.mul(value,m.constant(0.001)));b.contactDisabled = 1;b.clearProtected = 1;};
 if(frame()==140){for(unsigned group=0;group<2;++group){const auto value=rnd(6283.0);enemy().parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));for(unsigned i=0;i<30;++i){const auto slot=allocate(37,group==0?3:2,{{0,0,0}},1,0);if(slot!=-1){const auto angle=m.store(m.add(m.mul(m.integer(i),m.constant(0.20943951023932)),m.load(enemy().parameters.values[0])));initialize(static_cast<std::uint32_t>(slot),angle,group==0?3.0:1.5);}}}
  enemy().behavior = 0;enemy().position.x = crt_sse2::bits(999999.0);enemy().position.y = crt_sse2::bits(-999999.0);integer(0)=10;integer(1)=10;const auto side=random_integer(1);integer(2)=side;
 }
 if(signedRemainder(frame(),45)==0){const auto kind=random_integer(signed_frame()<=1800?2u:4u);boss=static_cast<std::uint32_t>(allocate_enemy(s.enemies));if(boss!=0xffffffffu){enemy().kind = kind+100u;enemy().maxHp = 120;enemy().hp = 120;enemy().drops = 0;enemy().behavior = kind+146u;if(integer(2)!=0){enemy().position.x = crt_sse2::bits(-20.0);enemy().velocity.x = 0x3ff0000000000000ull;}else{enemy().position.x = crt_sse2::bits(404.0);enemy().velocity.x = crt_sse2::bits(-1.0);}auto value=rnd(signed_frame()<=1800?26000.0:28000.0);enemy().position.y = m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(10.0)));const auto age=random_integer(99);enemy().age = age;}integer(2)=1u-integer(2);}
 if(signedRemainder(frame(),140)==0){const auto value=rnd(6283.0);enemy().parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));for(std::uint32_t i=0;signedWord(i)<signedWord(integer(0));++i){const auto slot=allocate(37,3,{{0,0,0}},1,0);if(slot!=-1){const auto angle=m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(integer(0))),m.integer(i)),m.load(enemy().parameters.values[0])));initialize(static_cast<std::uint32_t>(slot),angle,0.3);}}if(signedWord(integer(0))<26)++integer(0);}
 else if(signedRemainder(frame(),140)==70&&signed_frame()>=1800){const auto value=rnd(6283.0);enemy().parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));for(std::uint32_t i=0;signedWord(i)<signedWord(integer(1));++i){const auto slot=allocate(37,2,{{0,0,0}},1,0);if(slot!=-1){const auto angle=m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(integer(1))),m.integer(i)),m.load(enemy().parameters.values[0])));initialize(static_cast<std::uint32_t>(slot),angle,0.3);}}if(signedWord(integer(1))<14)++integer(1);}
 part7_opacity();
}
}
