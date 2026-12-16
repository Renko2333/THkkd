#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/extra/ExBossHeavyEngine.hpp"
namespace kaikeidou { namespace ex_boss_heavy_detail {
inline void Engine::normal171(){switch(b().counters[0]){case 1:mode1();break;case 2:mode2();break;case 3:mode3();break;case 4:mode4();break;case 5:mode5();break;default:break;}}
inline void Engine::mode1(){
    vertical_line();
    if(b().age==0)effect();
    else if(age()>=40&&age()<=signedWord(b().counters[5]+40u)){
        const auto variant=signedWord(b().counters[3]);b().position.y = m.store(m.add(m.load(b().position.y),m.constant(variant==5||variant==-5?7.2:4.8)));
        if(variant==1){if(compare(m.load(b().position.y),m.constant(200.0))>=0&&compare(m.constant(280.0),m.load(b().position.y))>=0)b().values[0] = m.store(m.add(m.load(b().values[0]),m.constant(5.2)));}
        else if(variant==-1)b().values[0] = m.store(m.sub(m.load(b().values[0]),m.constant(1.1)));
        else if(variant==2){const auto value=trig::cosine(m.store(m.mul(m.integer(b().age),m.constant(0.098))));b().values[0] = m.store(m.mul(value,m.constant(90.0)));}
        else if(variant==-2){const auto value=trig::sine(m.store(m.add(m.mul(m.integer(b().age),m.constant(0.14)),m.constant(0.1))));b().values[0] = m.store(m.mul(value,m.constant(80.0)));}
        else if(variant==3||variant==-3){auto value=trig::cosine(m.store(m.mul(m.integer(b().age),m.constant(0.2))));if(variant<0)value.negative=!value.negative;b().values[0] = m.store(m.mul(value,m.constant(30.0)));}
        else if(variant==4||variant==-4){const auto angle=m.store(m.mul(m.integer(b().age),m.constant(0.1)));auto value=variant==4?trig::sine(angle):trig::cosine(angle);value=m.load(magnitudeBits(m.store(value)));if(variant==4)value.negative=!value.negative;b().values[0] = m.store(m.mul(value,m.constant(40.0)));}
        else if(variant==5||variant==-5){const auto value=random.real_number(fp::bits(1600.0),precision);b().values[0] = m.store(m.sub(m.mul(value,m.constant(0.1)),m.constant(80.0)));}
        const auto slot=b().age+b().counters[1]-40u;initialize(slot,21);auto& c=at(slot);c.counters[0] = b().counters[2];c.counters[1] = 0;c.values[0] = b().values[0];c.position.x = m.store(m.add(m.load(b().position.x),m.load(b().values[0])));c.position.y = b().position.y;c.velocity.x = 0;c.behavior = ProjectileBehavior::VerticalLineChild;
    }
    if(b().age==b().counters[5]+190u)b().counters[0] = 0;
}
inline void Engine::mode2(){
    vertical_line();if(b().age==150){effect();return;}if(age()<190)return;
    const auto slot=b().age+b().counters[1]-190u;initialize(slot,9,b().age-290u);auto& c=at(slot);
    c.counters[1] = slot-b().counters[1]+b().counters[3];c.counters[2] = slot-b().counters[1]+b().counters[4];c.position.x = m.store(m.add(m.add(m.load(at(c.counters[1]).values[0]),m.load(at(c.counters[2]).values[0])),m.load(b().position.x)));c.position.y = at(c.counters[1]).position.y;c.velocity.y = 0;c.behavior = ProjectileBehavior::VerticalLineBurst;
    if(b().age==b().counters[5]+190u)b().counters[0] = 0;at(c.counters[1]).contactDisabled = 0;at(c.counters[2]).contactDisabled = 0;
}
inline void Engine::mode3(){
    horizontal_line();if(b().age==0)effect();else if(age()>=40&&age()<=signedWord(b().counters[5]+40u)){
        const auto variant=signedWord(b().counters[3]);
        if(variant==6){b().position.x = m.store(m.add(m.load(b().position.x),m.constant(5.0)));b().values[0] = 0;}
        else if(variant==-6){b().position.x = m.store(m.sub(m.load(b().position.x),m.constant(5.0)));b().values[0] = m.store(m.integer((static_cast<std::uint32_t>(signedRemainder(b().age,11))-5u)*3u));}
        else if(variant==7){b().position.x = m.store(m.add(m.load(b().position.x),m.constant(5.0)));const auto angle=m.store(m.sub(m.mul(m.integer(b().age),m.constant(0.18)),m.integer(p.integers[3])));const auto value=trig::sine(angle);b().values[0] = m.store(m.mul(value,m.constant(95.0)));}
        else if(variant==-7){b().position.x = m.store(m.sub(m.load(b().position.x),m.constant(5.0)));const auto angle=m.store(m.add(m.mul(m.integer(b().age),m.constant(0.242)),m.integer(p.integers[4])));const auto value=trig::sine(angle);b().values[0] = m.store(m.mul(value,m.constant(70.0)));}
        else if(variant==8||variant==-8){b().position.x = m.store(variant==8?m.add(m.load(b().position.x),m.constant(5.0)):m.sub(m.load(b().position.x),m.constant(5.0)));const auto value=random.real_number(fp::bits(variant==8?1000.0:1200.0),precision);b().values[0] = m.store(m.sub(m.mul(value,m.constant(0.1)),m.constant(variant==8?50.0:60.0)));}
        else b().position.y = m.store(m.add(m.load(b().position.y),m.constant(4.8)));
        const auto slot=signedWord(b().counters[3])>0?b().age+b().counters[1]-40u:83u-(b().age-40u)+b().counters[1];initialize(slot,21);auto& c=at(slot);c.counters[0] = b().counters[2];c.counters[1] = 0;c.values[0] = b().values[0];c.position.x = b().position.x;c.position.y = m.store(m.add(m.load(b().position.y),m.load(b().values[0])));c.velocity.y = 0;c.behavior = ProjectileBehavior::HorizontalLineChild;
    }if(b().age==b().counters[5]+40u)b().counters[0] = 0;
}
inline void Engine::mode4(){
    horizontal_line();if(b().age==0){effect();return;}if(age()<40)return;
    const auto slot=signedWord(b().counters[6])>0?b().age+b().counters[1]-40u:83u-(b().age-40u)+b().counters[1];initialize(slot,9,b().age-140u);auto& c=at(slot);
    const auto prior=signedRemainder(b().counters[7],8);b().counters[7] = b().counters[7]+1u;c.counters[0] = prior<=3?1u:0xffffffffu;c.counters[1] = slot-b().counters[1]+b().counters[3];c.counters[2] = slot-b().counters[1]+b().counters[4];c.position.x = at(c.counters[1]).position.x;c.position.y = m.store(m.add(m.add(m.load(at(c.counters[1]).values[0]),m.load(at(c.counters[2]).values[0])),m.load(b().position.y)));c.velocity.y = 0;c.behavior = ProjectileBehavior::HorizontalLineBurst;
    if(b().age==b().counters[5]+40u)b().counters[0] = 0;at(c.counters[1]).contactDisabled = 0;
}
inline void Engine::mode5(){
    vertical_line();if(b().age==0){effect();return;}if(age()<40||age()>signedWord(b().counters[5]+40u))return;
    b().position.y = m.store(m.add(m.load(b().position.y),m.constant(4.8)));const auto slot=b().age+b().counters[1]-40u;initialize(slot,0);auto& c=at(slot);c.values[0] = b().values[0];c.values[1] = 0;c.values[2] = b().position.x;c.values[3] = fp::bits(300.0);c.values[4] = fp::bits(b().counters[2]==1?0.008:b().counters[2]==0?-0.0098:0.0085);const auto value=trig::cosine(c.values[0]);c.position.x = m.store(m.add(m.mul(value,m.load(c.values[1])),m.load(c.values[2])));c.position.y = b().position.y;c.behavior = ProjectileBehavior::SpaceTimeSpiral;b().values[0] = m.store(m.add(m.load(b().values[0]),m.constant(0.3)));
}
}}
