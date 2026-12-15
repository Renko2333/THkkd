#pragma once
#include "core/stages/ExBossHeavyEngine.hpp"
namespace kaikeidou { namespace ex_boss_heavy_detail {
inline void Engine::normal171(){switch(b().counters[0]){case 1:mode1();break;case 2:mode2();break;case 3:mode3();break;case 4:mode4();break;case 5:mode5();break;default:break;}}
inline void Engine::mode1(){
    vertical_line();
    if(b().age==0)effect();
    else if(age()>=40&&age()<=signed_word(b().counters[5]+40u)){
        const auto variant=signed_word(b().counters[3]);b().position.y = m.store(m.add(m.q(b().position.y),m.c(variant==5||variant==-5?0x6d1f40:0x6d1f68)));
        if(variant==1){if(compare(m.q(b().position.y),m.c(0x6d1ab0))>=0&&compare(m.c(0x6d1f60),m.q(b().position.y))>=0)b().values[0] = m.store(m.add(m.q(b().values[0]),m.c(0x6d1f58)));}
        else if(variant==-1)b().values[0] = m.store(m.sub(m.q(b().values[0]),m.c(0x6d1f50)));
        else if(variant==2){const auto value=math.cosine(m.store(m.mul(m.i(b().age),m.c(0x6d1f48))));b().values[0] = m.store(m.mul(value,m.c(0x6d1b38)));}
        else if(variant==-2){const auto value=math.sine(m.store(m.add(m.mul(m.i(b().age),m.c(0x6d1990)),m.c(0x6d1960))));b().values[0] = m.store(m.mul(value,m.c(0x6d1a90)));}
        else if(variant==3||variant==-3){auto value=math.cosine(m.store(m.mul(m.i(b().age),m.c(0x6d1900))));if(variant<0)value.negative=!value.negative;b().values[0] = m.store(m.mul(value,m.c(0x6b25f8)));}
        else if(variant==4||variant==-4){const auto angle=m.store(m.mul(m.i(b().age),m.c(0x6d1960)));auto value=variant==4?math.sine(angle):math.cosine(angle);value=m.q(ex_boss_heavy_absolute_direct(m.store(value)));if(variant==4)value.negative=!value.negative;b().values[0] = m.store(m.mul(value,m.c(0x6d1ae8)));}
        else if(variant==5||variant==-5){const auto value=random.real_number(constant(0x6d1f38),precision);b().values[0] = m.store(m.sub(m.mul(value,m.c(0x6d1960)),m.c(0x6d1a90)));}
        const auto slot=b().age+b().counters[1]-40u;initialize(slot,21);auto& c=at(slot);c.counters[0] = b().counters[2];c.counters[1] = 0;c.values[0] = b().values[0];c.position.x = m.store(m.add(m.q(b().position.x),m.q(b().values[0])));c.position.y = b().position.y;c.velocity.x = 0;c.behavior = 172;
    }
    if(b().age==b().counters[5]+190u)b().counters[0] = 0;
}
inline void Engine::mode2(){
    vertical_line();if(b().age==150){effect();return;}if(age()<190)return;
    const auto slot=b().age+b().counters[1]-190u;initialize(slot,9,b().age-290u);auto& c=at(slot);
    c.counters[1] = slot-b().counters[1]+b().counters[3];c.counters[2] = slot-b().counters[1]+b().counters[4];c.position.x = m.store(m.add(m.add(m.q(at(c.counters[1]).values[0]),m.q(at(c.counters[2]).values[0])),m.q(b().position.x)));c.position.y = at(c.counters[1]).position.y;c.velocity.y = 0;c.behavior = 173;
    if(b().age==b().counters[5]+190u)b().counters[0] = 0;at(c.counters[1]).contactDisabled = 0;at(c.counters[2]).contactDisabled = 0;
}
inline void Engine::mode3(){
    horizontal_line();if(b().age==0)effect();else if(age()>=40&&age()<=signed_word(b().counters[5]+40u)){
        const auto variant=signed_word(b().counters[3]);
        if(variant==6){b().position.x = m.store(m.add(m.q(b().position.x),m.c(0x6d1910)));b().values[0] = 0;}
        else if(variant==-6){b().position.x = m.store(m.sub(m.q(b().position.x),m.c(0x6d1910)));b().values[0] = m.store(m.i((static_cast<std::uint32_t>(remainder(b().age,11))-5u)*3u));}
        else if(variant==7){b().position.x = m.store(m.add(m.q(b().position.x),m.c(0x6d1910)));const auto angle=m.store(m.sub(m.mul(m.i(b().age),m.c(0x6d19b8)),m.i(p.integers[3])));const auto value=math.sine(angle);b().values[0] = m.store(m.mul(value,m.c(0x6d1f30)));}
        else if(variant==-7){b().position.x = m.store(m.sub(m.q(b().position.x),m.c(0x6d1910)));const auto angle=m.store(m.add(m.mul(m.i(b().age),m.c(0x6d1f28)),m.i(p.integers[4])));const auto value=math.sine(angle);b().values[0] = m.store(m.mul(value,m.c(0x6d1d50)));}
        else if(variant==8||variant==-8){b().position.x = m.store(variant==8?m.add(m.q(b().position.x),m.c(0x6d1910)):m.sub(m.q(b().position.x),m.c(0x6d1910)));const auto value=random.real_number(constant(variant==8?0x6d1e50:0x6d1f20),precision);b().values[0] = m.store(m.sub(m.mul(value,m.c(0x6d1960)),m.c(variant==8?0x6d1a88:0x6d1aa8)));}
        else b().position.y = m.store(m.add(m.q(b().position.y),m.c(0x6d1f68)));
        const auto slot=signed_word(b().counters[3])>0?b().age+b().counters[1]-40u:83u-(b().age-40u)+b().counters[1];initialize(slot,21);auto& c=at(slot);c.counters[0] = b().counters[2];c.counters[1] = 0;c.values[0] = b().values[0];c.position.x = b().position.x;c.position.y = m.store(m.add(m.q(b().position.y),m.q(b().values[0])));c.velocity.y = 0;c.behavior = 174;
    }if(b().age==b().counters[5]+40u)b().counters[0] = 0;
}
inline void Engine::mode4(){
    horizontal_line();if(b().age==0){effect();return;}if(age()<40)return;
    const auto slot=signed_word(b().counters[6])>0?b().age+b().counters[1]-40u:83u-(b().age-40u)+b().counters[1];initialize(slot,9,b().age-140u);auto& c=at(slot);
    const auto prior=remainder(b().counters[7],8);b().counters[7] = b().counters[7]+1u;c.counters[0] = prior<=3?1u:0xffffffffu;c.counters[1] = slot-b().counters[1]+b().counters[3];c.counters[2] = slot-b().counters[1]+b().counters[4];c.position.x = at(c.counters[1]).position.x;c.position.y = m.store(m.add(m.add(m.q(at(c.counters[1]).values[0]),m.q(at(c.counters[2]).values[0])),m.q(b().position.y)));c.velocity.y = 0;c.behavior = 175;
    if(b().age==b().counters[5]+40u)b().counters[0] = 0;at(c.counters[1]).contactDisabled = 0;
}
inline void Engine::mode5(){
    vertical_line();if(b().age==0){effect();return;}if(age()<40||age()>signed_word(b().counters[5]+40u))return;
    b().position.y = m.store(m.add(m.q(b().position.y),m.c(0x6d1f68)));const auto slot=b().age+b().counters[1]-40u;initialize(slot,0);auto& c=at(slot);c.values[0] = b().values[0];c.values[1] = 0;c.values[2] = b().position.x;c.values[3] = constant(0x6d1af8);c.values[4] = constant(b().counters[2]==1?0x6d1ab8:b().counters[2]==0?0x6d1f18:0x6d1f10);const auto value=math.cosine(c.values[0]);c.position.x = m.store(m.add(m.mul(value,m.q(c.values[1])),m.q(c.values[2])));c.position.y = b().position.y;c.behavior = 176;b().values[0] = m.store(m.add(m.q(b().values[0]),m.c(0x6d1920)));
}
}}
