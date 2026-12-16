#pragma once
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase2_marisa(){
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(150.0);enemy().parameters.values[2] = crt_sse2::bits(30.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
    else if(stage.frame==150){
        actions.beginAttack(61,27000,spells::PandoraTurtle);
        real(0)=crt_sse2::bits(192.0);real(1)=crt_sse2::bits(150.0);real(2)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)),m.constant(-angle::halfPi)));real(3)=0;
        if(random.integer_bits(1,precision,true))real(3)=m.store(m.mul(m.load(real(3)),m.constant(-1.0)));
        real(4)=crt_sse2::bits(80.0);real(5)=real(0);real(6)=real(1);
    }else if(stage.frame==240){const auto color=packedColor(0,127,255);allocate_effect(effects,pool.sounds,{10,color,crt_sse2::bits(192.0),crt_sse2::bits(150.0)});costume(3);}
    else if(stage.frame==280){
        for(unsigned i=0;i<6;++i){
            const auto slot=allocate_projectile(pool,{1,3,{{0,127,255}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.counters[0] = i;b.values[0] = m.store(m.mul(m.integer(b.counters[0]),m.constant(1.0471975511966)));b.values[1] = real(4);
            auto value=trig::cosine(m.store(m.add(m.load(real(2)),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(0))));
            value=trig::sine(m.store(m.add(m.load(real(2)),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(1))));
            b.behavior = 130;b.clearProtected = 1;integer(i)=static_cast<std::uint32_t>(slot);
        }
        for(unsigned i=0;i<6;++i)for(unsigned j=1;j<=4;++j){
            const auto slot=allocate_projectile(pool,{9,2,{{0,127,255}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.counters[0] = i;b.counters[1] = i==5?0u:i+1u;b.counters[2] = j;
            auto& first=bullet(integer(b.counters[0])),&second=bullet(integer(b.counters[1]));
            b.position.x = m.store(m.add(m.mul(m.div(m.sub(m.load(second.position.x),m.load(first.position.x)),m.constant(5.0)),m.integer(b.counters[2])),m.load(first.position.x)));
            const auto& first_y=bullet(integer(b.counters[0])),&second_y=bullet(integer(b.counters[1]));
            b.position.y = m.store(m.add(m.mul(m.div(m.sub(m.load(second_y.position.y),m.load(first_y.position.y)),m.constant(5.0)),m.integer(b.counters[2])),m.load(first_y.position.y)));
            b.behavior = 131;b.clearProtected = 1;
        }
        const auto slot=allocate_projectile(pool,{9,3,{{64,255,64}},2,255,1,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));b.values[1] = 0;b.values[2] = 0;
            auto value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.constant(0.0)),m.load(real(0))));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.constant(0.0)),m.load(real(1))));b.behavior = 133;b.clearProtected = 1;}
        effect(14,{{64,64,255}});
    }
    if(frame()<320)return;
    easeInPlace(real(0),real(5),crt_sse2::bits(30.0),m.precision);easeInPlace(real(1),real(6),crt_sse2::bits(30.0),m.precision);
    integer(6)=static_cast<std::uint32_t>(signedRemainder(stage.frame,940));
    if(signedWord(integer(6))>=320&&signedWord(integer(6))<=559){
        if(signedRemainder(integer(6),4)==0){
            const auto vertex=static_cast<std::uint32_t>(signedWord(integer(6)-320u)/40);
            const auto slot=allocate_projectile(pool,{9,0,{{255,0,0}},2,255,0,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.position.x = bullet(integer(vertex)).position.x;b.position.y = bullet(integer(vertex)).position.y;
            auto value=trig::cosine(m.store(m.add(m.mul(m.integer(vertex),m.constant(1.0471975511966)),m.load(real(2)))));b.values[0] = m.store(m.mul(value,m.constant(4.0)));
            value=trig::sine(m.store(m.add(m.mul(m.integer(vertex),m.constant(1.0471975511966)),m.load(real(2)))));b.values[1] = m.store(m.mul(value,m.constant(4.0)));b.counters[0] = 9;b.behavior = 132;
        }
    }else if((signedWord(integer(6))>=620&&signedWord(integer(6))<=860)||(signedWord(integer(6))>=861&&signedWord(integer(6))<=920)){
        const bool speeding=signedWord(integer(6))<=860;
        if(speeding&&integer(6)==620)real(3)=0;
        real(2)=m.store(m.add(m.load(real(2)),m.load(real(3))));easeInPlace(real(3),speeding?crt_sse2::bits(0.05):0,crt_sse2::bits(speeding?40.0:30.0),m.precision);
        if(signedRemainder(integer(6),40)<20&&signedRemainder(integer(6),3)==0){
            const auto slot=allocate_projectile(pool,{9,1,{{200,0,250}},2,255,0,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.position.x = bullet(integer(0)).position.x;b.position.y = bullet(integer(0)).position.y;
            auto value=trig::cosine(real(2));b.values[0] = m.store(m.add(value,value));value=trig::sine(real(2));b.values[1] = m.store(m.add(value,value));b.counters[0] = 4;b.behavior = 132;
        }
    }else if(integer(6)==100){real(5)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(1600.0),precision),m.constant(0.1)),m.constant(112.0)));real(6)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(800.0),precision),m.constant(0.1)),m.constant(110.0)));}
    else if(integer(6)==200){auto value=random.real_number(crt_sse2::bits(1200.0),precision);put(enemy().parameters.values[0],m.add(m.mul(value,m.constant(0.1)),m.constant(132.0)));value=random.real_number(crt_sse2::bits(400.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.constant(0.1)),m.constant(130.0)));}
}
}}
