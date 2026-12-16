// 原敌69..72；按原顺序保留signed除法、移动前缀、环上双点发射及原配置53。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage4_third_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,std::uint64_t px,std::uint64_t py,
    StageState& p,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto q=[&](std::uint64_t offset){return m.load(offset);};
    const auto put=[&](std::uint64_t& offset,binary_float::Number value){offset = m.store(value);};
    const auto age=[&](){return signedWord(e.age);};
    const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint64_t x,std::uint64_t y,
        std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern){
        emit_projectiles(pool,{{kind,0,color,blend,255,1,41},x,y,count,spacing,speed,angle,absolute,pattern},px,py,p,random,precision);
    };
    if(behavior == EnemyBehavior::RotatingVolley){
        if(!signedRemainder(e.age,e.parameters.counters[0])){
            const auto angle=e.parameters.values[0];
            const auto spacing=selectRank<std::uint64_t>(p.difficulty,{{0,fp::bits(angle::halfPi),fp::bits(angle::quarterPi),fp::bits(angle::quarterPi),0,0}});
            const auto count=selectRank<std::uint32_t>(p.difficulty,{{1,3,5,5,0,0}});
            emit(2,{{210,16,230}},2,e.position.x,e.position.y,count,spacing,fp::bits(1.2),angle,1,LaunchPattern::Straight);
        }
        if(signedWord(p.frame)>=3300){
            if(fp::real(e.position.x)<192.){put(e.position.x,m.sub(q(e.position.x),m.constant(0.5)));if(fp::real(e.position.x)< -30.)e.active = 0;}
            else{put(e.position.x,m.add(q(e.position.x),m.constant(0.5)));if(fp::real(e.position.x)>414.)e.active = 0;}
        }else e.position.y = easeToward(e.position.y,py,fp::bits(100.0),m.precision);
        return;
    }
    if(behavior == EnemyBehavior::BurstCycle){
        const auto cycle=signedRemainder(e.age,e.parameters.counters[0]);
        if(cycle<=30){if(cycle%10==0&&e.parameters.counters[1]==1)emit(10,{{255,255,0}},0,e.position.x,e.position.y,1,0,e.parameters.values[2],0,0,LaunchPattern::Straight);}
        else{put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));}
        if(fp::real(e.position.x)< -30.||fp::real(e.position.x)>414.)e.active = 0;
        return;
    }
    if(behavior == EnemyBehavior::DivingWave){
        put(e.position.y,m.add(m.add(m.load(fp::bits(1.)),q(e.parameters.values[0])),q(e.position.y)));put(e.parameters.values[0],m.mul(q(e.parameters.values[0]),m.constant(0.97)));
        if(!signedRemainder(e.age,e.parameters.counters[0])&&age()<418){
            const auto count=selectRank<std::uint32_t>(p.difficulty,{{1,2,3,3,0,0}});
            emit(0,{{255,0,0}},0,e.position.x,e.position.y,count,fp::bits(0.32),fp::bits(2.0),fp::bits(angle::pi),0,LaunchPattern::FourthStageWave);
        }
        if(fp::real(e.position.y)>478.)e.active = 0;
        return;
    }
    if(behavior == EnemyBehavior::SidePair){
        if(age()<=100){put(e.position.x,m.add(m.mul(q(e.parameters.values[1]),m.constant(50.0)),q(e.position.x)));put(e.position.y,m.add(q(e.position.y),m.constant(1.4)));}
        else if(age()>=160&&age()<=1200){
            if(!signedRemainder(e.age,e.parameters.counters[0])){
                for(unsigned side=0;side<2;++side){
                    const auto angle=[&](){return side?m.store(m.add(q(e.parameters.values[0]),m.constant(angle::pi))):e.parameters.values[0];};
                    const auto sine=trig::sine(angle());const auto y=m.store(m.add(m.mul(sine,m.constant(64.0)),q(e.position.y)));
                    const auto cosine=trig::cosine(angle());const auto x=m.store(m.add(m.mul(cosine,m.constant(64.0)),q(e.position.x)));
                    const auto blue=e.parameters.counters[1]==0xffffffffu?255u:0u;const auto red=e.parameters.counters[1]==0xffffffffu?0u:255u;
                    emit(1,{{red,255,blue}},0,x,y,1,0,fp::bits(1.2),0,0,LaunchPattern::SecondaryRamp);
                }
            }
            put(e.parameters.values[0],m.add(q(e.parameters.values[0]),q(e.parameters.values[1])));
        }else if(age()>=1300){put(e.position.x,m.add(m.mul(q(e.parameters.values[1]),m.constant(25.0)),q(e.position.x)));put(e.position.y,m.sub(q(e.position.y),m.constant(1.2)));if(fp::real(e.position.y)< -30.)e.active = 0;}
        return;
    }
    THKKD_THROW((std::out_of_range("Stage4 third enemy outside69..72")));
}
}
