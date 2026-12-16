#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::ring_groups(std::uint32_t phase){
 auto& b=pool.bullets[index];const auto rings=[&](unsigned arms,unsigned radial,double angle_step,double shrink,bool spiral){auto value=rnd(6283.0);auto angle=m.store(m.mul(value,m.constant(0.001)));
  for(unsigned i=0;i<arms;++i){for(unsigned j=0;j<radial;++j){const auto slot=allocate(34,0,{{0,0,0}});if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.position.x;child.values[1] = b.position.y;child.values[2] = spiral?m.store(m.add(m.mul(m.integer(j),m.constant(0.07)),m.load(angle))):angle;child.values[3] = spiral?crt_sse2::bits(400.0):m.store(m.add(m.mul(m.integer(j),m.constant(14.0)),m.constant(400.0)));child.values[4] = spiral?m.store(m.mul(m.integer(b.counters[1]),m.constant(0.014))):0;child.values[5] = crt_sse2::bits(shrink);finish_ring_child(child);}angle=m.store(m.add(m.load(angle),m.constant(angle_step)));}
 };
 if(phase==3){if(signedRemainder(b.age,80)!=0)return;rings(14,8,0.4487989505128286,3.2,false);if(signedWord(frame())>=2800){b.age = 0xffffffb0u;b.counters[0] = 4;const auto n=random_integer(1);b.counters[1] = n*2u-1u;}return;}
 if(signedWord(b.age)<0)return;
 if(phase==4){if(signedRemainder(b.age,112)!=0)return;rings(5,11,1.2566370614359201,0.88,true);b.counters[1] = 0u-b.counters[1];if(signedWord(frame())>=3800){b.age = 0xffffff88u;b.counters[0] = 5;const auto n=random_integer(1);b.counters[1] = n*2u-1u;}return;}
 if(signedRemainder(b.age,140)==0)rings(11,10,0.5711986642890546,1.85,false);
 if(signedRemainder(b.age,112)!=40)return;rings(5,11,1.2566370614359201,0.88,true);b.counters[1] = 0u-b.counters[1];if(signedWord(frame())>=4800){b.age = 0xffffff56u;b.counters[0] = 6;}
}
inline void Engine::ring_final(){
 auto& b=pool.bullets[index];if(b.age==0xffffffceu){const auto y=b.position.y,x=b.position.x;ring_effect(0,x,y);for(auto a:{30.0,354.0,192.0})ring_effect(0,crt_sse2::bits(a),crt_sse2::bits(428.0));}
 if(signedWord(b.age)<0||signedRemainder(b.age,8)!=0)return;auto angle=crt_sse2::bits(angle::halfPi);for(unsigned i=0;i<36;++i){const auto slot=allocate(34,0,{{0,0,0}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.position.x;child.values[1] = b.position.y;child.values[2] = angle;child.values[3] = crt_sse2::bits(400.0);child.values[4] = 0;child.values[5] = crt_sse2::bits(2.1);finish_ring_child(child);}angle=m.store(m.add(m.load(angle),m.constant(0.17453292519943334)));}
}
inline void Engine::projectile219(){switch(pool.bullets[index].counters[0]){case 0:ring_initial();break;case 1:ring_waves();break;case 2:ring_fade();break;case 3:case 4:case 5:ring_groups(pool.bullets[index].counters[0]);break;case 6:ring_final();break;default:break;}}
}
