#pragma once
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::simple_enemy(){
 auto& b=enemies.enemies[index];
 if(enemies.enemies[index].behavior == EnemyBehavior::MotherAndDaughter){auto value=sine(b.parameters.values[0]);b.position.x = m.store(m.add(m.mul(value,m.constant(70.0)),m.constant(192.0)));b.parameters.values[0] = m.store(m.add(m.load(b.parameters.values[0]),m.constant(0.014)));return;}
 if(enemies.enemies[index].behavior == EnemyBehavior::RevolvingEmitter){auto value=cosine(b.parameters.values[2]);b.position.x = m.store(m.add(m.mul(value,m.load(b.parameters.values[3])),m.load(b.parameters.values[0])));value=sine(b.parameters.values[2]);b.position.y = m.store(m.add(m.mul(m.mul(value,m.load(b.parameters.values[3])),m.constant(0.9)),m.load(b.parameters.values[1])));b.parameters.values[2] = m.store(m.add(m.mul(m.integer(b.parameters.counters[0]),m.constant(0.004)),m.load(b.parameters.values[2])));b.parameters.values[3] = m.store(m.add(m.load(b.parameters.values[3]),m.constant(0.7)));if(le(m.constant(420.0),m.load(b.parameters.values[3]))||lt(m.load(b.position.y),m.constant(-150.0)))b.active = 0;return;}
 THKKD_THROW((std::out_of_range("Omniverse simple enemy behavior")));
}
}
