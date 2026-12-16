// 原敌47..50完整行为；字段落点、发射顺序及原IDIV故障边界按原指令保留。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_first_enemy_late(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& projectiles,
    std::uint64_t player_x,std::uint64_t player_y,StageState& parameters,Random& random,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    const auto c=[](double value){return binary64(fp::bits(value));};
    const auto r=[&](std::uint64_t offset){return binary64(offset);};
    const auto w=[&](std::uint64_t& offset,Number value){offset = to_binary64(value);};
    const auto pick=[&](std::array<std::uint64_t,6> values){return selectRank<std::uint64_t>(parameters.difficulty,values);};
    const auto count=[&](std::array<std::uint32_t,6> values){return selectRank<std::uint32_t>(parameters.difficulty,values);};
    const auto fire=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint32_t n,
                       std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern){
        emit_projectiles(projectiles,{{kind,group,color,blend,255,1,41},enemy.position.x,enemy.position.y,n,spacing,speed,angle,absolute,pattern},player_x,player_y,parameters,random,precision);
    };
    const auto age=signedWord(enemy.age);
    if(behavior == EnemyBehavior::RisingWave){
        if(age<=220)w(enemy.position.y,subtract(r(enemy.position.y),c(2.0),bits));
        else{w(enemy.position.x,add(r(enemy.position.x),r(enemy.velocity.x),bits));if(fp::real(enemy.position.x)< -20.||fp::real(enemy.position.x)>404.)enemy.active = 0;}
        if(age>=100&&signedRemainder(enemy.age,enemy.parameters.counters[0])==signedWord(enemy.parameters.counters[1])){
            const bool positive=fp::real(enemy.velocity.x)>0.;
            const auto speed=pick({fp::bits(1.7),fp::bits(2.0),fp::bits(2.5),fp::bits(3.0),0,0});
            const auto spacing=pick({fp::bits(0.5),fp::bits(0.5),fp::bits(0.4),fp::bits(0.4),0,0});
            const auto n=count({3,3,5,5,0,0});
            fire(1,0,positive?std::array<std::uint32_t,3>{{255,0,64}}:std::array<std::uint32_t,3>{{64,0,255}},2,n,spacing,speed,0,0,LaunchPattern::Ramp);
        }return;
    }
    if(behavior == EnemyBehavior::DriftingWave){
        w(enemy.position.x,add(r(enemy.position.x),r(enemy.velocity.x),bits));w(enemy.position.y,add(r(enemy.position.y),r(enemy.velocity.y),bits));w(enemy.velocity.y,multiply(r(enemy.velocity.y),c(0.98),bits));
        const auto d=signedWord(parameters.difficulty);
        const bool periodic=age>=170&&d>1&&age%80==10;
        if(age==10||age==90||(age==170&&d<=1)||periodic){
            const auto angle=fp::bits(fp::real(player_y)>=fp::real(enemy.position.y)?angle::halfPi:-angle::halfPi);
            auto speed=pick({fp::bits(1.4),fp::bits(2.0),fp::bits(2.5),fp::bits(3.0),0,0});
            if(age!=10)speed=to_binary64(multiply(binary64(speed),c(age==90?1.1:1.2),bits));
            const auto color=age==10?std::array<std::uint32_t,3>{{255,0,0}}:age==90?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{0,0,255}};
            fire(2,0,color,2,1,0,speed,angle,1,LaunchPattern::Straight);
            if((age==10&&parameters.difficulty==3)||(age==90&&d>=1)||age>=170)
                fire(0,0,{{255,0,255}},0,1,0,fp::bits(periodic?2.5:2.0),0,0,LaunchPattern::Straight);
        }
        if(fp::real(enemy.position.x)< -20.||fp::real(enemy.position.y)>468.0)enemy.active = 0;
        return;
    }
    if(behavior == EnemyBehavior::GroupDescent){
        if(age<=50){w(enemy.position.y,add(r(enemy.position.y),r(enemy.velocity.y),bits));w(enemy.velocity.y,multiply(r(enemy.velocity.y),c(0.98),bits));return;}
        if(age<=450){
            if(age<=150){w(enemy.position.x,add(add(r(enemy.parameters.values[0]),r(enemy.parameters.values[0]),bits),r(enemy.position.x),bits));w(enemy.parameters.values[0],multiply(r(enemy.parameters.values[0]),c(0.91),bits));}
            if(enemy.kind==5){
                if(signedWord(parameters.difficulty)>=1&&signedRemainder(enemy.age,count({160,90,56,40,0,0}))==0){
                    const auto speed=pick({fp::bits(1.4),fp::bits(2.1),fp::bits(2.5),fp::bits(2.9),0,0});
                    fire(2,1,{{255,0,255}},2,1,0,speed,0,0,LaunchPattern::Straight);
                }
            }else{
                if(signedRemainder(enemy.age,parameters.integers[0])==signedWord(enemy.parameters.counters[0])){
                    const auto angle=enemy.parameters.values[2];
                    const auto speed=pick({fp::bits(1.2),fp::bits(1.6),fp::bits(2.0),fp::bits(2.4),0,0});
                    fire(12,2,{{enemy.parameters.counters[3],enemy.parameters.counters[4],enemy.parameters.counters[5]}},0,1,fp::bits(0.5),speed,angle,1,LaunchPattern::Straight);
                }
                w(enemy.parameters.values[2],subtract(r(enemy.parameters.values[2]),c(0.55),bits));
            }return;
        }
        if(age>=500){w(enemy.position.x,subtract(r(enemy.position.x),r(enemy.parameters.values[1]),bits));w(enemy.parameters.values[1],multiply(r(enemy.parameters.values[1]),c(0.978),bits));w(enemy.position.y,subtract(r(enemy.position.y),c(1.1),bits));if(fp::real(enemy.position.y)< -20.)enemy.active = 0;}
        return;
    }
    if(behavior == EnemyBehavior::ThirdStageSentinel){
        if(age<=50){enemy.position.x = easeToward(enemy.position.x,fp::bits(192.0),fp::bits(20.0),bits);enemy.position.y = easeToward(enemy.position.y,fp::bits(224.0),fp::bits(20.0),bits);return;}
        if(age<=650){
            if(signedRemainder(enemy.age,enemy.parameters.counters[0])==0){
                fire(12,0,{{0,enemy.parameters.counters[1],enemy.parameters.counters[1]}},0,enemy.parameters.counters[2],enemy.parameters.values[0],enemy.parameters.values[1],enemy.parameters.values[2],1,LaunchPattern::Straight);
                if(signedWord(enemy.parameters.counters[1])>3)enemy.parameters.counters[1] = enemy.parameters.counters[1]-3u;
                w(enemy.parameters.values[2],add(r(enemy.parameters.values[2]),r(enemy.parameters.values[3]),bits));w(enemy.parameters.values[3],add(r(enemy.parameters.values[3]),c(0.027),bits));
            }return;
        }
        if(age>=700){w(enemy.position.x,subtract(r(enemy.position.x),c(2.0),bits));w(enemy.position.y,subtract(r(enemy.position.y),c(1.3),bits));if(fp::real(enemy.position.y)<-30.0)enemy.active = 0;}
        return;
    }
    THKKD_THROW((std::out_of_range("Stage3 late enemy behavior outside 47..50")));
}
}
