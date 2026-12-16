#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase20_marisa(){
    if(stage.frame==200){actions.beginAttack(90,stage.bossHpMultiplier*33000u,spells::Past);enemy().behavior = 0;integer(1)=90000;}
    if(frame()<300)return;
    if(signedRemainder(stage.frame,300)==0){effect(12,{{0,0,255}});effect_at(13,{{0,0,255}},player.position.x,player.position.y);}
    else if(signedRemainder(stage.frame,300)==40){
        effect(14,{{0,0,255}});effect_at(14,{{0,0,255}},player.position.x,player.position.y);const auto left=compare(m.constant(192.0),m.load(enemy().position.x))>=0;
        auto value=random.real_number(crt_sse2::bits(200.0),precision);const auto target_x=m.store(left?m.sub(m.constant(364.0),m.mul(value,m.constant(0.1))):m.add(m.mul(value,m.constant(0.1)),m.constant(20.0)));
        real(0)=m.store(m.div(m.sub(m.load(target_x),m.load(enemy().position.x)),m.constant(220.0)));value=random.real_number(crt_sse2::bits(600.0),precision);real(1)=m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(90.0)));
    }else if(signedRemainder(stage.frame,300)>=80&&signedRemainder(stage.frame,300)<=299){
        enemy().position.x = m.store(m.add(m.load(enemy().position.x),m.load(real(0))));enemy().position.y = easeToward(enemy().position.y,real(1),crt_sse2::bits(80.0),m.precision);
        const auto spawn=[&](unsigned level,double angle_max,double angle_base){const auto slot=allocate_projectile(pool,{1,0,{{0,0,255}},2,255,1,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.counters[1] = level;
            auto value=random.real_number(crt_sse2::bits(angle_max),precision);b.values[0] = m.store(m.add(m.mul(value,m.constant(0.001)),m.constant(angle_base)));value=random.real_number(crt_sse2::bits(280.0),precision);b.values[1] = m.store(m.add(m.mul(value,m.constant(0.0001)),m.constant(-0.014)));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 185;b.clearProtected = 1;
        };
        if(signedWord(enemy().hp)>22000){if(signedRemainder(stage.frame,22)==0)spawn(0,600.0,-1.8707963267949002);}
        else if(signedWord(enemy().hp)>11000){if(signedRemainder(stage.frame,34)==0)spawn(1,500.0,1.3207963267949);}
        else if(signedRemainder(stage.frame,48)==0)spawn(2,600.0,-1.8707963267949002);else if(signedRemainder(stage.frame,48)==24)spawn(2,600.0,1.2707963267949);
    }
    if(signedWord(enemy().hp)<=11000){if(signedWord(integer(1))>11000)clear_projectiles(pool,100);}
    else if(signedWord(enemy().hp)<=22000&&signedWord(integer(1))>22000)clear_projectiles(pool,100);integer(1)=enemy().hp;
}
}}
