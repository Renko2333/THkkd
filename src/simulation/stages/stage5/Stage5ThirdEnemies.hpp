// 原敌87..89；保留重复难度分支、两次独立选择器及每个服务后的坐标重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/background/State.hpp"
namespace kaikeidou {
inline void update_stage5_third_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,
    StageState& p,const BackgroundState& background,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto q=[&](std::uint64_t at){return m.load(at);};const auto put=[&](std::uint64_t& at,binary_float::Number value){at = m.store(value);};
    const auto age=[&](){return signedWord(e.age);};
    const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t count,
        std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute){
        const auto y=e.position.y,x=e.position.x;
        emit_projectiles(pool,{{kind,group,color,0,255,1,41},x,y,count,spacing,speed,angle,absolute,LaunchPattern::Ramp},player,p,random,precision);
    };
    if(behavior == EnemyBehavior::VortexCross||behavior == EnemyBehavior::VortexSpray){
        put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));
        const auto x=fp::real(e.position.x),y=fp::real(e.position.y);
        if(x< -30.||x>414.||y< -30.||y>478.){e.active = 0;return;}
        const auto divisor=behavior == EnemyBehavior::VortexCross?p.integers[2]:p.integers[2]<<1;
        if(signedRemainder(e.age,divisor)!=0||age()>signedWord(p.integers[3]))return;
        if(behavior == EnemyBehavior::VortexCross)emit(10,0,{{0,0,255}},4,fp::bits(angle::halfPi),p.reals[1],fp::bits(angle::quarterPi),0);
        else{
            const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
            const auto speed=p.reals[1];
            const auto denominator=selectRank<std::uint32_t>(p.difficulty,{{8,9,10,11,0,0}});
            const auto spacing=turnStep(denominator,m.precision);
            const auto count=selectRank<std::uint32_t>(p.difficulty,{{8,9,10,11,0,0}});
            emit(10,0,{{0,255,0}},count,spacing,speed,angle,1);
        }
        return;
    }
    if(behavior == EnemyBehavior::VortexSpiral){
        const auto cosine=trig::cosine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(cosine,q(e.parameters.values[1])),m.load(background.reals[5])));
        const auto sine=trig::sine(e.parameters.values[0]);put(e.position.y,m.add(m.mul(sine,q(e.parameters.values[1])),m.load(background.reals[6])));
        put(e.parameters.values[1],m.sub(q(e.parameters.values[1]),m.constant(1.9)));
        if(fp::real(e.parameters.values[1])<=0.){e.active = 0;return;}
        if(signedRemainder(e.age,p.integers[2]+20u)!=0)return;
        const auto x=fp::real(e.position.x),y=fp::real(e.position.y);
        if(x<0.||x>384.||y<0.||y>448.)return;
        if(p.difficulty==0){
            emit(4,1,{{255,255,0}},1,0,fp::bits(0.3),fp::bits(angle::pi),0);
            emit(10,2,{{255,0,0}},3,fp::bits(2.0943951023932),p.reals[1],0,0);
        }else if(p.difficulty==1){
            emit(4,1,{{255,255,0}},3,fp::bits(2.0943951023932),fp::bits(0.3),fp::bits(angle::pi),0);
            emit(10,2,{{255,0,0}},3,fp::bits(2.0943951023932),p.reals[1],0,0);
        }else if(p.difficulty==1){
            // 原63290B仍比较1；保留这个不可达分支对应的两次发射。
            emit(4,1,{{255,255,0}},3,fp::bits(2.0943951023932),fp::bits(0.3),fp::bits(angle::pi),0);
            emit(10,2,{{255,0,0}},5,fp::bits(1.2566370614359201),p.reals[1],0,0);
        }else{
            emit(4,1,{{255,255,0}},5,fp::bits(1.2566370614359201),fp::bits(0.3),0,0);
            emit(10,2,{{255,0,0}},5,fp::bits(1.2566370614359201),p.reals[1],0,0);
        }
        return;
    }
    THKKD_THROW((std::out_of_range("Stage5 third enemy outside87..89")));
}
}
