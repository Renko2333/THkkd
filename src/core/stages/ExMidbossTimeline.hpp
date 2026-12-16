// 原68ACB0..68B8A5；缓存入口Boss槽，按原顺序推进五个阶段。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/ExMidbossEmission.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/shared/EffectPool.hpp"
namespace kaikeidou {
inline void ex_midboss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,EffectPool& effects,const PlayerState& player,BossPhaseContext& phase,BossStageContext& context,Random& random,RandomPrecision precision,BattleActions& actions){
    const PreciseMath m{static_cast<unsigned>(precision)};
    auto boss=phase.boss_index;
    const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
    const auto reset=[&](){stage.frame=0;};
    const auto costume=[&](std::uint32_t value){enemy().animation = value;enemy().animationTicks = 0;enemy().animationFrame = 0;};
    const auto target=[&](double y){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(y);enemy().parameters.values[2] = crt_sse2::bits(40.0);enemy().parameters.values[3] = crt_sse2::bits(40.0);};
    const auto move_target=[&](){
        enemy().parameters.values[0] = player.position.x;
        const auto ry=random.real_number(crt_sse2::bits(500.0),precision);
        enemy().parameters.values[1] = m.store(m.add(m.mul(ry,m.constant(0.1)),m.constant(70.0)));
        if(compare(m.constant(130.0),m.load(enemy().parameters.values[0]))>0)enemy().parameters.values[0] = crt_sse2::bits(130.0);
        else if(compare(m.constant(254.0),m.load(enemy().parameters.values[0]))<0)enemy().parameters.values[0] = crt_sse2::bits(254.0);
        const auto rx=random.real_number(crt_sse2::bits(60.0),precision);
        enemy().parameters.values[0] = m.store(m.add(m.add(rx,m.constant(-30.0)),m.load(enemy().parameters.values[0])));
    };
    switch(stage.subphase){
    case 0:
        if(stage.frame==1){boss=static_cast<std::uint32_t>(actions.spawnBoss(6));enemy().behavior = 14;enemy().position.x = crt_sse2::bits(192.0);enemy().position.y = crt_sse2::bits(-30.0);enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(140.0);}
        else if(stage.frame==10)actions.beginBossEffect();
        else if(stage.frame==60){stage.subphase=1;reset();}
        break;
    case 1:
        if(stage.frame==1)target(90.0);
        else if(stage.frame==100){actions.beginAttack(60,27000,spells::HighTide);}
        else if(stage.frame==160){const auto color=packedColor(0,0,255);allocate_effect(effects,pool.sound_triggers,{10,color,crt_sse2::bits(192.0),crt_sse2::bits(90.0)});costume(3);}
        else if(stage.frame==200){
            enemy().position.y = crt_sse2::bits(90.0);stage.reals[0]=crt_sse2::bits(328.0);
            const auto slot=allocate_projectile(pool,{18,0,{{0,0,255}},2,255,1,41});
            if(slot!=-1){auto& b=pool.bullets[slot];b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 109;b.clearProtected = 1;b.speed = 0;const auto side=random.integer_bits(1,precision,true);b.counters[0] = side;b.values[0] = b.counters[0]?crt_sse2::bits(angle::pi):0;b.values[1] = crt_sse2::bits(0.1);}
            enemy().animation = 0;
        }
        if(signedWord(stage.frame)>=200){stage.reals[0]=m.store(m.sub(m.load(stage.reals[0]),m.constant(0.06)));if(signedRemainder(stage.frame,300)==199)move_target();}
        break;
    case 2:
        if(stage.frame==200){target(110.0);actions.beginAttack(60,8000,spells::LowTide);}
        else if(stage.frame==260){const auto y=enemy().position.y,x=enemy().position.x;const auto color=packedColor(255,0,0);allocate_effect(effects,pool.sound_triggers,{12,color,x,y});costume(3);}
        else if(stage.frame==300){
            for(auto& b:pool.bullets)if(b.kind==18&&b.behavior==25){b.behavior = 111;b.values[1] = crt_sse2::bits(0.1);break;}
            stage.reals[0]=crt_sse2::bits(140.0);
            const auto slot=allocate_projectile(pool,{18,0,{{255,0,0}},2,255,1,41});
            if(slot!=-1){auto& b=pool.bullets[slot];b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 112;b.clearProtected = 1;b.values[0] = 0;}
            enemy().animation = 0;
        }
        if(signedWord(stage.frame)>=300&&signedRemainder(stage.frame,300)==299)move_target();
        break;
    case 3:
        if(stage.frame==200){target(120.0);actions.beginAttack(60,21000,spells::SaltMill);costume(3);}
        else if(stage.frame==260){stage.reals[0]=crt_sse2::bits(angle::halfPi);stage.reals[1]=0;stage.integers[0]=5;stage.integers[1]=255;stage.integers[2]=0;stage.integers[3]=5;enemy().animation = 0;}
        if(signedWord(stage.frame)>=260){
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
                auto speed=m.add(m.mul(trig::sine(stage.reals[1]),m.constant(0.5)),m.constant(2.5));if(second)speed=m.add(speed,speed);
                const auto speed_bits=m.store(speed);
                const auto x=m.store(m.add(m.mul(trig::cosine(stage.reals[0]),m.constant(192.0)),m.constant(192.0)));
                ex_midboss_emit(pool,{{second?2u:4u,second?1:2,{{stage.integers[1],stage.integers[2],stage.integers[3]}},second?2u:0u,255,0,41},x,crt_sse2::bits(second?-35.0:-8.0),1,0,speed_bits,crt_sse2::bits(angle::halfPi),1,0},player,stage,random,precision);
            };
            emit(false);if(signedRemainder(stage.frame,68)==0)emit(true);
            stage.reals[0]=m.store(m.add(m.load(stage.reals[0]),m.constant(0.12)));
            stage.reals[1]=m.store(m.add(m.load(stage.reals[1]),m.constant(0.033)));
            stage.reals[2]=m.store(m.add(m.load(stage.reals[2]),m.constant(0.188)));
        }
        break;
    case 4:if(stage.frame==32)actions.retireBoss(1);else if(stage.frame==64){++stage.part;stage.subphase=0;reset();}break;
    default:break;
    }
}
}
