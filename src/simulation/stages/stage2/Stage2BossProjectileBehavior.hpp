// 原二面关底弹29..36，包含34生成35和既有-1槽别名。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
namespace stage2_boss_dependencies_detail {
inline void orbit_step(Projectile& p,unsigned bits){
    using namespace binary_float;const auto c=[](double a){return binary64(fp::bits(a));};
    auto v=trig::cosine(p.values[0]);p.position.x = to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(192.0),bits));
    v=trig::sine(p.values[0]);p.position.y = to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(224.0),bits));
    p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[2]),bits));
    p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));
    p.values[3] = to_binary64(add(binary64(p.values[3]),c(1.7e-06),bits));
    p.values[1] = to_binary64(subtract(binary64(p.values[1]),c(1.46),bits));
    v=trig::cosine(p.values[0]);const auto x=to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(192.0),bits));
    v=trig::sine(p.values[0]);const auto y=to_binary64(add(multiply(v,binary64(p.values[1]),bits),c(224.0),bits));
    const auto dx=to_binary64(subtract(binary64(x),binary64(p.position.x),bits)),dy=to_binary64(subtract(binary64(y),binary64(p.position.y),bits));p.angle = to_binary64(trig::atan2(dy,dx));
}
}
inline void update_stage2_boss_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,
    const StageState& parameters,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);auto& p=pool.bullets[index];
    const auto c=[](double a){return binary64(fp::bits(a));};
    const auto move=[&](double factor=0.0,std::uint64_t speed=0,bool local=false){
        auto value=trig::cosine(p.angle);value=multiply(value,local?binary64(speed):binary64(p.speed),bits);if(factor)value=multiply(value,c(factor),bits);p.position.x = to_binary64(add(value,binary64(p.position.x),bits));
        value=trig::sine(p.angle);value=multiply(value,local?binary64(speed):binary64(p.speed),bits);if(factor)value=multiply(value,c(factor),bits);p.position.y = to_binary64(add(value,binary64(p.position.y),bits));
    };
    const auto bend=[&](){p.angle = to_binary64(add(divide(multiply(binary64(p.values[1]),binary64(p.speed),bits),c(3.5),bits),binary64(p.values[0]),bits));};
    const auto cull=[&](){const auto x=fp::real(p.position.x),y=fp::real(p.position.y);if(x< -64.||y< -64.||x>448.||y>512.)p.state = 0;};
    const auto age=signedWord(p.age);
    switch(behavior){
    case ProjectileBehavior::Ammonite:{
        if(age<0)return;
        if(age<=50){bend();p.values[1] = to_binary64(subtract(binary64(p.values[1]),binary64(p.values[2]),bits));move();}
        else if(age<=signedWord(80u-p.counters[0])){
            bend();p.values[1] = to_binary64(add(multiply(binary64(p.values[2]),c(1.4),bits),binary64(p.values[1]),bits));move(0.8);
            if(p.age==80u-p.counters[0]){
                p.kind = 9;if(parameters.difficulty<4){constexpr double bases[]{2.3,2.5,2.8,3.0};p.speed = to_binary64(subtract(c(bases[parameters.difficulty]),multiply(integer(p.counters[0]),c(0.35),bits),bits));}
                p.values[1] = to_binary64(subtract(binary64(p.values[1]),multiply(integer(p.counters[0]),c(0.1),bits),bits));p.angle = to_binary64(add(binary64(p.values[0]),binary64(p.values[1]),bits));
            }
        }else move();cull();return;
    }
    case ProjectileBehavior::SpiralPulse:{
        if(age<0)return;const auto remainder=static_cast<std::uint32_t>(age%100);const bool first=remainder<=49;
        auto time=integer(remainder);if(!first)time=subtract(time,c(50.0),bits);
        const auto speed=to_binary64(add(divide(binary64(p.speed),subtract(c(10.0),multiply(time,binary64(parameters.reals[2]),bits),bits),bits),multiply(integer(p.age),c(0.03),bits),bits));
        bend();p.values[1] = to_binary64(first?add(binary64(p.values[1]),binary64(p.values[2]),bits):subtract(binary64(p.values[1]),binary64(p.values[2]),bits));move(0.0,speed,true);cull();return;
    }
    case ProjectileBehavior::WhirlpoolX:{
        if(age<0)return;auto value=trig::cosine(p.values[0]);p.position.x = to_binary64(add(multiply(value,binary64(p.values[2]),bits),binary64(p.values[5]),bits));value=trig::sine(p.values[0]);p.position.y = to_binary64(add(multiply(value,binary64(p.values[2]),bits),binary64(p.values[6]),bits));
        p.values[0] = to_binary64(add(add(binary64(p.values[4]),binary64(p.values[1]),bits),binary64(p.values[0]),bits));
        if(signedWord(p.age)<=120)p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));
        else if(signedWord(p.age)<=140){p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));p.values[1] = to_binary64(multiply(binary64(p.values[1]),c(0.9),bits));if(p.counters[1]==1)p.values[3] = to_binary64(multiply(binary64(p.values[3]),c(0.968),bits));}
        else{p.values[1] = to_binary64(multiply(binary64(p.values[1]),c(0.96),bits));p.values[2] = to_binary64(add(binary64(p.values[2]),binary64(p.values[3]),bits));}
        if(fp::real(p.values[2])< -400.)p.state = 0;return;
    }
    case ProjectileBehavior::WhirlpoolY:{
        if(age<0)return;auto value=trig::sine(p.values[0]);const auto x=to_binary64(add(multiply(value,c(150.0),bits),binary64(p.values[2]),bits));
        if(fp::real(x)< -13.)p.position.x = to_binary64(add(add(binary64(x),c(384.0),bits),c(26.0),bits));
        else if(fp::real(x)>397.)p.position.x = to_binary64(subtract(subtract(binary64(x),c(384.0),bits),c(26.0),bits));else p.position.x = x;
        p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[1]),bits));if(fp::real(p.values[1])<=0.0132)p.values[1] = to_binary64(add(binary64(p.values[1]),c(0.005),bits));return;
    }
    case ProjectileBehavior::BubbleSeed:{
        if(p.counters[0]<=1){const auto first=p.counters[0]==0;auto value=trig::sine(p.values[0]);p.position.x = to_binary64(add(multiply(value,c(190.0),bits),c(192.0),bits));p.values[0] = to_binary64(add(binary64(p.values[0]),binary64(p.values[4]),bits));p.position.y = to_binary64(add(binary64(p.position.y),binary64(p.values[1]),bits));
            if(first){if(fp::real(p.position.y)<16.)p.counters[0] = 1;}
            else if(fp::real(p.values[1])<=fp::real(p.values[3])){p.values[1] = to_binary64(add(binary64(p.values[1]),c(0.015),bits));p.values[4] = to_binary64(multiply(binary64(p.values[4]),c(0.95),bits));}
            else{p.counters[0] = 2;final_projectile_recolor(pool,index,0,255,255);}
        }else{p.position.x = to_binary64(add(binary64(p.position.x),binary64(p.values[2]),bits));p.position.y = to_binary64(add(binary64(p.position.y),binary64(p.values[1]),bits));if(fp::real(p.position.y)>456.)p.state = 0;}return;
    }
    case ProjectileBehavior::BubbleOrbit:{
        auto value=trig::cosine(p.values[0]);p.position.x = to_binary64(add(multiply(value,binary64(p.values[1]),bits),c(192.0),bits));value=trig::sine(p.values[0]);p.position.y = to_binary64(add(multiply(value,binary64(p.values[1]),bits),c(224.0),bits));
        p.values[0] = to_binary64(subtract(binary64(p.values[0]),binary64(parameters.reals[0]),bits));if(fp::real(p.values[1])<=320.)p.values[1] = to_binary64(add(binary64(p.values[1]),c(1.0),bits));
        if(signedRemainder(p.age,parameters.integers[0]))return;
        for(std::uint32_t i=0;i<=4;++i){const auto slot=allocate_projectile(pool,{11,0,{{0,96,255}},2,255,1,41});if(slot==-1)continue;auto& child=pool.bullets[slot];
            child.behavior = ProjectileBehavior::BubbleBurst;child.age = 0u-i*2u;child.values[0] = p.values[0];child.values[1] = p.values[1];child.values[2] = fp::bits(0.0026);child.values[3] = parameters.reals[1];stage2_boss_dependencies_detail::orbit_step(child,bits);
        }return;
    }
    case ProjectileBehavior::BubbleBurst:{if(age<0)return;stage2_boss_dependencies_detail::orbit_step(p,bits);if(fp::real(p.values[1])<=0.)pool.bullets[index].clear(BulletClear::RespectProtection);return;}
    case ProjectileBehavior::NarutoWhirlpool:{
        if(age<0)return;
        if(age>=signedWord(p.counters[0]+80u)){
            if(p.age==p.counters[0]+80u){p.kind = 9;const auto dx=to_binary64(subtract(binary64(p.position.x),c(192.0),bits)),dy=to_binary64(subtract(binary64(p.position.y),c(224.0),bits));p.angle = to_binary64(trig::atan2(dy,dx));p.speed = fp::bits(0.1);p.values[3] = to_binary64(subtract(c(0.02),multiply(integer(p.counters[0]),c(0.001),bits),bits));}
            move();p.speed = to_binary64(add(binary64(p.speed),binary64(p.values[3]),bits));
        }else{bend();p.values[1] = to_binary64(add(binary64(p.values[1]),binary64(p.values[2]),bits));const auto now=signedWord(p.age);if(now>=20&&now<60)p.values[2] = to_binary64(multiply(binary64(p.values[2]),c(0.972),bits));move(now>=20?1.4:1.7);}
        cull();return;
    }
    default:THKKD_THROW((std::out_of_range("Stage2 boss projectile outside 29..36")));
    }
}
}
