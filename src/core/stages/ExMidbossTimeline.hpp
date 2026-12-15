// 原68ACB0..68B8A5；缓存入口Boss槽，按原顺序推进五个阶段。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/stages/ExMidbossArithmetic.hpp"
#include "core/stages/ExMidbossEmission.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/shared/EffectPool.hpp"
namespace kaikeidou {
inline void ex_midboss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,EffectPool& effects,const PlayerState& player,BossPhaseContext& phase,BossStageContext& context,Random& random,RandomPrecision precision,GameMath& math,BossStageServices& services){
    using namespace ex_midboss_detail;
    const Arithmetic m{{static_cast<unsigned>(precision)}};
    auto boss=phase.boss_index;
    const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
    const auto reset=[&](){stage.frame=0;};
    const auto costume=[&](std::uint32_t value){enemy().animation = value;enemy().animationTicks = 0;enemy().animationFrame = 0;};
    const auto target=[&](std::uint32_t y){enemy().behavior = 17;enemy().parameters.values[0] = constant(0x6d1a60);enemy().parameters.values[1] = constant(y);enemy().parameters.values[2] = constant(0x6d1ae8);enemy().parameters.values[3] = constant(0x6d1ae8);};
    const auto move_target=[&](){
        enemy().parameters.values[0] = player.position.x;
        const auto ry=random.real_number(constant(0x6d2028),precision);
        enemy().parameters.values[1] = m.store(m.add(m.mul(ry,m.c(0x6d1960)),m.c(0x6d1d50)));
        if(compare(m.c(0x6d21f0),m.q(enemy().parameters.values[0]))>0)enemy().parameters.values[0] = constant(0x6d21f0);
        else if(compare(m.c(0x6d2fa0),m.q(enemy().parameters.values[0]))<0)enemy().parameters.values[0] = constant(0x6d2fa0);
        const auto rx=random.real_number(constant(0x6d1aa8),precision);
        enemy().parameters.values[0] = m.store(m.add(m.add(rx,m.c(0x6d1b58)),m.q(enemy().parameters.values[0])));
    };
    switch(stage.subphase){
    case 0:
        if(stage.frame==1){boss=static_cast<std::uint32_t>(services.allocate_boss(6));enemy().behavior = 14;enemy().position.x = constant(0x6d1a60);enemy().position.y = constant(0x6d1b58);enemy().parameters.values[0] = constant(0x6d1a60);enemy().parameters.values[1] = constant(0x6d1f08);}
        else if(stage.frame==10)services.begin_boss_effect();
        else if(stage.frame==60){stage.subphase=1;reset();}
        break;
    case 1:
        if(stage.frame==1)target(0x6d1b38);
        else if(stage.frame==100){ex_midboss_name(context.spell_name,0x6c5f8c);services.configure_phase(1,60,27000,122);}
        else if(stage.frame==160){const auto color=services.color(0,0,255);allocate_effect(effects,pool.sound_triggers,{10,color,constant(0x6d1a60),constant(0x6d1b38)});costume(3);}
        else if(stage.frame==200){
            enemy().position.y = constant(0x6d1b38);stage.reals[0]=constant(0x6d2aa0);
            const auto slot=allocate_projectile(pool,{18,0,{{0,0,255}},2,255,1,41});
            if(slot!=-1){auto& b=pool.bullets[slot];b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 109;b.clearProtected = 1;b.speed = 0;const auto side=random.integer_bits(1,precision,true);b.counters[0] = side;b.values[0] = b.counters[0]?constant(0x6d1860):0;b.values[1] = constant(0x6d1960);}
            enemy().animation = 0;
        }
        if(signed_word(stage.frame)>=200){stage.reals[0]=m.store(m.sub(m.q(stage.reals[0]),m.c(0x6d1e00)));if(remainder(stage.frame,300)==199)move_target();}
        break;
    case 2:
        if(stage.frame==200){target(0x6d2780);ex_midboss_name(context.spell_name,0x6c5f9c);services.configure_phase(1,60,8000,123);}
        else if(stage.frame==260){const auto y=enemy().position.y,x=enemy().position.x;const auto color=services.color(255,0,0);allocate_effect(effects,pool.sound_triggers,{12,color,x,y});costume(3);}
        else if(stage.frame==300){
            for(auto& b:pool.bullets)if(b.kind==18&&b.behavior==25){b.behavior = 111;b.values[1] = constant(0x6d1960);break;}
            stage.reals[0]=constant(0x6d1f08);
            const auto slot=allocate_projectile(pool,{18,0,{{255,0,0}},2,255,1,41});
            if(slot!=-1){auto& b=pool.bullets[slot];b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 112;b.clearProtected = 1;b.values[0] = 0;}
            enemy().animation = 0;
        }
        if(signed_word(stage.frame)>=300&&remainder(stage.frame,300)==299)move_target();
        break;
    case 3:
        if(stage.frame==200){target(0x6d1d00);ex_midboss_name(context.spell_name,0x6c5fac);services.configure_phase(1,60,21000,124);costume(3);}
        else if(stage.frame==260){stage.reals[0]=constant(0x6d1b60);stage.reals[1]=0;stage.integers[0]=5;stage.integers[1]=255;stage.integers[2]=0;stage.integers[3]=5;enemy().animation = 0;}
        if(signed_word(stage.frame)>=260){
            switch(stage.integers[0]){
            case 0:stage.integers[2]+=5;if(stage.integers[2]==255)stage.integers[0]=1;break;
            case 1:stage.integers[1]-=5;if(stage.integers[1]==0)stage.integers[0]=2;break;
            case 2:stage.integers[3]+=5;if(stage.integers[3]==255)stage.integers[0]=3;break;
            case 3:stage.integers[2]-=5;if(stage.integers[2]==0)stage.integers[0]=4;break;
            case 4:stage.integers[1]+=5;if(stage.integers[1]==255)stage.integers[0]=5;break;
            case 5:stage.integers[3]-=5;if(stage.integers[3]==0)stage.integers[0]=0;break;
            default:break;
            }
            const auto emit=[&](bool second){
                auto speed=m.add(m.mul(math.sine(stage.reals[1]),m.c(0x6d19c0)),m.c(0x6d1b18));if(second)speed=m.add(speed,speed);
                const auto speed_bits=m.store(speed);
                const auto x=m.store(m.add(m.mul(math.cosine(stage.reals[0]),m.c(0x6d1a60)),m.c(0x6d1a60)));
                ex_midboss_emit(pool,{{second?2u:4u,second?1:2,{{stage.integers[1],stage.integers[2],stage.integers[3]}},second?2u:0u,255,0,41},x,constant(second?0x6d2680:0x6d1a30),1,0,speed_bits,constant(0x6d1b60),1,0},player,stage,random,precision,math);
            };
            emit(false);if(remainder(stage.frame,68)==0)emit(true);
            stage.reals[0]=m.store(m.add(m.q(stage.reals[0]),m.c(0x6d1fa8)));
            stage.reals[1]=m.store(m.add(m.q(stage.reals[1]),m.c(0x6d2fb0)));
            context.extra_reals[0]=m.store(m.add(m.q(context.extra_reals[0]),m.c(0x6d2fb8)));
        }
        break;
    case 4:if(stage.frame==32)services.retire_boss(1);else if(stage.frame==64){++stage.part;stage.subphase=0;reset();}break;
    default:break;
    }
}
}
