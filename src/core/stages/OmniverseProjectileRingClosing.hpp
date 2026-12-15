#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::ring_groups(std::uint32_t phase){
 auto& b=pool.bullets[index];const auto rings=[&](unsigned arms,unsigned radial,std::uint32_t angle_step,std::uint32_t shrink,bool spiral){auto value=rnd(0x6d1c60);auto angle=m.store(m.mul(value,m.c(0x6d1950)));
  for(unsigned i=0;i<arms;++i){for(unsigned j=0;j<radial;++j){const auto slot=allocate(34,0,{{0,0,0}});if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.position.x;child.values[1] = b.position.y;child.values[2] = spiral?m.store(m.add(m.mul(m.i(j),m.c(0x6d1b70)),m.q(angle))):angle;child.values[3] = spiral?constant(0x6d1a78):m.store(m.add(m.mul(m.i(j),m.c(0x6d2400)),m.c(0x6d1a78)));child.values[4] = spiral?m.store(m.mul(m.i(b.counters[1]),m.c(0x6d1d48))):0;child.values[5] = constant(shrink);finish_ring_child(child);}angle=m.store(m.add(m.q(angle),m.c(angle_step)));}
 };
 if(phase==3){if(remainder(b.age,80)!=0)return;rings(14,8,0x6d27e0,0x6d2150,false);if(signed_word(frame())>=2800){b.age = 0xffffffb0u;b.counters[0] = 4;const auto n=random_integer(1);b.counters[1] = n*2u-1u;}return;}
 if(signed_word(b.age)<0)return;
 if(phase==4){if(remainder(b.age,112)!=0)return;rings(5,11,0x6d2618,0x6d2390,true);b.counters[1] = 0u-b.counters[1];if(signed_word(frame())>=3800){b.age = 0xffffff88u;b.counters[0] = 5;const auto n=random_integer(1);b.counters[1] = n*2u-1u;}return;}
 if(remainder(b.age,140)==0)rings(11,10,0x6d27b0,0x6d27b8,false);
 if(remainder(b.age,112)!=40)return;rings(5,11,0x6d2618,0x6d2390,true);b.counters[1] = 0u-b.counters[1];if(signed_word(frame())>=4800){b.age = 0xffffff56u;b.counters[0] = 6;}
}
inline void Engine::ring_final(){
 auto& b=pool.bullets[index];if(b.age==0xffffffceu){const auto y=b.position.y,x=b.position.x;ring_effect(0,x,y);for(auto a:{0x6b25f8u,0x6d2288u,0x6d1a60u})ring_effect(0,constant(a),constant(0x6d1f98));}
 if(signed_word(b.age)<0||remainder(b.age,8)!=0)return;auto angle=constant(0x6d1b60);for(unsigned i=0;i<36;++i){const auto slot=allocate(34,0,{{0,0,0}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.position.x;child.values[1] = b.position.y;child.values[2] = angle;child.values[3] = constant(0x6d1a78);child.values[4] = 0;child.values[5] = constant(0x6d2130);finish_ring_child(child);}angle=m.store(m.add(m.q(angle),m.c(0x6d27a8)));}
}
inline void Engine::projectile219(){switch(pool.bullets[index].counters[0]){case 0:ring_initial();break;case 1:ring_waves();break;case 2:ring_fade();break;case 3:case 4:case 5:ring_groups(pool.bullets[index].counters[0]);break;case 6:ring_final();break;default:break;}}
}
