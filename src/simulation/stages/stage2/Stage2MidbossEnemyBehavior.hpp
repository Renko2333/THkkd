// 原63E110..63E5E5：二面中Boss敌行为29，保留两轮六色循环及参数重复写入。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/player/OptionsMotion.hpp"
namespace kaikeidou {
inline void update_stage2_midboss_enemy(Enemy& enemy,ProjectilePools& projectiles,std::uint64_t player_x,std::uint64_t player_y,
    StageState& parameters,Random& random,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    const auto c=[](double a){return binary64(fp::bits(a));};
    enemy.position.x = to_binary64(add(multiply(trig::cosine(enemy.parameters.values[0]),c(50.0),bits),c(192.0),bits));
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]),c(0.017),bits));
    enemy.position.y = easeToward(enemy.position.y,fp::bits(160.0),fp::bits(10.0),bits);
    if(enemy.parameters.counters[0]!=1||signedRemainder(enemy.age,parameters.integers[1])!=0)return;
    constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{0,0,255}},{{255,0,255}},{{255,0,0}},{{255,255,0}},{{0,255,0}},{{0,255,255}}}};
    const auto fire=[&](unsigned color,std::uint64_t angle,std::uint64_t speed,bool first){
        ProjectileEmission input{{first?11u:1u,first?2:1,colors[color],first?2u:0u,255,first?0u:1u,41},enemy.position.x,enemy.position.y,1,0,speed,angle,first?1u:0u,first?LaunchPattern::MagneticWhirlpool:LaunchPattern::Straight};
        emit_projectiles(projectiles,input,player_x,player_y,parameters,random,precision);
    };
    for(std::uint32_t ring=0;ring<=4;++ring){
        parameters.integers[0]=0u-ring*4u;
        for(unsigned color=0;color<=5;++color){
            const auto angle=to_binary64(add(multiply(integer(color),c(1.0471975511966),bits),binary64(enemy.parameters.values[1]),bits));
            fire(color,angle,parameters.reals[3],true);
        }
    }
    enemy.parameters.counters[1] = enemy.parameters.counters[1]+1u;
    const auto threshold=selectRank<std::uint32_t>(parameters.difficulty,{{4,4,5,5,0,0}});
    if(enemy.parameters.counters[1]==threshold){
        enemy.parameters.counters[1] = 0;enemy.parameters.counters[2] = enemy.parameters.counters[2]+1u;
        const auto end=selectRank<std::uint32_t>(parameters.difficulty,{{0,0,3,4,0,0}});
        auto ring=selectRank<std::uint32_t>(parameters.difficulty,{{0,0,0xfffffffeu,0xfffffffdu,0,0}});
        for(;signedWord(ring)<=signedWord(end);++ring){
            for(unsigned color=0;color<=5;++color){
                const auto angle=to_binary64(add(multiply(integer(color+enemy.parameters.counters[2]),c(1.0471975511966),bits),multiply(integer(ring),c(0.12),bits),bits));
                const auto base=selectRank<std::uint64_t>(parameters.difficulty,{{fp::bits(1.7),fp::bits(2.0),fp::bits(2.3),fp::bits(2.5),0,0}});
                const auto speed=to_binary64(add(binary64(base),multiply(integer(ring),c(0.3),bits),bits));
                fire(color,angle,speed,false);
            }
        }
    }
    enemy.parameters.values[1] = to_binary64(add(binary64(enemy.parameters.values[1]),binary64(parameters.reals[2]),bits));
}
}
