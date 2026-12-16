// 原674F90..67562C；背景先更新，池满后仍推进两个角度缓存。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/background/State.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void stage5_third_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,
    BackgroundState& background,Random&,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};auto& bg=background.reals;
    const auto frame=[&](){return signedWord(stage.frame);};
    auto sine=trig::sine(bg[1]);bg[0]=m.store(m.add(m.add(m.mul(sine,m.constant(0.003)),m.constant(0.004)),m.load(bg[0])));
    sine=trig::sine(bg[3]);bg[2]=m.store(m.add(m.add(m.mul(sine,m.constant(0.003)),m.constant(0.006)),m.load(bg[2])));
    sine=trig::sine(bg[2]);bg[4]=m.store(m.mul(sine,m.constant(60.0)));
    auto cosine=trig::cosine(bg[0]);bg[5]=m.store(m.add(m.mul(cosine,m.load(bg[4])),m.constant(192.0)));
    sine=trig::sine(bg[0]);bg[6]=m.store(m.add(m.mul(sine,m.load(bg[4])),m.constant(224.0)));
    const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
    const auto header=[&](Enemy& e,std::uint32_t kind,std::uint32_t hp_base,std::uint32_t items,std::uint32_t behavior){
        e.kind = kind;e.maxHp = stage.difficulty*20u+hp_base;e.hp = e.maxHp;e.drops = items;e.behavior = behavior;
    };
    if(stage.frame==1){
        stage.reals[0]=crt_sse2::bits(-angle::halfPi);
        stage.reals[1]=selectRank<std::uint64_t>(stage.difficulty,{{crt_sse2::bits(2.0),crt_sse2::bits(2.3),crt_sse2::bits(2.6),crt_sse2::bits(3.0),0,0}});
        stage.reals[2]=crt_sse2::bits(-0.3);stage.integers[0]=100;stage.integers[1]=220;
        stage.integers[2]=selectRank<std::uint32_t>(stage.difficulty,{{50,45,40,35,0,0}});stage.integers[3]=80;
    }else if((frame()>=100&&frame()<=800)||(frame()>=1200&&frame()<=1900)){
        const bool first=frame()<=800;
        if(signedRemainder(stage.frame,first?22u:26u)==0){
            for(std::uint32_t i=0;i<3;++i)if(auto* e=spawn()){
                header(*e,first?1u:2u,100,1,first?87u:88u);
                const auto angle=m.store(m.add(m.mul(m.integer(i),m.constant(2.0943951023932)),m.load(stage.reals[0])));
                cosine=trig::cosine(angle);e->position.x = m.store(m.add(m.mul(cosine,m.constant(32.0)),m.load(bg[5])));
                sine=trig::sine(angle);e->position.y = m.store(m.add(m.mul(sine,m.constant(32.0)),m.load(bg[6])));
                cosine=trig::cosine(angle);e->parameters.values[0] = m.store(m.mul(cosine,m.constant(1.9)));
                sine=trig::sine(angle);e->parameters.values[1] = m.store(m.mul(sine,m.constant(1.9)));
            }
            stage.reals[0]=m.store(m.add(m.load(stage.reals[0]),m.constant(0.5)));
        }
    }else if(frame()>=2300&&frame()<=3200){
        if(signedRemainder(stage.frame,20)==0){
            if(auto* e=spawn()){
                header(*e,0,80,2,89);e->parameters.values[0] = stage.reals[2];e->parameters.values[1] = crt_sse2::bits(420.0);
                cosine=trig::cosine(e->parameters.values[0]);e->position.x = m.store(m.add(m.mul(cosine,m.load(e->parameters.values[1])),m.load(bg[5])));
                sine=trig::sine(e->parameters.values[0]);e->position.y = m.store(m.add(m.mul(sine,m.load(e->parameters.values[1])),m.load(bg[6])));
                e->age = stage.frame;
            }
            stage.reals[2]=m.store(m.sub(m.load(stage.reals[2]),m.constant(0.5)));
        }
    }else if(stage.frame==3650)clear_projectiles(projectiles,100);
    else if(stage.frame==3750){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
