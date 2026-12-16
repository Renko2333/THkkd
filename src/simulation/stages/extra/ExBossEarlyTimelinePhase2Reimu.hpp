#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase2_reimu(){
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(90.0);enemy().parameters.values[2] = crt_sse2::bits(30.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
    else if(stage.frame==150){actions.beginAttack(57,stage.bossHpMultiplier*20000u,spells::SurpriseGarden);integer(1)=3;}
    if(frame()<250)return;
    integer(0)=static_cast<std::uint32_t>(signedRemainder(stage.frame,420));
    if(integer(0)==250){
        if(integer(1)==0){integer(1)=1;integer(2)=255;integer(3)=0;integer(4)=0;}
        else if(integer(1)==1){integer(1)=2;integer(2)=255;integer(3)=255;integer(4)=0;}
        else if(integer(1)==2){integer(1)=3;integer(2)=0;integer(3)=255;integer(4)=0;}
        else{integer(1)=0;integer(2)=0;integer(3)=0;integer(4)=255;}
        effect(12,{{integer(2),integer(3),integer(4)}});
        real(0)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(1200.0),precision),m.constant(0.001)),m.constant(-2.1707963267949)));real(1)=real(0);
        const auto cosine=trig::cosine(real(0));put(enemy().parameters.values[0],m.add(m.mul(cosine,m.constant(150.0)),m.constant(192.0)));
        const auto sine=trig::sine(real(0));put(enemy().parameters.values[1],m.add(m.mul(sine,m.constant(150.0)),m.constant(224.0)));costume(3);
    }else if(signedWord(integer(0))>=290||signedWord(integer(0))<=50){
        for(unsigned i=0;i<2;++i){
            std::uint64_t x=0,y=0;
            do{
                const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
                const auto radius=m.store(m.mul(random.real_number(crt_sse2::bits(1300.0),precision),m.constant(0.1)));
                auto value=trig::cosine(real(i));const auto xbase=m.store(m.add(m.mul(value,m.constant(220.0)),m.constant(192.0)));value=trig::cosine(angle);x=m.store(m.add(m.mul(value,m.load(radius)),m.load(xbase)));
                value=trig::sine(real(i));const auto ybase=m.store(m.add(m.mul(value,m.constant(220.0)),m.constant(224.0)));value=trig::sine(angle);y=m.store(m.add(m.mul(value,m.load(radius)),m.load(ybase)));
            }while(compare(m.load(x),m.constant(0.))<0||compare(m.load(x),m.constant(384.0))>0||compare(m.load(y),m.constant(0.))<0||compare(m.load(y),m.constant(448.0))>0);
            const auto slot=allocate_projectile(pool,{4,0,{{integer(2),integer(3),integer(4)}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = x;b.position.y = y;
            const auto direction=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
            b.velocity.x = m.store(trig::cosine(direction));b.velocity.y = m.store(trig::sine(direction));b.values[0] = 0;b.behavior = 128;
        }
        real(0)=m.store(m.add(m.load(real(0)),m.constant(0.03490658503988667)));real(1)=m.store(m.sub(m.load(real(1)),m.constant(0.03490658503988667)));
        if(integer(0)==20)effect(12,{{255u-integer(2),255u-integer(3),255u-integer(4)}});
    }else if(integer(0)==60){
        const auto slot=allocate_projectile(pool,{18,0,{{255u-integer(2),255u-integer(3),255u-integer(4)}},2,255,0,41});if(slot==-1)return;
        auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 129;b.clearProtected = 1;
    }
}
}}
