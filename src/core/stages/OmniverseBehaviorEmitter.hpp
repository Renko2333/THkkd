#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void omniverse_behavior_emit(ProjectilePools& pool,const ProjectileEmission& emission,const PlayerState& player,const PatternParameters& parameters,Random& random,RandomPrecision precision,GameMath& math){emit_projectiles(pool,emission,player.position.x,player.position.y,parameters,random,precision,math);}
}
