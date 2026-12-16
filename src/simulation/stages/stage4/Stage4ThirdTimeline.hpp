// 四面后半段676B70..6772E6；池满仍推进横向出敌游标，保留选择器调用顺序。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void stage4_third_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,Random&,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto pick=[&](std::array<std::uint32_t,6> values){return selectRank<std::uint32_t>(stage.difficulty,values);};
    const auto spawn=[&]()->Enemy*{const auto index=allocate_enemy(enemies);return index<0?nullptr:&enemies.enemies[static_cast<std::size_t>(index)];};
    const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = items;e.behavior = behavior;};
    const auto frame=signedWord(stage.frame);
    if(stage.frame==50){
        for(std::int32_t side=-1;side<=1;side+=2)if(auto* e=spawn()){
            header(*e,5,8000,1,69);e->position.x = m.store(m.integer(static_cast<std::uint32_t>(side*185+192)));e->position.y = crt_sse2::bits(-30.0);
            e->parameters.values[0] = m.store(m.add(m.mul(m.integer(static_cast<std::uint32_t>(side)),m.constant(angle::halfPi)),m.constant(angle::halfPi)));
            e->parameters.counters[0] = pick({{150,130,110,90,0,0}});e->age = side==-1?0:pick({{75,65,55,45,0,0}});
        }
    }else if(stage.frame==200||stage.frame==400){
        const bool first=stage.frame==200;
        for(std::uint32_t i=0;i<12;++i)if(auto* e=spawn()){
            header(*e,1,160,first?1u:2u,70);e->position.x = crt_sse2::bits(first?-30.0:414.0);e->position.y = first?0:crt_sse2::bits(30.0);
            const auto offset=m.mul(m.integer(i),m.constant(0.13));
            e->parameters.values[0] = m.store(first?m.add(offset,m.constant(0.8)):m.sub(m.constant(-0.8),offset));
            e->parameters.values[1] = m.store(m.add(m.mul(m.integer(i),m.constant(0.06)),m.constant(0.07)));
            e->parameters.values[2] = m.store(m.add(m.mul(m.integer(i),m.constant(first?0.2:0.11)),m.constant(0.5)));
            e->parameters.counters[0] = pick({{150,130,110,90,0,0}});e->parameters.counters[1] = pick({{1u-i%2,1,1,1,0,0}});
        }
    }else if(frame>=1000&&frame<=1600){
        if(stage.frame==1000){stage.reals[0]=crt_sse2::bits(0.12);stage.reals[1]=crt_sse2::bits(192.0);}
        if(frame%40==0){
            if(auto* e=spawn()){
                header(*e,0,200,2,71);e->position.x = stage.reals[1];e->position.y = crt_sse2::bits(-20.0);e->parameters.values[0] = crt_sse2::bits(5.0);
                e->parameters.counters[0] = pick({{90,85,70,60,0,0}});
            }
            stage.reals[1]=m.store(m.add(m.load(stage.reals[1]),m.constant(64.0)));
            if(crt_sse2::real(stage.reals[1])>352.0)stage.reals[1]=m.store(m.sub(m.load(stage.reals[1]),m.constant(320.0)));
        }
    }else if(stage.frame==1800){
        stage.integers[3]=60;stage.integers[4]=90;
        for(std::int32_t side=-1;side<=1;side+=2)if(auto* e=spawn()){
            header(*e,side==-1?3u:4u,6000,3,72);e->position.x = crt_sse2::bits(192.0);e->position.y = crt_sse2::bits(-30.0);e->parameters.values[0] = crt_sse2::bits(-angle::halfPi);
            e->parameters.values[1] = m.store(m.mul(m.integer(static_cast<std::uint32_t>(side)),m.constant(0.02)));e->parameters.counters[0] = pick({{44,36,28,24,0,0}});e->parameters.counters[1] = static_cast<std::uint32_t>(side);
        }
    }else if(stage.frame==3500)clear_projectiles(projectiles,100);
    else if(stage.frame==3540){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
