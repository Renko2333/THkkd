// 原弹57..64；动态参数EA、分配自别名、随机调用顺序及x87中间落点按原指令保留。
#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4BossFinalArithmetic.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage4_boss_projectile_final(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,
    std::uint64_t px,std::uint64_t py,const PatternParameters& p,BossStageContext& boss,const StagePatternContext& extra,
    const Stage3BossTimelineContext& final,const Stage4PatternContext& stage4,const std::uint32_t& integer5,
    Random& random,RandomPrecision precision,GameMath& math){
    using namespace stage4_boss_final_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};auto& b=pool.bullets[index];

    const auto age=[&](){return signed_word(b.age);};
    const auto colors=[&](){
        const auto blue=integer_address(0xa78588u+b.counters[1]*40u,p,extra,stage4,integer5);
        const auto green=integer_address(0xa78584u+b.counters[1]*40u,p,extra,stage4,integer5);
        const auto red=integer_address(0xa78580u+b.counters[1]*40u,p,extra,stage4,integer5);
        return std::array<std::uint32_t,3>{{red,green,blue}};
    };
    const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend,
        std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,
        std::uint32_t absolute,std::uint32_t configuration,std::uint32_t delayed){
        emit_projectiles(pool,{{kind,group,color,blend,255,delayed,41},x,y,count,spacing,speed,angle,absolute,configuration},px,py,p,random,precision,math);
    };
    if(behavior==57){
        if(!remainder(b.age,p.integers[3])){
            const auto color=colors();const auto child=allocate_projectile(pool,{21,3,color,0,255,1,41});
            if(child!=-1){
                auto& c=pool.bullets[child];
                c.position.x = b.position.x;c.position.y = b.position.y;c.behavior = 58;c.contactDisabled = 0;
                const auto dx=m.store(m.sub(m.q(c.position.x),m.c(0x6d1a60)));const auto dy=m.store(m.sub(m.q(c.position.y),m.c(0x6d1af0)));
                c.values[0] = m.store(math.atan2(dy,dx));
                const auto square=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));
                c.values[1] = m.store(stage4_boss_final_sqrt(square,m.precision));c.counters[1] = b.counters[1];
            }
        }
        const auto bounce=[&](std::uint64_t& position,std::uint64_t& velocity,std::uint32_t low,std::uint32_t high){
            if(crt_sse2::real(position)<crt_sse2::real(constant(low))){velocity = m.store(m.mul(m.q(velocity),m.c(0x6aca58)));position = m.store(m.add(m.q(position),m.c(0x6d1960)));}
            else if(crt_sse2::real(position)>crt_sse2::real(constant(high))){velocity = m.store(m.mul(m.q(velocity),m.c(0x6aca58)));position = m.store(m.sub(m.q(position),m.c(0x6d1960)));}
        };
        if(b.counters[0]==0){
            b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));
            if(crt_sse2::real(b.position.x)<crt_sse2::real(constant(0x6d28a8)))b.position.x = m.store(m.add(m.q(b.position.x),m.c(0x6d28a0)));
            if(crt_sse2::real(b.position.y)<crt_sse2::real(constant(0x6d2898)))b.position.y = m.store(m.add(m.q(b.position.y),m.c(0x6d2890)));
        }else if(b.counters[0]==1){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));bounce(b.position.x,b.velocity.x,0x6d28a8,0x6d2888);bounce(b.position.y,b.velocity.y,0x6d2898,0x6d2880);}
        else{b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));bounce(b.position.x,b.velocity.x,0x6d28a8,0x6d2888);}
        return;
    }
    if(behavior==58){
        if(signed_word(b.counters[1])>=0){
            const auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[1])),m.c(0x6d1a60)));
            const auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[1])),m.c(0x6d1af0)));
            const auto increment=real_address(0xa87dc0u+b.counters[1]*8u,p,boss,extra,final);b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(increment)));
        }else{
            const auto cosine=m.store(math.cosine(b.values[0]));const auto radius_x=math.cosine(b.values[2]);
            b.position.x = m.store(m.add(m.mul(m.add(m.mul(radius_x,m.c(0x6d1e48)),m.q(b.values[1])),m.q(cosine)),m.c(0x6d1a60)));
            const auto sine=m.store(math.sine(b.values[0]));const auto radius_y=math.cosine(b.values[2]);
            b.position.y = m.store(m.add(m.mul(m.add(m.mul(radius_y,m.c(0x6d1e48)),m.q(b.values[1])),m.q(sine)),m.c(0x6d1af0)));
            const auto increment=m.q(real_address(0xa87db8u+(0u-b.counters[1])*8u,p,boss,extra,final));
            b.values[0] = m.store(m.add(m.add(increment,increment),m.q(b.values[0])));b.values[2] = m.store(m.add(m.q(b.values[2]),m.c(0x6d1b48)));
        }
        if(b.age==700)remove_projectile(pool,index,100);
        return;
    }
    if(behavior==59||behavior==61){
        b.position.x = stage4_boss_final_approach(b.position.x,b.values[0],constant(0x6d1aa8),m.precision);
        b.position.y = stage4_boss_final_approach(b.position.y,b.values[1],constant(0x6d1a40),m.precision);
        if(signed_word(p.game_frame)<260)return;
        if(remainder(b.age,282)==281){
            const auto base=m.store(m.sub(m.q(b.values[2]),m.c(0x6d1a90)));const auto value=random.real_number(constant(0x6d18c0),precision);
            b.values[0] = m.store(m.add(value,m.q(base)));b.values[1] = m.store(m.add(random.real_number(constant(0x6d1ae8),precision),m.c(0x6d1a90)));
        }
        if(remainder(b.age,p.integers[3]))return;
        const bool first=behavior==59;const auto kind=first?23u:24u,configuration=first?60u:62u;
        if(b.counters[0]==0){
            const auto angle=first?0:m.store(m.add(m.mul(random.real_number(constant(0x6d1d88),precision),m.c(0x6a7708)),m.c(0x6d1e70)));
            const auto speed=p.reals[1];const auto spacing=m.store(m.mul(random.real_number(constant(0x6d1af8),precision),m.c(0x6a7708)));
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?2u:3u,spacing,speed,angle,0,configuration,0);
        }else if(b.counters[0]==1){
            const auto angle=boss.extra_reals[0];const auto speed=first?m.store(m.add(m.q(p.reals[1]),m.c(0x6d1900))):p.reals[1];
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?5u:6u,constant(first?0x6d2618:0x6d2750),speed,angle,1,configuration,0);
            boss.extra_reals[0]=m.store(m.add(m.q(boss.extra_reals[0]),m.c(0x6d3088)));
        }else{
            const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));const auto speed=p.reals[1];
            const auto y=b.position.y,x=b.position.x;const auto color=colors();emit(kind,1,color,0,x,y,first?4u:5u,constant(first?0x6d1b60:0x6d2618),speed,angle,1,configuration,0);
        }
        return;
    }
    if(behavior==60||behavior==62){
        const auto dx=m.store(m.sub(m.q(b.position.x),m.q(px))),dy=m.store(m.sub(m.q(b.position.y),m.q(py)));
        const auto square=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));
        const auto distance=stage4_boss_final_sqrt(square,m.precision);
        if(compare(distance,m.c(0x6d1c58))<=0){b.contactDisabled = 0;b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));}
        else{b.contactDisabled = 1;b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.c(0x6d1c18)),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.c(0x6d1c18)),m.q(b.position.y)));}
        const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);const bool first=behavior==60;
        if(y>crt_sse2::real(constant(first?0x6d1a48:0x6d1c50))||x<crt_sse2::real(constant(first?0x6d1a30:0x6d1c48))||x>crt_sse2::real(constant(first?0x6d1a28:0x6d1c40))||y<crt_sse2::real(constant(first?0x6d1a30:0x6d1c48)))b.state = 0;
        return;
    }
    if(behavior==63){
        b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6d1b48)));
        if(age()>=60&&age()<=280){
            if(b.age==60)b.blend = 0;
            const auto dx=m.store(m.sub(m.q(px),m.q(b.position.x))),dy=m.store(m.sub(m.q(py),m.q(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));
            const auto cosine=math.cosine(angle);b.velocity.x = m.store(m.add(m.mul(cosine,m.c(0x6a7708)),m.q(b.velocity.x)));
            const auto sine=math.sine(angle);b.velocity.y = m.store(m.add(m.mul(sine,m.c(0x6a7708)),m.q(b.velocity.y)));
            b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1ac0)));b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(0x6d1ac0)));
        }else if(age()>=281&&age()<=300){b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1c38)));b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(0x6d1c38)));}
        else if(age()>=301){
            const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);
            if(y>crt_sse2::real(constant(0x6d1a68))||x<crt_sse2::real(constant(0x6d1a80))||x>crt_sse2::real(constant(0x6d1a78))||y<crt_sse2::real(constant(0x6d1a80)))b.state = 0;
        }
        return;
    }
    if(behavior==64){
        if(b.age==40){b.position.y = b.values[0];b.values[1] = m.store(m.mul(random.real_number(constant(0x6d18c0),precision),m.c(0x6d1960)));b.values[3] = 0;}
        else if(age()>=80){
            if(remainder(b.age,20)==0){
                b.values[2] = m.store(m.mul(m.q(b.values[2]),m.c(0x6aca58)));
                const auto phase=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));
                for(std::uint32_t i=0;signed_word(i)<signed_word(integer5);++i){
                    const auto angle=m.store(m.add(m.mul(m.div(m.c(0x6d2208),m.i(integer5)),m.i(i)),m.q(phase)));
                    const auto direction=m.store(m.add(m.q(angle),m.q(b.values[2])));const auto speed=m.store(m.add(m.q(p.reals[0]),m.q(b.values[3])));
                    const auto sine=math.sine(angle);const auto y=m.store(m.add(m.mul(sine,m.q(b.values[1])),m.q(b.position.y)));
                    const auto cosine=math.cosine(angle);const auto x=m.store(m.add(m.mul(cosine,m.q(b.values[1])),m.q(b.position.x)));
                    emit(9,2,{{0,255,200}},2,x,y,1,0,speed,direction,1,53,1);
                }
                b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1828)));b.values[3] = m.store(m.add(m.q(b.values[3]),m.c(0x6d1900)));
            }
            if(b.age==200)b.age = extra.integers_6_to_19[0];
        }
        return;
    }
    THKKD_THROW((std::out_of_range("Stage4 final projectile outside57..64")));
}
}
