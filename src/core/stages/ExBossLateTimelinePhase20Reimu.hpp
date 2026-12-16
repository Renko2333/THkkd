#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase20_reimu(){
    if(stage.frame==200){services.beginAttack(90,stage.bossHpMultiplier*27000u,spells::Future);}
    else if(stage.frame==300){effect(12,{{255,0,0}});effect_at(13,{{255,0,0}},player.position.x,player.position.y);}
    if(frame()<340)return;
    if(stage.frame==340){
        real(0)=enemy().position.x;real(1)=enemy().position.y;real(2)=player.position.x;real(3)=player.position.y;integer(0)=100;integer(1)=90000;integer(2)=0;effect_at(14,{{255,0,0}},real(0),real(1));effect_at(14,{{255,0,0}},real(2),real(3));
        auto value=random.real_number(crt_sse2::bits(6283.0),precision);const auto angle0=m.store(m.mul(value,m.constant(0.001)));value=random.real_number(crt_sse2::bits(6283.0),precision);const auto angle1=m.store(m.mul(value,m.constant(0.001)));
        for(unsigned i=0;i<16;++i){const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{1,0,{{255,0,0}},2,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.values[0] = m.store(m.add(m.mul(m.integer(i),m.constant(0.392699081698725)),m.load(angle0)));b.values[1] = crt_sse2::bits(600.0);
                value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(2))));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(3))));b.behavior = 183;b.clearProtected = 1;
            }
            const auto slot=allocate_projectile(pool,{1,0,{{255,0,0}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = parent;b.counters[1] = i;b.counters[2] = (i&1u)*60u;b.values[0] = m.store(m.add(m.mul(m.integer(i),m.constant(0.392699081698725)),m.load(angle1)));b.values[1] = crt_sse2::bits(50.0);
            value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(0))));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(real(1))));b.behavior = 182;b.clearProtected = 1;
        }
    }
    easeInPlace(real(0),enemy().position.x,crt_sse2::bits(100.0),m.precision);easeInPlace(real(1),enemy().position.y,crt_sse2::bits(100.0),m.precision);easeInPlace(real(2),enemy().position.x,crt_sse2::bits(150.0),m.precision);easeInPlace(real(3),enemy().position.y,crt_sse2::bits(150.0),m.precision);
    if(signedRemainder(stage.frame,50)==0){ex_boss_late_timeline_emit(pool,{{16,0,{{255,0,0}},0,255,1,41},enemy().position.x,enemy().position.y,16,crt_sse2::bits(0.392699081698725),crt_sse2::bits(2.0),0,0,0},player,stage,random,precision);ex_boss_late_timeline_emit(pool,{{16,0,{{255,0,0}},0,255,1,41},enemy().position.x,enemy().position.y,16,crt_sse2::bits(0.392699081698725),crt_sse2::bits(1.7),crt_sse2::bits(0.1963495408493625),0,0},player,stage,random,precision);}
    if(signedRemainder(stage.frame,400)==339){auto value=random.real_number(crt_sse2::bits(1600.0),precision);enemy().parameters.values[0] = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(112.0)));value=random.real_number(crt_sse2::bits(400.0),precision);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(70.0)));}
    if(signedWord(enemy().hp)<=9000){if(signedWord(integer(1))>9000){clear_projectiles(pool,0);integer(2)=0;}}
    else if(signedWord(enemy().hp)<=18000&&signedWord(integer(1))>18000){clear_projectiles(pool,0);integer(2)=0;}
    integer(1)=enemy().hp;++integer(2);
}
}}
