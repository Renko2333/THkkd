// 三面中Boss完整679360..679750，缓存入口Boss槽并保留服务后的字段重读。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/stages/Stage3SecondConstants.hpp"
namespace kaikeidou {
namespace stage3_second_detail {
template<std::size_t N> inline void copy_name(std::array<std::uint8_t,64>& target,const std::array<std::uint8_t,N>& source){
    std::size_t i=0;for(;i+4<=N;i+=4)std::memcpy(target.data()+i,source.data()+i,4);
    if(i+2<=N){std::memcpy(target.data()+i,source.data()+i,2);i+=2;}if(i<N)target[i]=source[i];
}
}
inline void stage3_second_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,
    EffectPool& effects,BossPhaseContext& phase,BossStageContext& context,
    StagePatternContext& extra,StageBossServices& services){
    using namespace stage3_second_detail;
    auto boss=phase.boss_index;
    const auto enemy=[&]() -> Enemy& {return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
    const auto pick=[&](std::array<std::uint32_t,6> values){return values[stage.difficulty<6?stage.difficulty:3];};
    const auto integer=[](std::uint32_t value){return binary_float::to_binary64(binary_float::integer(value));};
    const auto effect=[&](std::uint32_t r,std::uint32_t g,std::uint32_t b){
        const auto y=enemy().position.y,x=enemy().position.x;const auto color=services.color(r,g,b);
        allocate_effect(effects,projectiles.sound_triggers,{12,color,x,y});
    };
    switch(stage.subphase){
    case 0:
        if(stage.frame==1){boss=static_cast<std::uint32_t>(services.allocate_boss(2));enemy().behavior = 14;
            enemy().position.x = crt_sse2::bits(414.0);enemy().position.y = crt_sse2::bits(83.0);
            enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(140.0);}
        else if(stage.frame==60)services.dialog(4);
        break;
    case 1:
        if(stage.frame==1)services.begin_boss_effect();
        else if(stage.frame==40){stage.subphase=2;stage.frame=0;effect(0,255,0);}
        break;
    case 2:
        if(stage.frame==1){services.configure_phase(0,30,extra.boss_hp_multiplier*13000u,0xfffffff6u);
            enemy().behavior = 51;enemy().parameters.counters[0] = 0;stage.integers[0]=pick({{3,4,5,6,0,0}});
            stage.integers[1]=pick({{3,3,4,5,0,0}});stage.integers[2]=pick({{160,140,120,120,0,0}});}
        break;
    case 3:
        if(stage.frame==1){enemy().behavior = 14;enemy().parameters.counters[0] = 1;
            enemy().parameters.values[0] = integer(enemy().parameters.counters[0]*120u+192u);enemy().parameters.values[1] = crt_sse2::bits(120.0);}
        else if(stage.frame==140){effect(0,255,255);
            switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6930);break;case 1:copy_name(context.spell_name,name_6c6948);break;case 2:copy_name(context.spell_name,name_6c6960);break;case 3:copy_name(context.spell_name,name_6c6978);break;default:break;}
            services.configure_phase(1,40,11000,27);enemy().position.x = integer(enemy().parameters.counters[0]*120u+192u);
            enemy().position.y = crt_sse2::bits(120.0);enemy().behavior = 52;enemy().parameters.counters[1] = pick({{230,220,210,210,0,0}});}
        break;
    case 4:
        if(stage.frame==32)services.retire_boss(1);
        else if(stage.frame==64){++stage.part;stage.subphase=0;stage.frame=0;}
        break;
    default:break;
    }
}
}
