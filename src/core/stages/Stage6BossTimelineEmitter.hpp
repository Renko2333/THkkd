// 在原发射函数入口之后读取玩家坐标，保留回调修改的共享现场。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void stage6_boss_timeline_emit(ProjectilePools& pools,const ProjectileEmission& input,const PlayerState& player,
 const PatternParameters& parameters,Random& random,RandomPrecision precision,GameMath& math){
 emit_projectiles(pools,input,player.position.x,player.position.y,parameters,random,precision,math);
}
}
