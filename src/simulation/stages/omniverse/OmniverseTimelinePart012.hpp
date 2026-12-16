#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part0(){
 if(t().subphase==0){begin(0,2,150.0);return;}if(t().subphase!=1||frame()!=0)return;
 actions.beginAttack(60,6000,spells::TanukiSlumber);enemy().animation = 0;enemy().behavior = 139;enemy().age = 260;integer(0)=0;
}
inline void Engine::part1(){
 if(t().subphase==0){begin(1,4,50.0);return;}if(t().subphase!=1)return;
 if(frame()==0){actions.beginAttack(60,36000,spells::MotherAndDaughter);s.boss.clock.graceSeconds=5;return;}
 if(frame()==60){effect(12,{{255,255,255}});real(0)=crt_sse2::bits(0.5);real(1)=crt_sse2::bits(0.016);real(2)=crt_sse2::bits(0.03);real(3)=0x3ff0000000000000ull;real(4)=crt_sse2::bits(150.0);integer(0)=5;integer(1)=255;integer(2)=0;integer(3)=5;integer(4)=55;return;}
 if(signed_frame()<100)return;
 if(frame()==100){enemy().behavior = 140;enemy().parameters.values[0] = 0;}
 switch(integer(0)){
 case 0:integer(2)+=5;if(integer(2)==255)integer(0)=1;break;
 case 1:integer(1)-=5;if(integer(1)==0)integer(0)=2;break;
 case 2:integer(3)+=5;if(integer(3)==255)integer(0)=3;break;
 case 3:integer(2)-=5;if(integer(2)==0)integer(0)=4;break;
 case 4:integer(1)+=5;if(integer(1)==255)integer(0)=5;break;
 case 5:integer(3)-=5;if(integer(3)==0)integer(0)=0;break;
 default:break;
 }
 if(signedRemainder(frame(),5)==0){
  auto slot=allocate(0,0,{{integer(1),integer(2),integer(3)}});
  if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto value=sine(real(0));b.position.x = m.store(m.add(m.mul(value,m.constant(192.0)),m.constant(192.0)));b.position.y = crt_sse2::bits(-20.0);b.behavior = 196;b.values[0] = real(0);b.values[1] = signedRemainder(frame(),80)<=signedWord(integer(4))?0:real(4);b.counters[0] = 1;}
  slot=allocate(0,0,{{integer(1),integer(2),integer(3)}});
  if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto value=sine(real(0)^0x8000000000000000ull);b.position.x = m.store(m.add(m.mul(value,m.constant(192.0)),m.constant(192.0)));b.position.y = crt_sse2::bits(468.0);b.behavior = 196;b.values[0] = real(0)^0x8000000000000000ull;const auto low=signedWord(80u-integer(4));b.values[1] = signedRemainder(frame(),80)>=low&&signedRemainder(frame(),80)<=80?0:real(4);b.counters[0] = 0xffffffffu;}
 }
 real(0)=m.store(m.add(m.load(real(0)),m.load(real(1))));real(4)=m.store(m.add(m.load(real(4)),m.constant(0.02)));if(frame()==1700)integer(4)=60;
}
inline void Engine::part2(){
 if(t().subphase==0){begin(2,5,100.0);return;}if(t().subphase!=1||frame()!=0)return;
 actions.beginAttack(60,37000,spells::Flood);enemy().behavior = 141;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(1.2);enemy().parameters.counters[0] = 0;
}
}
