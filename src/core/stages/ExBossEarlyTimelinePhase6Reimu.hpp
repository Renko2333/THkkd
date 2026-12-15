#pragma once
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase6_reimu(){
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = constant(0x6d23e0);enemy().parameters.values[1] = constant(0x6d1a90);enemy().parameters.values[2] = constant(0x6b25f8);enemy().parameters.values[3] = constant(0x6b25f8);}
    else if(stage.frame==150){ex_boss_early_timeline_name(context.spell_name,0x6c5d08);services.configure_phase(1,60,extra.boss_hp_multiplier*20000u,131);}
    else if(stage.frame==210){effect(12,{{255,0,0}});real(0)=constant(0x6d1a08);costume(3);}
    else if(stage.frame==250){const auto slot=allocate_projectile(pool,{26,1,{{255,0,0}},2,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 140;b.clearProtected = 1;}enemy().behavior = 0;}
}
}}
