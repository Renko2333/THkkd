#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::normals(unsigned variant){
    const std::array<std::uint32_t,3> color=variant==1?std::array<std::uint32_t,3>{{0,0,255}}:variant==3?std::array<std::uint32_t,3>{{0,255,255}}:std::array<std::uint32_t,3>{{0,255,0}};
    if(variant==1&&stage.frame==1){enemy().behavior = 14;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(80.0);actions.beginBossEffect();}
    else if(stage.frame==(variant==1?81u:40u)){
        target();actions.beginAttack(40,stage.bossHpMultiplier*(variant==1?17000u:variant==3?16000u:15000u));
        effect(12,color);integer(0)=random.integer_bits(1,precision,true)*2u-1u;if(variant==3)integer(1)=random.integer_bits(3,precision,true);costume(3);
    }
    const auto start=variant==1?120u:80u;if(frame()<start)return;
    if(variant==1){random.real_number(0x3ff0000000000000ull,precision);consume({{5,4,1,2,3}});}
    if(signedRemainder(stage.frame,170)==start){
        const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
        std::array<std::uint32_t,2> parents{};
        for(unsigned side=0;side<2;++side){
            const auto kind=variant==5?18u+8u*(side?integer(0)==1:integer(0)!=1):18u;
            parents[side]=static_cast<std::uint32_t>(allocate_projectile(pool,{kind,1,color,2,255,1,41}));if(parents[side]==0xffffffffu)continue;
            auto& b=bullet(parents[side]);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 117;
            b.angle = variant==3&&side?m.store(m.add(m.mul(m.integer(integer(0)),m.constant(angle::halfPi)),m.load(angle))):angle;b.velocity.y = crt_sse2::bits(1.5);
            b.values[0] = variant==5?m.store(m.integer((side?344u:20u)+(integer(0)!=1?20u:0u))):crt_sse2::bits(side?364.0:20.0);
            if(variant==3){b.values[1] = crt_sse2::bits(0.033);if(signedWord(integer(1))<=1)b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(-1.0)));}
            else b.values[1] = m.store(m.mul(m.integer(integer(0)),m.constant(0.033)));
            b.values[9] = crt_sse2::bits(variant==5?568.0:528.0);b.clearProtected = 1;
        }
        for(unsigned i=0;i<8;++i){
            const auto first=orbit_child(parents[0],i,color,variant,false);const auto second=orbit_child(parents[1],i,color,variant,true);
            if(i==0||i==4)for(unsigned j=1;j<(variant==1?10u:variant==3?8u:9u);++j)link(first,second,j,variant==1?10.0:variant==3?8.0:9.0,color);
        }
        integer(0)=0u-integer(0);if(variant==3){++integer(1);if(integer(1)==4)integer(1)=0;}
    }
    if(signedRemainder(stage.frame,300)==(variant==1?119:79))move_target();
}
}}
