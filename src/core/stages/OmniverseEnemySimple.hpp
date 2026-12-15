#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::simple_enemy(){
 auto& b=enemies.enemies[index];
 if(behavior==140){auto value=sine(b.parameters.values[0]);b.position.x = m.store(m.add(m.mul(value,m.c(70.0)),m.c(192.0)));b.parameters.values[0] = m.store(m.add(m.q(b.parameters.values[0]),m.c(0.014)));return;}
 if(behavior==145){auto value=cosine(b.parameters.values[2]);b.position.x = m.store(m.add(m.mul(value,m.q(b.parameters.values[3])),m.q(b.parameters.values[0])));value=sine(b.parameters.values[2]);b.position.y = m.store(m.add(m.mul(m.mul(value,m.q(b.parameters.values[3])),m.c(0.9)),m.q(b.parameters.values[1])));b.parameters.values[2] = m.store(m.add(m.mul(m.i(b.parameters.counters[0]),m.c(0.004)),m.q(b.parameters.values[2])));b.parameters.values[3] = m.store(m.add(m.q(b.parameters.values[3]),m.c(0.7)));if(le(m.c(420.0),m.q(b.parameters.values[3]))||lt(m.q(b.position.y),m.c(-150.0)))b.active = 0;return;}
 THKKD_THROW((std::out_of_range("Omniverse simple enemy behavior")));
}
}
