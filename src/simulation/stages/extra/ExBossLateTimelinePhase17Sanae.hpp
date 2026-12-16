#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase17_sanae(){
    constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{0,0,255}},{{0,255,255}},{{0,255,0}},{{255,255,0}},{{255,0,0}},{{255,0,255}}}};
    const auto positive=[&](unsigned i){return compare(m.integer(0),m.load(real(i)))<0;};
    const auto advance_color=[&](unsigned i){++integer(i);if(integer(i)==6)integer(i)=0;};
    if(stage.frame==200){actions.beginAttack(62,0,spells::Rainbow);enemy().behavior = 0;integer(1)=random.integer_bits(5,precision,true);}
    else if(stage.frame==300){
        effect_at(10,{{254,254,254}},crt_sse2::bits(20.0),crt_sse2::bits(20.0));effect_at(10,{{254,254,254}},crt_sse2::bits(364.0),crt_sse2::bits(20.0));integer(0)=random.integer_bits(5,precision,true);real(0)=crt_sse2::bits(random.integer_bits(1,precision,true)?25.0:-25.0);
        const auto to_right=positive(0);const auto value=random.real_number(crt_sse2::bits(99.0),precision);real(1)=m.store(to_right?m.sub(m.constant(-80.0),m.mul(value,m.constant(0.1))):m.add(m.mul(value,m.constant(0.1)),m.constant(464.0)));
        integer(2)=0;real(2)=crt_sse2::bits(positive(0)?-30.0:30.0);real(3)=m.store(m.integer(positive(0)?464u:0xffffffb0u));real(4)=crt_sse2::bits(140.0);integer(3)=2;integer(4)=integer(0);
    }
    if(frame()<340)return;
    if(signedRemainder(stage.frame,integer(3))==0){
        const auto color=colors.at(integer(0));const auto angle=crt_sse2::bits(positive(0)?1.4707963267949:1.6707963267949002);
        emit_projectiles(pool,{{14,2,color,0,255,1,41},real(1),crt_sse2::bits(-8.0),1,0,crt_sse2::bits(1.9),angle,1,0},player,stage,random,precision);
        real(1)=m.store(m.add(m.load(real(1)),m.load(real(0))));
        if(positive(0)){
            if(compare(m.add(m.constant(384.0),m.load(real(4))),m.load(real(1)))<0){real(0)=m.store(m.mul(m.load(real(0)),m.constant(-1.0)));const auto value=random.real_number(crt_sse2::bits(249.0),precision);real(1)=m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(464.0)));advance_color(0);}
        }else if(compare(m.sub(m.integer(0),m.load(real(4))),m.load(real(1)))>0){real(0)=m.store(m.mul(m.load(real(0)),m.constant(-1.0)));const auto value=random.real_number(crt_sse2::bits(249.0),precision);real(1)=m.store(m.sub(m.constant(-80.0),m.mul(value,m.constant(0.1))));advance_color(0);}
    }
    const auto background_color=[&](bool dim){advance_color(1);if(integer(1)<6)for(unsigned i=0;i<3;++i)background.reals[7u+i]=colors[integer(1)][i]?0x3ff0000000000000ull:0;if(dim)for(unsigned i=0;i<3;++i)background.reals[7u+i]=m.store(m.mul(m.load(background.reals[7u+i]),m.constant(0.3)));};
    if(frame()>=2430){if(stage.frame==3100){integer(3)=1;real(4)=crt_sse2::bits(350.0);}if(signedRemainder(stage.frame,100)==0)background_color(false);return;}
    if(signedRemainder(stage.frame,100)==0)background_color(true);
    if(frame()<900||signedRemainder(stage.frame,13)!=0)return;
    const auto color=colors.at(integer(4));
    for(unsigned i=0;i<3;++i){const auto slot=allocate_projectile(pool,{31,1,color,0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 181;b.values[0] = 0;
        const auto sign=random.integer_bits(1,precision,true)!=0;auto value=random.real_number(crt_sse2::bits(100.0),precision);value=m.add(m.mul(value,m.constant(0.0001)),m.constant(0.003));if(!sign)value.negative=!value.negative;b.values[1] = m.store(value);
        const auto xbase=m.store(m.sub(m.load(real(3)),m.constant(10.0)));value=random.real_number(crt_sse2::bits(2000.0),precision);b.position.x = m.store(m.add(m.mul(value,m.constant(0.01)),m.load(xbase)));b.position.y = m.store(m.integer(i*40u+518u));b.velocity.x = 0;b.velocity.y = crt_sse2::bits(-0.6);
        value=random.real_number(crt_sse2::bits(6283.0),precision);b.angle = m.store(m.mul(value,m.constant(0.001)));b.contactDisabled = 1;b.clearProtected = 1;
    }
    real(3)=m.store(m.add(m.load(real(3)),m.load(real(2))));
    if(positive(2)){if(compare(m.constant(464.0),m.load(real(3)))<0){real(2)=m.store(m.mul(m.load(real(2)),m.constant(-1.0)));advance_color(4);}}
    else if(compare(m.constant(-80.0),m.load(real(3)))>0){real(2)=m.store(m.mul(m.load(real(2)),m.constant(-1.0)));advance_color(4);}
}
}}
