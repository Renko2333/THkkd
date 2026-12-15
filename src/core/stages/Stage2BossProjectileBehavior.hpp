// 原二面关底弹29..36，包含34生成35和既有-1槽别名。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage2BossArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
namespace stage2_boss_dependencies_detail {
inline void orbit_step(Projectile& p,GameMath& math,unsigned bits){
    using namespace binary_float;using stage2_midboss_detail::subtract;
    const auto c=[](double a){return binary64(crt_sse2::bits(a));};
    auto v=math.cosine(p.values[0]);p.position.x = to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(192.0),bits));
    v=math.sine(p.values[0]);p.position.y = to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(224.0),bits));
    p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[2]),bits));
    p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));
    p.values[3] = to_binary64(add(binary64(p.values[3]),c(1.7e-06),bits));
    p.values[1] = to_binary64(subtract(binary64(p.values[1]),c(1.46),bits));
    v=math.cosine(p.values[0]);const auto x=to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(192.0),bits));
    v=math.sine(p.values[0]);const auto y=to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(224.0),bits));
    const auto dx=to_binary64(subtract(binary64(x),binary64(p.position.x),bits)),dy=to_binary64(subtract(binary64(y),binary64(p.position.y),bits));p.angle = to_binary64(math.atan2(dy,dx));
}
}
inline void update_stage2_boss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,
    const StageState& parameters,const BossStageContext& stage,GameMath& math,RandomPrecision precision){
    using namespace binary_float;using stage2_midboss_detail::subtract;using stage2_midboss_detail::signed_word;const auto bits=static_cast<unsigned>(precision);auto& p=pool.bullets[index];
    const auto c=[](double a){return binary64(crt_sse2::bits(a));};
    const auto move=[&](double factor=0.0,std::uint64_t speed=0,bool local=false){
        auto value=math.cosine(p.angle);value=multiply(value,local?binary64(speed):binary64(p.speed),bits);if(factor)value=multiply(value,c(factor),bits);p.position.x = to_binary64(add(value,binary64(p.position.x),bits));
        value=math.sine(p.angle);value=multiply(value,local?binary64(speed):binary64(p.speed),bits);if(factor)value=multiply(value,c(factor),bits);p.position.y = to_binary64(add(value,binary64(p.position.y),bits));
    };
    const auto bend=[&](){p.angle = to_binary64(add(divide(multiply(binary64(p.values[1]),binary64(p.speed),bits),c(3.5),bits),binary64(p.values[0]),bits));};
    const auto cull=[&](){const auto x=crt_sse2::real(p.position.x),y=crt_sse2::real(p.position.y);if(x< -64.||y< -64.||x>448.||y>512.)p.state = 0;};
    const auto age=signed_word(p.age);
    switch(behavior){
    case 29:{
        if(age<0)return;
        if(age<=50){bend();p.values[1] = to_binary64(subtract(binary64(p.values[1]),binary64(p.values[2]),bits));move();}
        else if(age<=signed_word(80u-p.counters[0])){
            bend();p.values[1] = to_binary64(add(multiply(binary64(p.values[2]),c(1.4),bits),binary64(p.values[1]),bits));move(0.8);
            if(p.age==80u-p.counters[0]){
                p.kind = 9;if(parameters.difficulty<4){constexpr double bases[]{2.3,2.5,2.8,3.0};p.speed = to_binary64(subtract(c(bases[parameters.difficulty]),multiply(integer(p.counters[0]),c(0.35),bits),bits));}
                p.values[1] = to_binary64(subtract(binary64(p.values[1]),multiply(integer(p.counters[0]),c(0.1),bits),bits));p.angle = to_binary64(add(binary64(p.values[0]),binary64(p.values[1]),bits));
            }
        }else move();cull();return;
    }
    case 30:{
        if(age<0)return;const auto remainder=static_cast<std::uint32_t>(age%100);const bool first=remainder<=49;
        auto time=integer(remainder);if(!first)time=subtract(time,c(50.0),bits);
        const auto speed=to_binary64(add(divide(binary64(p.speed),subtract(c(10.0),multiply(time,binary64(stage.extra_reals[0]),bits),bits),bits),multiply(integer(p.age),c(0.03),bits),bits));
        bend();p.values[1] = to_binary64(first?add(binary64(p.values[1]),binary64(p.values[2]),bits):subtract(binary64(p.values[1]),binary64(p.values[2]),bits));move(0.0,speed,true);cull();return;
    }
    case 31:{
        if(age<0)return;auto value=math.cosine(p.values[0]);p.position.x = to_binary64(add(multiply(value,binary64(p.values[2]),bits),binary64(p.values[5]),bits));value=math.sine(p.values[0]);p.position.y = to_binary64(add(multiply(value,binary64(p.values[2]),bits),binary64(p.values[6]),bits));
        p.values[0] = to_binary64(add(add(binary64(p.values[4]),binary64(p.values[1]),bits),binary64(p.values[0]),bits));
        if(signed_word(p.age)<=120)p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));
        else if(signed_word(p.age)<=140){p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));p.values[1] = to_binary64(multiply(binary64(p.values[1]),c(0.9),bits));if(p.counters[1]==1)p.values[3] = to_binary64(multiply(binary64(p.values[3]),c(0.968),bits));}
        else{p.values[1] = to_binary64(multiply(binary64(p.values[1]),c(0.96),bits));p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));}
        if(crt_sse2::real(p.values[2])< -400.)p.state = 0;return;
    }
    case 32:{
        if(age<0)return;auto value=math.sine(p.values[0]);const auto x=to_binary64(add(multiply(value,c(150.0),bits),binary64(p.values[2]),bits));
        if(crt_sse2::real(x)< -13.)p.position.x = to_binary64(add(add(binary64(x),c(384.0),bits),c(26.0),bits));
        else if(crt_sse2::real(x)>397.)p.position.x = to_binary64(subtract(subtract(binary64(x),c(384.0),bits),c(26.0),bits));else p.position.x = x;
        p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[1]),bits));if(crt_sse2::real(p.values[1])<=0.0132)p.values[1] = to_binary64(add(binary64(p.values[1]),c(0.005),bits));return;
    }
    case 33:{
        if(p.counters[0]<=1){const auto first=p.counters[0]==0;auto value=math.sine(p.values[0]);p.position.x = to_binary64(add(multiply(value,c(190.0),bits),c(192.0),bits));p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[4]),bits));p.position.y = to_binary64(add(binary64(p.position.y),binary64(p.values[1]),bits));
            if(first){if(crt_sse2::real(p.position.y)<16.)p.counters[0] = 1;}
            else if(crt_sse2::real(p.values[1])<=crt_sse2::real(p.values[3])){p.values[1] = to_binary64(add(binary64(p.values[1]),c(0.015),bits));p.values[4] = to_binary64(multiply(binary64(p.values[4]),c(0.95),bits));}
            else{p.counters[0] = 2;final_projectile_recolor(pool,index,0,255,255);}
        }else{p.position.x = to_binary64(add(binary64(p.position.x),binary64(p.values[2]),bits));p.position.y = to_binary64(add(binary64(p.position.y),binary64(p.values[1]),bits));if(crt_sse2::real(p.position.y)>456.)p.state = 0;}return;
    }
    case 34:{
        auto value=math.cosine(p.values[0]);p.position.x = to_binary64(add(multiply(value,binary64(p.values[1]),bits),c(192.0),bits));value=math.sine(p.values[0]);p.position.y = to_binary64(add(multiply(value,binary64(p.values[1]),bits),c(224.0),bits));
        p.values[0] = to_binary64(subtract(binary64(p.values[0]),binary64(parameters.reals[0]),bits));if(crt_sse2::real(p.values[1])<=320.)p.values[1] = to_binary64(add(binary64(p.values[1]),c(1.0),bits));
        if(stage2_midboss_detail::remainder(p.age,parameters.integers[0]))return;
        for(std::uint32_t i=0;i<=4;++i){const auto slot=allocate_projectile(pool,{11,0,{{0,96,255}},2,255,1,41});if(slot==-1)continue;auto& child=pool.bullets[slot];
            child.behavior = 35;child.age = 0u-i*2u;child.values[0] = p.values[0];child.values[1] = p.values[1];child.values[2] = crt_sse2::bits(0.0026);child.values[3] = parameters.reals[1];stage2_boss_dependencies_detail::orbit_step(child,math,bits);
        }return;
    }
    case 35:{if(age<0)return;stage2_boss_dependencies_detail::orbit_step(p,math,bits);if(crt_sse2::real(p.values[1])<=0.)remove_projectile(pool,index,0);return;}
    case 36:{
        if(age<0)return;
        if(age>=signed_word(p.counters[0]+80u)){
            if(p.age==p.counters[0]+80u){p.kind = 9;const auto dx=to_binary64(subtract(binary64(p.position.x),c(192.0),bits)),dy=to_binary64(subtract(binary64(p.position.y),c(224.0),bits));p.angle = to_binary64(math.atan2(dy,dx));p.speed = crt_sse2::bits(0.1);p.values[3] = to_binary64(subtract(c(0.02),multiply(integer(p.counters[0]),c(0.001),bits),bits));}
            move();p.speed = to_binary64(add(binary64(p.speed),binary64(p.values[3]),bits));
        }else{bend();p.values[1] = to_binary64(add(binary64(p.values[1]),binary64(p.values[2]),bits));const auto now=signed_word(p.age);if(now>=20&&now<60)p.values[2] = to_binary64(multiply(binary64(p.values[2]),c(0.972),bits));move(now>=20?1.4:1.7);}
        cull();return;
    }
    default:THKKD_THROW((std::out_of_range("Stage2 boss projectile outside 29..36")));
    }
}
}
