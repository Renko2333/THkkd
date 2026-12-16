#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase6_reimu(){
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = fp::bits(344.0);enemy().parameters.values[1] = fp::bits(80.0);enemy().parameters.values[2] = fp::bits(30.0);enemy().parameters.values[3] = fp::bits(30.0);}
    else if(stage.frame==150){actions.beginAttack(60,stage.bossHpMultiplier*20000u,spells::AkashicRecord);}
    else if(stage.frame==210){effect(12,{{255,0,0}});real(0)=fp::bits(0.02);costume(3);}
    else if(stage.frame==250){const auto slot=allocate_projectile(pool,{26,1,{{255,0,0}},2,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 140;b.clearProtected = 1;}enemy().behavior = 0;}
}
}}
