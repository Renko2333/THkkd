#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy141(){
 auto& b=enemies.enemies[index];ease(b.position.x,b.parameters.values[0],fp::bits(20.0));
 if(signedRemainder(b.age,250)==249){b.parameters.values[0] = s.player.position.x;if(lt(m.load(b.parameters.values[0]),m.constant(80.0))){const auto value=rnd(200.0);b.parameters.values[0] = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(80.0)));}else if(gt(m.load(b.parameters.values[0]),m.constant(304.0))){const auto value=rnd(200.0);b.parameters.values[0] = m.store(m.sub(m.constant(304.0),m.mul(value,m.constant(0.1))));}}
 if(signedRemainder(b.age,600)==60){constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{0,0,255}},{{0,255,255}},{{0,255,0}},{{255,255,0}},{{255,0,0}},{{255,0,255}}}};const auto phase=b.parameters.counters[0];if(phase<6){b.parameters.counters[1] = colors[phase][0];b.parameters.counters[2] = colors[phase][1];b.parameters.counters[3] = colors[phase][2];}const auto y=b.position.y,x=b.position.x;const auto color=packedColor(b.parameters.counters[1],b.parameters.counters[2],b.parameters.counters[3]);allocate_effect(s.effects,pool.sounds,{12,color,x,y});return;}
 if(signedRemainder(b.age,600)!=100)return;
 const auto spawn=[&](double target_x,double target_y){const auto slot=allocate(2,0,{{b.parameters.counters[1],b.parameters.counters[2],b.parameters.counters[3]}},2,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = m.store(m.sub(m.load(b.position.y),m.constant(50.0)));child.behavior = ProjectileBehavior::Flood;child.values[0] = fp::bits(target_x);child.values[1] = fp::bits(target_y);child.values[2] = b.parameters.values[1];child.values[3] = 0;child.clearProtected = 1;};
 if(signedWord(b.parameters.counters[0])<=2){spawn(192.0,180.0);spawn(80.0,140.0);spawn(304.0,140.0);}else{spawn(142.0,140.0);spawn(242.0,140.0);}
 if(b.parameters.counters[0]==0){spawn(192.0,400.0);spawn(100.0,340.0);spawn(284.0,340.0);}
 b.parameters.values[1] = m.store(m.add(m.load(b.parameters.values[1]),m.constant(0.15)));b.parameters.counters[0] = b.parameters.counters[0]+1u;
}
}
