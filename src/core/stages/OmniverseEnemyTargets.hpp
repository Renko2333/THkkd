#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy141(){
 auto& b=enemies.enemies[index];ease(b.position.x,b.parameters.values[0],constant(0x6d1a40));
 if(remainder(b.age,250)==249){b.parameters.values[0] = s.player.position.x;if(lt(m.q(b.parameters.values[0]),m.c(0x6d1a90))){const auto value=rnd(0x6d1ab0);b.parameters.values[0] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.c(0x6d1a90)));}else if(gt(m.q(b.parameters.values[0]),m.c(0x6d2110))){const auto value=rnd(0x6d1ab0);b.parameters.values[0] = m.store(m.sub(m.c(0x6d2110),m.mul(value,m.c(0x6d1960))));}}
 if(remainder(b.age,600)==60){constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{0,0,255}},{{0,255,255}},{{0,255,0}},{{255,255,0}},{{255,0,0}},{{255,0,255}}}};const auto phase=b.parameters.counters[0];if(phase<6){b.parameters.counters[1] = colors[phase][0];b.parameters.counters[2] = colors[phase][1];b.parameters.counters[3] = colors[phase][2];}const auto y=b.position.y,x=b.position.x;const auto color=services.color(b.parameters.counters[1],b.parameters.counters[2],b.parameters.counters[3]);allocate_effect(s.effects,pool.sound_triggers,{12,color,x,y});return;}
 if(remainder(b.age,600)!=100)return;
 const auto spawn=[&](std::uint32_t target_x,std::uint32_t target_y){const auto slot=allocate(2,0,{{b.parameters.counters[1],b.parameters.counters[2],b.parameters.counters[3]}},2,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = m.store(m.sub(m.q(b.position.y),m.c(0x6d1a88)));child.behavior = 197;child.values[0] = constant(target_x);child.values[1] = constant(target_y);child.values[2] = b.parameters.values[1];child.values[3] = 0;child.clearProtected = 1;};
 if(signed_word(b.parameters.counters[0])<=2){spawn(0x6d1a60,0x6d1858);spawn(0x6d1a90,0x6d1f08);spawn(0x6d2110,0x6d1f08);}else{spawn(0x6d2108,0x6d1f08);spawn(0x6d2100,0x6d1f08);}
 if(b.parameters.counters[0]==0){spawn(0x6d1a60,0x6d1a78);spawn(0x6b25b8,0x6d20f8);spawn(0x6d20f0,0x6d20f8);}
 b.parameters.values[1] = m.store(m.add(m.q(b.parameters.values[1]),m.c(0x6d2008)));b.parameters.counters[0] = b.parameters.counters[0]+1u;
}
}
