// 三面开场679780..67AA83，保留失败分配前置槽、实时参数重读与原整数回绕。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/FiniteDivide.hpp"
#include "core/stages/Stage3InitialMath.hpp"
#include "core/stages/Stage3FirstArithmetic.hpp"
namespace kaikeidou {
inline void stage3_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,BossStageContext& context,Random& random,GameMath& math,RandomPrecision precision,StageServices& services){
    using namespace binary_float;using stage3_first_detail::signed_word;
    const auto bits=static_cast<unsigned>(precision);const PreciseMath m{bits};
    const auto c=[](double value){return crt_sse2::bits(value);};const auto n=[&](double value){return binary64(c(value));};
    const auto frame=[&](){return signed_word(stage.frame);};
    const auto pick=[&](std::array<std::uint32_t,6> values){return values[stage.difficulty<6?stage.difficulty:3];};
    const auto real=[&](std::array<std::uint64_t,6> values){return values[stage.difficulty<6?stage.difficulty:3];};
    const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
    const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = items;e.behavior = behavior;};
    if(stage.frame==1)services.music(5,1);
    else if(stage.frame==20){
        for(std::uint32_t i=0;i<=9;++i)if(auto* e=spawn()){
            header(*e,i<=1?2u:i<=3?1u:0u,80,1,43);e->position.x = c(192.0);e->position.y = c(-20.0);
            const auto half=stage3_first_detail::floor_half(i),twice=m.add(half,half);
            e->parameters.values[0] = m.store(i%2?m.sub(n(9.0),twice):m.add(twice,n(-9.0)));e->parameters.values[1] = e->parameters.values[0];
        }
    }else if(stage.frame==140)services.title();
    else if(stage.frame==400||stage.frame==520){
        const bool right=stage.frame==520;
        for(std::uint32_t i=0;i<=9;++i)if(auto* e=spawn()){
            header(*e,i<=1?2u:i<=3?1u:0u,80,1,44);e->position.x = c(right?352.0:32.0);e->position.y = c(-20.0);
            e->parameters.values[0] = m.store(m.integer(right?0u-(9u-i)*2u:(9u-i)*2u));e->parameters.values[1] = m.store(m.mul(binary64(e->parameters.values[0]),n(0.3)));e->parameters.counters[0] = pick({{5,4,4,4,0,0}});
        }
    }else if(stage.frame==640||stage.frame==720||stage.frame==1200||stage.frame==1320){
        const auto count=frame()<=720?4u:8u;const auto period=frame()<=720?pick({{25,14,10,8,0,0}}):pick({{35,25,16,12,0,0}});
        for(std::uint32_t i=0;i<count;++i){
            const auto kind=stage.frame==640||stage.frame==1200?2u:0u;auto* allocated=spawn();if(allocated)allocated->kind = kind;auto& e=allocated?*allocated:context.enemy_prefix;
            e.maxHp = 50;e.hp = 50;e.drops = 1;e.parameters.values[0] = c(-256.0);e.parameters.values[1] = c(128.0);
            e.parameters.values[2] = m.store(divide(m.mul(m.integer(i),n(angle::twoPi)),m.integer(count),bits));
            const auto cosine=math.cosine(e.parameters.values[2]);e.position.x = m.store(m.add(m.mul(cosine,n(100.0)),binary64(e.parameters.values[0])));
            const auto sine=math.sine(e.parameters.values[2]);e.position.y = m.store(m.add(m.mul(sine,n(100.0)),binary64(e.parameters.values[1])));e.parameters.counters[0] = period;e.behavior = 45;
        }
    }else if(stage.frame==900){
        if(auto* e=spawn()){
            header(*e,5,2800,1,46);e->position.x = c(192.0);e->position.y = c(-20.0);e->velocity.y = c(12.0);e->parameters.values[0] = 0;
            e->parameters.values[1] = real({{c(0.32),c(0.288),c(0.26),c(0.23),0,0}});e->parameters.values[2] = real({{c(1.3),c(1.6),c(2.4),c(2.8),0,0}});
            e->parameters.counters[0] = pick({{6,5,4,3,0,0}});e->parameters.counters[1] = 0;e->parameters.counters[2] = pick({{6,7,8,9,0,0}});e->parameters.counters[3] = pick({{60,50,40,30,0,0}});
        }
    }else if(frame()>=1480&&frame()<=1620){
        if(frame()%20==0){
            if(stage.frame==1480){stage.integers[0]=120;stage.integers[1]=200;stage.integers[2]=0;}
            if(auto* e=spawn()){
                header(*e,0,60,1,47);e->position.x = m.store(m.integer(stage.integers[2]*300u+42u));e->position.y = c(468.0);e->velocity.x = m.store(m.integer(2u-stage.integers[2]*4u));
                e->parameters.counters[0] = pick({{60,50,40,30,0,0}});e->parameters.counters[1] = random.integer_bits(e->parameters.counters[0]-1u,precision,true);stage.integers[2]=1u-stage.integers[2];
            }
        }
    }else if(frame()>=2000&&frame()<=2300){
        if(frame()%15==0){
            if(stage.frame==1480)stage.integers[2]=0;
            if(auto* e=spawn()){
                e->kind = stage.integers[2];e->maxHp = signed_word(stage.integers[2])<3?150u:300u;e->hp = e->maxHp;e->drops = signed_word(stage.integers[2])<3?2u:1u;e->behavior = 48;
                e->position.x = c(384.0);e->position.y = c(-20.0);e->velocity.x = m.store(m.sub(n(-0.8),m.mul(m.integer(static_cast<std::uint32_t>(frame()%17)),n(0.11))));
                e->velocity.y = m.store(m.add(m.mul(m.integer(static_cast<std::uint32_t>(frame()%6)),n(1.5)),n(1.2)));++stage.integers[2];if(stage.integers[2]==5)stage.integers[2]=0;
            }
        }
    }else if(stage.frame==2500){
        for(std::uint32_t i=0;i<=30;++i)if(auto* e=spawn()){
            const auto kind=i==0?5u:i<=4?4u:i<=8?3u:i<=12?2u:i<=22?1u:0u;const auto hp=i==0?2000u:i<=8?200u:100u;
            e->kind = kind;e->maxHp = hp;e->hp = hp;e->drops = i<=8?1u:3u;
            if(i){const std::array<std::array<std::uint32_t,3>,5> colors{{{{255,0,0}},{{0,0,255}},{{0,255,0}},{{0,255,255}},{{255,255,0}}}};const auto& color=colors[kind];e->parameters.counters[3] = color[0];e->parameters.counters[4] = color[1];e->parameters.counters[5] = color[2];}
            e->behavior = 49;e->position.x = c(192.0);e->position.y = i?m.store(m.sub(n(-35.0),stage3_first_detail::ceil_half(i))):c(-20.0);e->velocity.y = c(7.0);
            stage.integers[0]=pick({{80,45,28,20,0,0}});
            if(!i)e->parameters.values[0] = 0;
            else if(i%2){e->parameters.values[0] = m.store(m.mul(m.sub(n(-1.0),stage3_first_detail::floor_half(i)),n(0.5)));e->parameters.counters[0] = 0;e->parameters.values[2] = m.store(m.add(n(-angle::halfPi),binary64(e->parameters.values[0])));}
            else{e->parameters.values[0] = m.store(m.mul(stage3_first_detail::floor_half(i),n(0.5)));e->parameters.counters[0] = static_cast<std::uint32_t>(signed_word(stage.integers[0])/2);e->parameters.values[2] = m.store(m.add(n(-angle::halfPi),binary64(e->parameters.values[0])));}
            e->parameters.values[1] = e->parameters.values[0];
        }
    }else if(stage.frame==3000){
        if(auto* e=spawn()){
            header(*e,5,11000,1,50);e->position.x = c(232.0);e->position.y = c(-30.0);e->parameters.counters[0] = pick({{11,9,7,5,0,0}});e->parameters.counters[1] = 255;e->parameters.counters[2] = pick({{4,7,11,15,0,0}});
            e->parameters.values[0] = stage3_initial_turn_rate(e->parameters.counters[2],bits);e->parameters.values[1] = real({{c(1.5),c(2.0),c(2.5),c(2.8),0,0}});e->parameters.values[2] = 0;e->parameters.values[3] = c(0.1);
        }
    }else if(stage.frame==3800){clear_projectiles(projectiles,100);++stage.part;stage.subphase=0;stage.frame=0;}
}
}
