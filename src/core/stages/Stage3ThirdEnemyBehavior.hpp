// 原敌53/54完整行为，保留暂停移动、难度选择顺序与逐次发射的参数重读。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage3ThirdEnemyArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_third_enemy(std::uint32_t behavior,Enemy& enemy,ProjectilePools& pool,
    std::uint64_t player_x,std::uint64_t player_y,StageState& p,Random& random,RandomPrecision precision,GameMath& math){
    using namespace binary_float;using namespace stage3_third_enemy_detail;
    const auto bits=static_cast<unsigned>(precision);const auto c=[](double a){return binary64(crt_sse2::bits(a));};
    const auto pick=[&](std::array<std::uint64_t,6> values){return stage3_third_enemy_pick_real(p.difficulty,values);};
    const auto count=[&](std::array<std::uint32_t,6> values){return stage3_third_enemy_pick_integer(p.difficulty,values);};
    const auto age=[&](){return signed_word(enemy.age);};
    const auto cull=[&](){const auto x=crt_sse2::real(enemy.position.x);if(x< -20.||x>404.)enemy.active = 0;};
    if(behavior==53){
        if(age()>=20&&age()<=100){
            if(!remainder(enemy.age,count({{50,30,22,14,0,0}}))){
                const auto speed=pick({{crt_sse2::bits(1.3),crt_sse2::bits(1.8),crt_sse2::bits(2.0),crt_sse2::bits(2.3),0,0}});
                const auto spacing=pick({{crt_sse2::bits(0.5),crt_sse2::bits(0.4),crt_sse2::bits(0.2),crt_sse2::bits(0.2),0,0}});
                const auto n=count({{3,5,7,7,0,0}});
                emit_projectiles(pool,{{11,0,{{96,64,255}},0,255,1,41},enemy.position.x,enemy.position.y,n,spacing,speed,0,0,0},player_x,player_y,p,random,precision,math);
            }
        }else{
            enemy.position.x = to_binary64(add(binary64(enemy.position.x),binary64(enemy.parameters.values[0]),bits));
            enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]),binary64(enemy.parameters.values[1]),bits));
            enemy.position.y = to_binary64(add(binary64(enemy.position.y),c(4.0),bits));cull();
        }
        return;
    }
    if(behavior!=54)THKKD_THROW((std::out_of_range("Stage3 third enemy outside 53..54")));
    if(age()<=50){enemy.position.y = to_binary64(add(binary64(enemy.position.y),binary64(enemy.parameters.values[0]),bits));return;}
    if(age()>90){enemy.position.x = to_binary64(add(binary64(enemy.position.x),binary64(enemy.parameters.values[1]),bits));cull();return;}
    const auto angle=crt_sse2::bits(crt_sse2::real(enemy.position.y)>crt_sse2::real(player_y)?-angle::halfPi:angle::halfPi);
    const auto fire=[&](std::uint32_t kind,std::uint32_t green,std::uint32_t blue,std::uint64_t x,std::uint64_t speed){
        emit_projectiles(pool,{{kind,0,{{255,green,blue}},0,255,1,41},x,enemy.position.y,1,0,speed,angle,1,2},player_x,player_y,p,random,precision,math);
    };
    const auto speed=[&](double multiplier){
        const auto base=pick({{crt_sse2::bits(1.4),crt_sse2::bits(1.6),crt_sse2::bits(2.0),crt_sse2::bits(2.4),0,0}});
        return multiplier?to_binary64(multiply(binary64(base),c(multiplier),bits)):base;
    };
    if(enemy.age==60&&signed_word(p.difficulty)>=2){
        p.integers[0]=12;p.integers[1]=18;const auto v=speed(1.25);fire(3,0,0,enemy.position.x,v);
        if(p.difficulty==3)fire(0,0,255,enemy.position.x,crt_sse2::bits(1.75));
        return;
    }
    std::uint32_t level=0,green=0;double offset{},multiplier{};
    if(enemy.age==62){level=10;offset=16.0;multiplier=1.2;green=16;}
    else if(enemy.age==64&&signed_word(p.difficulty)>=1){level=8;offset=48.0;multiplier=1.15;green=48;}
    else if(enemy.age==66){level=6;offset=96.0;multiplier=1.1;green=96;}
    else if(enemy.age==68){level=4;offset=160.0;multiplier=1.05;green=160;}
    else if(enemy.age==70&&signed_word(p.difficulty)>=2){level=2;offset=240.0;green=240;}
    else return;
    p.integers[0]=level;p.integers[1]=level+6;
    const auto first_speed=speed(multiplier);const auto right=to_binary64(add(binary64(enemy.position.x),c(offset),bits));fire(3,0,green,right,first_speed);
    const auto second_speed=speed(multiplier);const auto left=to_binary64(subtract(binary64(enemy.position.x),c(offset),bits));fire(3,0,green,left,second_speed);
}
}
