#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
template<class RandomSource> inline void ex_boss_middle_timeline_emit(ProjectilePools& pool,const ProjectileEmission& a,const PlayerState& player,const PatternParameters& p,RandomSource& random,RandomPrecision precision,GameMath& math){emit_projectiles(pool,a,player.position.x,player.position.y,p,random,precision,math);}
}
