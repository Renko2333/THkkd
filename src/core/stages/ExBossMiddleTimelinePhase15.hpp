#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase15(){
    if(stage.frame==40){target(190.0);services.beginAttack(60,stage.bossHpMultiplier*18000u);effect_at(10,{{64,64,64}},crt_sse2::bits(50.0),crt_sse2::bits(90.0));effect_at(10,{{64,64,64}},crt_sse2::bits(334.0),crt_sse2::bits(90.0));costume(3);}
    if(frame()<80)return;
    if(stage.frame==80){
        std::array<std::uint32_t,2> parents{};
        for(unsigned side=0;side<2;++side){parents[side]=static_cast<std::uint32_t>(allocate_projectile(pool,{26,1,{{64,64,64}},0,255,1,41}));if(parents[side]==0xffffffffu)continue;auto& b=bullet(parents[side]);
            b.position.x = crt_sse2::bits(side?334.0:50.0);b.position.y = crt_sse2::bits(90.0);b.behavior = 122;b.angle = crt_sse2::bits(-angle::halfPi);b.values[0] = crt_sse2::bits(side?-0.45:0.45);b.values[1] = crt_sse2::bits(side?93.0:-93.0);b.values[2] = 0;b.clearProtected = 1;
        }
        integer(0)=parents[0];integer(1)=parents[1];real(0)=crt_sse2::bits(3.0);real(1)=crt_sse2::bits(0.94);
        for(unsigned i=0;i<8;++i){orbit_child(parents[0],i,{{0,0,0}},15,false,1,33,75.0);orbit_child(parents[1],i,{{0,0,0}},15,true,1,33,75.0);if(i==0){orbit_child(parents[0],i,{{0,0,0}},15,false,1,20,30.0);orbit_child(parents[1],i,{{0,0,0}},15,true,1,20,30.0);}}
    }
    const auto distance=magnitudeBits(m.store(m.sub(m.load(bullet(integer(1)).position.x),m.load(bullet(integer(0)).position.x))));
    if(compare(m.load(distance),m.constant(187.0))<=0){
        constexpr std::array<unsigned,3> periods{{5,9,7}};constexpr std::array<double,3> angle_range{{120.0,80.0,150.0}},angle_base{{-0.6,-0.4,-0.75}},speed_base{{1.3,1.5,0.9}};
        for(unsigned k=0;k<3;++k)if(signedRemainder(stage.frame,periods[k])==0){
            auto value=random.real_number(crt_sse2::bits(angle_range[k]),precision);const auto angle=m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(angle_base[k])));
            value=random.real_number(crt_sse2::bits(100.0),precision);const auto speed=m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(speed_base[k])));
            const auto ybase=m.store(m.sub(m.load(bullet(integer(0)).position.y),m.constant(8.0)));value=random.real_number(crt_sse2::bits(160.0),precision);const auto y=m.store(m.add(m.mul(value,m.constant(0.1)),m.load(ybase)));
            const auto x=m.store(m.div(m.add(m.load(bullet(integer(0)).position.x),m.load(bullet(integer(1)).position.x)),m.constant(2.0)));
            const auto blue=random.integer_bits(255,precision,true),green=random.integer_bits(255,precision,true),red=random.integer_bits(255,precision,true);
            ex_boss_middle_timeline_emit(pool,{{k==2?4u:0u,k==2?3:2,{{red,green,blue}},0,255,0,41},x,y,2,crt_sse2::bits(angle::pi),speed,angle,1,1},player,stage,random,precision,math);
        }
    }
    if(signedRemainder(stage.frame,300)==79)move_target(180.0);
}
}}
