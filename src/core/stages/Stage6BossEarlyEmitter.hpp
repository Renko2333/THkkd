// 发射入口保留玩家状态引用，原函数进入后才读取瞄准坐标。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void stage6_boss_early_emit(ProjectilePools& pool,const ProjectileEmission& input,const PlayerState& player,
 const PatternParameters& parameters,Random& random,RandomPrecision precision,GameMath& math){
 emit_projectiles(pool,input,player.position.x,player.position.y,parameters,random,precision,math);
}
}
