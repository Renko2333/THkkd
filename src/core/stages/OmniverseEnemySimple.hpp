#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::simple_enemy(){
 auto& b=enemies.enemies[index];
 if(behavior==140){auto value=sine(b.parameters.values[0]);b.position.x = m.store(m.add(m.mul(value,m.c(0x6d1d50)),m.c(0x6d1a60)));b.parameters.values[0] = m.store(m.add(m.q(b.parameters.values[0]),m.c(0x6d1d48)));return;}
 if(behavior==145){auto value=cosine(b.parameters.values[2]);b.position.x = m.store(m.add(m.mul(value,m.q(b.parameters.values[3])),m.q(b.parameters.values[0])));value=sine(b.parameters.values[2]);b.position.y = m.store(m.add(m.mul(m.mul(value,m.q(b.parameters.values[3])),m.c(0x6d18f0)),m.q(b.parameters.values[1])));b.parameters.values[2] = m.store(m.add(m.mul(m.i(b.parameters.counters[0]),m.c(0x6d19e0)),m.q(b.parameters.values[2])));b.parameters.values[3] = m.store(m.add(m.q(b.parameters.values[3]),m.c(0x6d19d8)));if(le(m.c(0x6d19d0),m.q(b.parameters.values[3]))||lt(m.q(b.position.y),m.c(0x6d1d40)))b.active = 0;return;}
 THKKD_THROW((std::out_of_range("Omniverse simple enemy behavior")));
}
}
