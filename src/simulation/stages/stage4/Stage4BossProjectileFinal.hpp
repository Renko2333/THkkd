// 原弹57..64；动态参数EA、分配自别名、随机调用顺序及x87中间落点按原指令保留。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/stage4/Palette.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage4_boss_projectile_final(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,
    std::uint64_t px,std::uint64_t py,StageState& p,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];

    const auto age=[&](){return signedWord(b.age);};
    const auto colors=[&](){
        return stage4::patternColor(p,b.counters[1]);
    };
    const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend,
        std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,
        std::uint32_t absolute,LaunchPattern pattern,std::uint32_t delayed){
        emit_projectiles(pool,{{kind,group,color,blend,255,delayed,41},x,y,count,spacing,speed,angle,absolute,pattern},px,py,p,random,precision);
    };
    if(behavior == ProjectileBehavior::SensoryEmitter){
        if(!signedRemainder(b.age,p.integers[3])){
            const auto color=colors();const auto child=allocate_projectile(pool,{21,3,color,0,255,1,41});
            if(child!=-1){
                auto& c=pool.bullets[child];
                c.position.x = b.position.x;c.position.y = b.position.y;c.behavior = ProjectileBehavior::SensorySpiral;c.contactDisabled = 0;
                const auto dx=m.store(m.sub(m.load(c.position.x),m.constant(192.0)));const auto dy=m.store(m.sub(m.load(c.position.y),m.constant(224.0)));
                c.values[0] = m.store(trig::atan2(dy,dx));
                const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
                c.values[1] = m.store(finite_square_root(square,m.precision));c.counters[1] = b.counters[1];
            }
        }
        const auto bounce=[&](std::uint64_t& position,std::uint64_t& velocity,double low,double high){
            if(fp::real(position)<low){velocity = m.store(m.mul(m.load(velocity),m.constant(-1.0)));position = m.store(m.add(m.load(position),m.constant(0.1)));}
            else if(fp::real(position)>high){velocity = m.store(m.mul(m.load(velocity),m.constant(-1.0)));position = m.store(m.sub(m.load(position),m.constant(0.1)));}
        };
        if(b.counters[0]==0){
            b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));
            if(fp::real(b.position.x)<-115.0)b.position.x = m.store(m.add(m.load(b.position.x),m.constant(614.0)));
            if(fp::real(b.position.y)<-85.0)b.position.y = m.store(m.add(m.load(b.position.y),m.constant(618.0)));
        }else if(b.counters[0]==1){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));bounce(b.position.x,b.velocity.x,-115.0,499.0);bounce(b.position.y,b.velocity.y,-85.0,533.0);}
        else{b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));bounce(b.position.x,b.velocity.x,-115.0,499.0);}
        return;
    }
    if(behavior == ProjectileBehavior::SensorySpiral){
        const auto rotation=signedWord(b.counters[1]);
        if(rotation>=0){
            const auto cosine=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.constant(192.0)));
            const auto sine=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.constant(224.0)));
            const auto increment=p.reals[rotation];b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(increment)));
        }else{
            const auto cosine=m.store(trig::cosine(b.values[0]));const auto radius_x=trig::cosine(b.values[2]);
            b.position.x = m.store(m.add(m.mul(m.add(m.mul(radius_x,m.constant(32.0)),m.load(b.values[1])),m.load(cosine)),m.constant(192.0)));
            const auto sine=m.store(trig::sine(b.values[0]));const auto radius_y=trig::cosine(b.values[2]);
            b.position.y = m.store(m.add(m.mul(m.add(m.mul(radius_y,m.constant(32.0)),m.load(b.values[1])),m.load(sine)),m.constant(224.0)));
            const auto increment=m.load(p.reals[-rotation-1]);
            b.values[0] = m.store(m.add(m.add(increment,increment),m.load(b.values[0])));b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(0.015)));
        }
        if(b.age==700)pool.bullets[index].clear(BulletClear::All);
        return;
    }
    if(behavior == ProjectileBehavior::DreamSeal||behavior == ProjectileBehavior::DreamSealHard){
        b.position.x = easeToward(b.position.x,b.values[0],fp::bits(60.0),m.precision);
        b.position.y = easeToward(b.position.y,b.values[1],fp::bits(20.0),m.precision);
        if(signedWord(p.frame)<260)return;
        if(signedRemainder(b.age,282)==281){
            const auto base=m.store(m.sub(m.load(b.values[2]),m.constant(80.0)));const auto value=random.real_number(fp::bits(160.0),precision);
            b.values[0] = m.store(m.add(value,m.load(base)));b.values[1] = m.store(m.add(random.real_number(fp::bits(40.0),precision),m.constant(80.0)));
        }
        if(signedRemainder(b.age,p.integers[3]))return;
        const bool first=behavior == ProjectileBehavior::DreamSeal;const auto kind=first?23u:24u;const auto pattern=first?LaunchPattern::DreamShot:LaunchPattern::DreamShotHard;
        if(b.counters[0]==0){
            const auto angle=first?0:m.store(m.add(m.mul(random.real_number(fp::bits(240.0),precision),m.constant(0.01)),m.constant(-1.2)));
            const auto speed=p.reals[1];const auto spacing=m.store(m.mul(random.real_number(fp::bits(300.0),precision),m.constant(0.01)));
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?2u:3u,spacing,speed,angle,0,pattern,0);
        }else if(b.counters[0]==1){
            const auto angle=p.reals[2];const auto speed=first?m.store(m.add(m.load(p.reals[1]),m.constant(0.2))):p.reals[1];
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?5u:6u,fp::bits(first?1.2566370614359201:1.0471975511966),speed,angle,1,pattern,0);
            p.reals[2]=m.store(m.add(m.load(p.reals[2]),m.constant(0.111)));
        }else{
            const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));const auto speed=p.reals[1];
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?4u:5u,fp::bits(first?angle::halfPi:1.2566370614359201),speed,angle,1,pattern,0);
        }
        return;
    }
    if(behavior == ProjectileBehavior::DreamShot||behavior == ProjectileBehavior::DreamShotHard){
        const auto dx=m.store(m.sub(m.load(b.position.x),m.load(px))),dy=m.store(m.sub(m.load(b.position.y),m.load(py)));
        const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
        const auto distance=finite_square_root(square,m.precision);
        if(compare(distance,m.constant(96.0))<=0){b.contactDisabled = 0;b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));}
        else{b.contactDisabled = 1;b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.constant(4.0)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.constant(4.0)),m.load(b.position.y)));}
        const auto x=fp::real(b.position.x),y=fp::real(b.position.y);const bool first=behavior == ProjectileBehavior::DreamShot;
        const auto lower=first?-8.0:-60.0;
        if(y>(first?456.0:508.0)||x<lower||x>(first?392.0:444.0)||y<lower)b.state = 0;
        return;
    }
    if(behavior == ProjectileBehavior::AstralProjection){
        b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.015)));
        if(age()>=60&&age()<=280){
            if(b.age==60)b.blend = 0;
            const auto dx=m.store(m.sub(m.load(px),m.load(b.position.x))),dy=m.store(m.sub(m.load(py),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));
            const auto cosine=trig::cosine(angle);b.velocity.x = m.store(m.add(m.mul(cosine,m.constant(0.01)),m.load(b.velocity.x)));
            const auto sine=trig::sine(angle);b.velocity.y = m.store(m.add(m.mul(sine,m.constant(0.01)),m.load(b.velocity.y)));
            b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.999)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.999)));
        }else if(age()>=281&&age()<=300){b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.995)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.995)));}
        else if(age()>=301){
            const auto x=fp::real(b.position.x),y=fp::real(b.position.y);
            if(y>464.0||x<-16.0||x>400.0||y<-16.0)b.state = 0;
        }
        return;
    }
    if(behavior == ProjectileBehavior::PhantomMirror){
        if(b.age==40){b.position.y = b.values[0];b.values[1] = m.store(m.mul(random.real_number(fp::bits(160.0),precision),m.constant(0.1)));b.values[3] = 0;}
        else if(age()>=80){
            if(signedRemainder(b.age,20)==0){
                b.values[2] = m.store(m.mul(m.load(b.values[2]),m.constant(-1.0)));
                const auto phase=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
                for(std::uint32_t i=0;signedWord(i)<signedWord(p.integers[5]);++i){
                    const auto angle=m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(p.integers[5])),m.integer(i)),m.load(phase)));
                    const auto direction=m.store(m.add(m.load(angle),m.load(b.values[2])));const auto speed=m.store(m.add(m.load(p.reals[0]),m.load(b.values[3])));
                    const auto sine=trig::sine(angle);const auto y=m.store(m.add(m.mul(sine,m.load(b.values[1])),m.load(b.position.y)));
                    const auto cosine=trig::cosine(angle);const auto x=m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.load(b.position.x)));
                    emit(9,2,{{0,255,200}},2,x,y,1,0,speed,direction,1,LaunchPattern::SecondaryRamp,1);
                }
                b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(24.0)));b.values[3] = m.store(m.add(m.load(b.values[3]),m.constant(0.2)));
            }
            if(b.age==200)b.age = p.integers[6];
        }
        return;
    }
    THKKD_THROW((std::out_of_range("Stage4 final projectile outside57..64")));
}
}
