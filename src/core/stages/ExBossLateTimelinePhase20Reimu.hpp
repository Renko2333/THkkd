#pragma once
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase20_reimu(){
    if(stage.frame==200){ex_boss_late_timeline_name(context.spell_name,0x6c5f2c);services.configure_phase(1,90,extra.boss_hp_multiplier*27000u,149);}
    else if(stage.frame==300){effect(12,{{255,0,0}});effect_at(13,{{255,0,0}},player.position.x,player.position.y);}
    if(frame()<340)return;
    if(stage.frame==340){
        real(0)=enemy().position.x;real(1)=enemy().position.y;real(2)=player.position.x;real(3)=player.position.y;integer(0)=100;integer(1)=90000;integer(2)=0;effect_at(14,{{255,0,0}},real(0),real(1));effect_at(14,{{255,0,0}},real(2),real(3));
        auto value=random.real_number(constant(0x6d1c60),precision);const auto angle0=m.store(m.mul(value,m.c(0x6d1950)));value=random.real_number(constant(0x6d1c60),precision);const auto angle1=m.store(m.mul(value,m.c(0x6d1950)));
        for(unsigned i=0;i<16;++i){const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{1,0,{{255,0,0}},2,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.values[0] = m.store(m.add(m.mul(m.i(i),m.c(0x6d27f8)),m.q(angle0)));b.values[1] = constant(0x6d2710);
                value=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(real(2))));value=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(real(3))));b.behavior = 183;b.clearProtected = 1;
            }
            const auto slot=allocate_projectile(pool,{1,0,{{255,0,0}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = parent;b.counters[1] = i;b.counters[2] = (i&1u)*60u;b.values[0] = m.store(m.add(m.mul(m.i(i),m.c(0x6d27f8)),m.q(angle1)));b.values[1] = constant(0x6d1a88);
            value=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(real(0))));value=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(real(1))));b.behavior = 182;b.clearProtected = 1;
        }
    }
    ex_boss_late_timeline_ease(real(0),enemy().position.x,constant(0x6b25b8),m.precision);ex_boss_late_timeline_ease(real(1),enemy().position.y,constant(0x6b25b8),m.precision);ex_boss_late_timeline_ease(real(2),enemy().position.x,constant(0x6d1cc0),m.precision);ex_boss_late_timeline_ease(real(3),enemy().position.y,constant(0x6d1cc0),m.precision);
    if(remainder(stage.frame,50)==0){ex_boss_late_timeline_emit(pool,{{16,0,{{255,0,0}},0,255,1,41},enemy().position.x,enemy().position.y,16,constant(0x6d27f8),constant(0x6d1948),0,0,0},player,stage,random,precision,math);ex_boss_late_timeline_emit(pool,{{16,0,{{255,0,0}},0,255,1,41},enemy().position.x,enemy().position.y,16,constant(0x6d27f8),constant(0x6d1c80),constant(0x6d1ba0),0,0},player,stage,random,precision,math);}
    if(remainder(stage.frame,400)==339){auto value=random.real_number(constant(0x6d1f38),precision);enemy().parameters.values[0] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.c(0x6d1de8)));value=random.real_number(constant(0x6d1a78),precision);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.c(0x6d1d50)));}
    if(signed_word(enemy().hp)<=9000){if(signed_word(integer(1))>9000){clear_projectiles(pool,0);integer(2)=0;}}
    else if(signed_word(enemy().hp)<=18000&&signed_word(integer(1))>18000){clear_projectiles(pool,0);integer(2)=0;}
    integer(1)=enemy().hp;++integer(2);
}
}}
