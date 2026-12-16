// 原 63F1D0、63EF50、63ED00、63EA90、63E620 的完整敌行为 24..28。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CeilToInt32.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage2_first_enemy(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& projectiles,
    std::uint64_t player_x,std::uint64_t player_y,StageState& parameters,Random& random,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    const auto c=[](double a){return binary64(fp::bits(a));};
    const auto pick=[&](std::array<std::uint64_t,6> values){return selectRank<std::uint64_t>(parameters.difficulty,values);};
    const auto count=[&](std::array<std::uint32_t,6> values){return selectRank<std::uint32_t>(parameters.difficulty,values);};
    const auto fire=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t n,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern){
        ProjectileEmission input{{kind,group,color,0,255,1,41},enemy.position.x,enemy.position.y,n,spacing,speed,angle,absolute,pattern};
        emit_projectiles(projectiles,input,player_x,player_y,parameters,random,precision);
    };
    switch(behavior){
    case EnemyBehavior::SecondStageDescent:{
        enemy.position.y = to_binary64(add(binary64(enemy.position.y),binary64(enemy.velocity.y),bits));
        enemy.velocity.y = to_binary64(subtract(binary64(enemy.velocity.y),c(0.03),bits));
        if(fp::real(enemy.position.y)<=-20.)enemy.active = 0;
        if(enemy.age!=100u-parameters.difficulty*10u)return;
        enemy.velocity.y = fp::bits(-3.0);
        if(signedWord(parameters.difficulty)<1&&(enemy.parameters.counters[1]&1u)==0)return;
        const bool odd=enemy.parameters.counters[0]!=0;
        const auto speed=pick({fp::bits(1.5),fp::bits(1.8),fp::bits(2.0),fp::bits(2.0),0,0});
        const auto spacing=pick({fp::bits(0.52),fp::bits(0.32),fp::bits(0.22),fp::bits(0.18),0,0});
        const auto n=count(odd?std::array<std::uint32_t,6>{{5,7,9,11,0,0}}:std::array<std::uint32_t,6>{{6,8,10,12,0,0}});
        fire(0,0,odd?std::array<std::uint32_t,3>{{255,96,32}}:std::array<std::uint32_t,3>{{240,140,0}},n,spacing,speed,0,0,LaunchPattern::Straight);return;
    }
    case EnemyBehavior::WideSway:{
        enemy.position.x = to_binary64(add(multiply(trig::sine(enemy.parameters.values[0]),c(128.0),bits),c(192.0),bits));
        enemy.position.y = to_binary64(add(binary64(enemy.position.y),c(1.5),bits));
        enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]),c(0.03),bits));
        if(fp::real(enemy.position.y)>=460.)enemy.active = 0;
        if(enemy.age==20){
            const auto spacing=pick({fp::bits(0.68),fp::bits(0.34),fp::bits(0.15),fp::bits(0.12),0,0});const auto n=count({2,5,7,9,0,0});
            fire(11,1,{{255,0,0}},n,spacing,fp::bits(1.5),0,0,LaunchPattern::Straight);
        }else if(enemy.age==60&&signedWord(parameters.difficulty)>=2){
            const auto spacing=pick({fp::bits(0.5),fp::bits(0.34),fp::bits(0.32),fp::bits(0.25),0,0});const auto n=count({1,3,11,13,0,0});
            fire(10,2,{{255,0,255}},n,spacing,fp::bits(2.0),fp::bits(angle::halfPi),1,LaunchPattern::Straight);
        }return;
    }
    case EnemyBehavior::RisingArc:case EnemyBehavior::SideArc:{
        enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]),binary64(enemy.parameters.values[1]),bits));
        const auto angle=radians(enemy.parameters.values[0],bits);
        const auto cosine=trig::cosine(angle);enemy.position.x = to_binary64(add(multiply(cosine,c(128.0),bits),binary64(enemy.parameters.values[2]),bits));
        enemy.position.y = to_binary64(add(multiply(trig::sine(angle),c(128.0),bits),c(-10.0),bits));
        if(enemy.age==(behavior == EnemyBehavior::RisingArc?28u:68u)||(signedWord(parameters.difficulty)>=2&&enemy.age==(behavior == EnemyBehavior::RisingArc?56u:120u))){
            for(std::uint32_t i=0;signedWord(i)<=signedWord(count({0,2,3,4,0,0}));++i){
                parameters.integers[0]=0;parameters.integers[1]=10;
                std::array<std::uint64_t,6> values{};
                values[3]=to_binary64(subtract(c(2.4),multiply(integer(i),c(0.5),bits),bits));
                values[2]=to_binary64(subtract(c(2.2),multiply(integer(i),c(0.6),bits),bits));
                values[1]=to_binary64(subtract(c(2.0),multiply(integer(i),c(0.5),bits),bits));
                values[0]=to_binary64(subtract(c(1.3),multiply(integer(i),c(0.4),bits),bits));
                const auto speed=pick(values);
                fire(10,0,behavior == EnemyBehavior::RisingArc?std::array<std::uint32_t,3>{{0,i<<6,255u-(i<<5)}}:std::array<std::uint32_t,3>{{i<<6,255u-(i<<5),0}},3,fp::bits(0.25),speed,0,0,LaunchPattern::Ramp);
            }
        }
        if(behavior == EnemyBehavior::RisingArc){if(fp::real(enemy.position.y)<=-20.)enemy.active = 0;}
        else if(fp::real(enemy.position.x)< -20.||fp::real(enemy.position.x)>404.)enemy.active = 0;
        return;
    }
    case EnemyBehavior::SecondStageGuard:{
        if(signedWord(enemy.age)<=100){
            enemy.position.y = to_binary64(add(binary64(enemy.position.y),binary64(enemy.parameters.values[0]),bits));
            enemy.parameters.values[0] = to_binary64(multiply(binary64(enemy.parameters.values[0]),c(0.95),bits));
            if(enemy.age==100){const auto hp=to_binary64(multiply(integer(enemy.hp),c(0.01),bits));enemy.hp = ceil_to_int32(hp);}return;
        }
        const auto age=signedWord(enemy.age);
        if((age>=128&&age<=158)||(age>=224&&age<=256)){
            if(age%8==0){
                const auto speed=to_binary64(add(binary64(pick({fp::bits(1.3),fp::bits(1.8),fp::bits(2.0),fp::bits(2.0),0,0})),c(1.0),bits));
                const auto spacing=pick({fp::bits(0.3),fp::bits(0.18),fp::bits(0.14),fp::bits(0.14),0,0});const auto n=count({5,9,11,11,0,0});
                fire(11,0,{{0,0,255}},n,spacing,speed,fp::bits(angle::halfPi),1,LaunchPattern::Straight);
            }
        }else if((age>=180&&age<=200)||(age>=260&&age<=280)){
            if(age%5==0){
                const auto speed=to_binary64(add(binary64(pick({fp::bits(1.3),fp::bits(1.8),fp::bits(2.0),fp::bits(2.0),0,0})),c(2.0),bits));
                const auto spacing=pick({fp::bits(0.3),fp::bits(0.14),fp::bits(0.12),fp::bits(0.12),0,0});const auto n=count({6,10,12,12,0,0});
                fire(11,0,{{255,128,0}},n,spacing,speed,fp::bits(angle::halfPi),1,LaunchPattern::Straight);
            }
        }else if(age>=430){
            enemy.position.x = to_binary64(add(binary64(enemy.position.x),c(1.0),bits));
            enemy.position.y = to_binary64(subtract(binary64(enemy.position.y),c(1.5),bits));
            if(fp::real(enemy.position.y)<=-20.)enemy.active = 0;
        }return;
    }
    default:THKKD_THROW((std::out_of_range("Stage2 first enemy behavior outside 24..28")));
    }
}
}
