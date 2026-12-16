#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline std::uint64_t trailSample(const ProjectilePools& pool, std::uint32_t sequence) {
    const auto sample = sequence - 50u;
    constexpr auto count = sizeof(Projectile) / sizeof(std::uint64_t);
    std::array<std::uint64_t, count> pattern;
    std::memcpy(pattern.data(), &pool.bullets[sample / count], sizeof(Projectile));
    return pattern[sample % count];
}

inline void Engine::phase16_marisa(){
    const auto initialize=[&](std::uint32_t slot,unsigned state,unsigned kind,unsigned blend,std::array<std::uint32_t,3> color){auto& b=bullet(slot);b.state = state;b.age = 0;b.transitionTicks = 0;b.grazeCooldown = 0;b.kind = kind;b.blend = blend;b.opacity = 255;b.clearProtected = 1;b.contactDisabled = 0;b.scale = 0x3ff0000000000000ull;b.slot = slot;final_projectile_recolor(pool,slot,color[0],color[1],color[2]);pool.sounds.raise(41);};
    const auto tracked=[&](std::uint32_t slot){auto& b=bullet(slot);b.counters[0] = 0xffffffffu;b.counters[1] = 0;b.counters[2] = 1;b.counters[3] = 1;b.counters[4] = 0;b.values[0] = trailSample(pool, integer(0));};
    if(frame()>=60&&frame()<=339){
        if(frame()<=109)real(11)=m.store(m.add(m.load(real(11)),m.constant(7.0)));else if(frame()>=290)real(10)=m.store(m.add(m.load(real(10)),m.constant(7.0)));
        for(unsigned i=0;i<=10;++i){const auto angle=m.store(m.sub(m.mul(m.integer(i),m.constant(0.5711986642890546)),m.constant(angle::halfPi)));const auto cosine=m.store(trig::cosine(angle)),sine=m.store(trig::sine(angle));
            const auto y2=colorInteger(m.mul(m.load(sine),m.load(real(11))))+166u;const auto x2=colorInteger(m.mul(m.load(cosine),m.load(real(11))))+224u;const auto y1=colorInteger(m.mul(m.load(sine),m.load(real(10))))+166u;const auto x1=colorInteger(m.mul(m.load(cosine),m.load(real(10))))+224u;actions.output.drawLine(x1,y1,x2,y2,0xffff,1);
        }
    }
    if(stage.frame==1){target(150.0,20.0);real(10)=0;real(11)=0;return;}
    if(stage.frame==110){actions.beginAttack(80,0,spells::Maelstrom);return;}
    if(stage.frame==200){effect_at(10,{{0,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(150.0));costume(3);return;}
    if(stage.frame==240){constexpr std::array<double,6> speeds{{4.8,4.6,4.3,3.9,3.4,2.8}};for(unsigned kind:{2u,1u})for(auto speed:speeds)emit_projectiles(pool,{{kind,0,{{0,255,255}},2,255,1,41},crt_sse2::bits(192.0),crt_sse2::bits(150.0),11,crt_sse2::bits(0.5711986642890546),crt_sse2::bits(speed),crt_sse2::bits(-angle::halfPi),1,0},player,stage,random,precision);return;}
    if(stage.frame==245){enemy().behavior = 0;enemy().position.x = crt_sse2::bits(90000.0);enemy().position.y = crt_sse2::bits(90000.0);return;}
    if(frame()>=280&&frame()<=349){easeInPlace(real(1),crt_sse2::bits(224.0),crt_sse2::bits(20.0),m.precision);return;}if(frame()<350)return;
    if(stage.frame==350){real(0)=crt_sse2::bits(192.0);real(1)=crt_sse2::bits(224.0);effect_at(10,{{0,255,255}},real(0),real(1));costume(3);return;}
    if(stage.frame==390){initialize(0,2,30,2,{{0,127,127}});for(unsigned i=0;i<6;++i){bullet(0).counters[i] = 0;bullet(1).counters[i] = 0;}bullet(0).position.x = real(0);bullet(0).position.y = real(1);bullet(0).behavior = 170;integer(0)=0;return;}
    if(stage.frame==410){for(unsigned i=0;i<6;++i){bullet(0).counters[i] = 1;bullet(0).values[i] = 0;}return;}
    if(stage.frame==720){for(unsigned i=0;i<6;++i){bullet(1).counters[i] = 1;bullet(1).values[i] = crt_sse2::bits(270.0);}return;}
    if(stage.frame==760){effect_at(10,{{64,255,0}},real(0),real(1));integer(0)=99;return;}
    if(frame()>=800&&frame()<=1150){if(signedRemainder(stage.frame,50)==0){++integer(0);const auto slot=integer(0);initialize(slot,1,2,2,{{32,200,0}});tracked(slot);constexpr std::array<double,8> radii{{60.0,-60.0,53.0,-53.0,49.0,-42.0,42.0,-35.0}};for(unsigned i=0;i<8;++i)if(stage.frame==800u+i*50u){bullet(slot).values[1] = crt_sse2::bits(radii[i]);break;}bullet(slot).position.x = real(0);bullet(slot).position.y = real(1);bullet(slot).behavior = 25;}return;}
    if(frame()>=1600&&frame()<=2600){
        if(stage.frame==1600)effect_at(10,{{255,0,0}},real(0),real(1));
        else if(frame()>=1640&&frame()<=1899){if(signedRemainder(stage.frame,6)==0){++integer(0);const auto slot=integer(0);initialize(slot,2,3,0,{{255,0,0}});tracked(slot);bullet(slot).values[1] = crt_sse2::bits(-100.0);bullet(slot).position.x = real(0);bullet(slot).position.y = real(1);bullet(slot).behavior = 25;}}
        else if(stage.frame==2100)effect_at(10,{{0,0,255}},real(0),real(1));
        else if(frame()>=2140&&frame()<=2399&&signedRemainder(stage.frame,6)==0){++integer(0);const auto slot=integer(0);initialize(slot,2,3,0,{{0,0,255}});tracked(slot);bullet(slot).values[1] = crt_sse2::bits(120.0);bullet(slot).position.x = real(0);bullet(slot).position.y = real(1);bullet(slot).behavior = 25;}return;
    }
    if(frame()<3000)return;
    const auto select_ring=[&](){const auto dx=m.sub(m.load(real(0)),m.load(player.position.x)),dy=m.sub(m.load(real(1)),m.load(player.position.y));const auto distance=m.store(finite_square_root(m.store(m.add(m.mul(dx,dx),m.mul(dy,dy))),m.precision));constexpr std::array<double,5> bounds{{80.0,120.0,160.0,200.0,240.0}};for(unsigned i=0;i<5;++i)if(compare(m.constant(bounds[i]),m.load(distance))>=0)return i;return 5u;};
    if(signedRemainder(stage.frame,200)<=39){if(signedRemainder(stage.frame,200)==0)effect_at(10,{{255,0,255}},real(0),real(1));const auto ring=select_ring();for(unsigned i=0;i<6;++i)bullet(0).counters[i] = i==ring?2u:1u;}
    else if(signedRemainder(stage.frame,200)==40){const auto ring=select_ring();bullet(0).counters[ring] = 2;const auto direction=m.store(m.integer(signedRemainder(integer(0),2)!=0?80u:0xffffffb0u));const auto dx=m.store(m.sub(m.load(player.position.x),m.load(real(0)))),dy=m.store(m.sub(m.load(player.position.y),m.load(real(1))));auto angle=m.store(trig::atan2(dy,dx));
        for(unsigned i=0;i<3;++i){if(i)angle=m.store(m.add(m.load(angle),m.constant(2.0943951023932)));++integer(0);const auto slot=integer(0);initialize(slot,2,1,0,{{127,0,127}});auto& b=bullet(slot);b.counters[0] = 0xffffffffu;b.counters[1] = ring;b.counters[2] = 0;b.counters[3] = 1;b.counters[4] = 0;b.values[0] = m.store(degreesExtended(angle,m.precision));b.values[1] = direction;b.position.x = real(0);b.position.y = real(1);auto value=trig::cosine(angle);b.velocity.x = m.store(m.add(value,value));value=trig::sine(angle);b.velocity.y = m.store(m.add(value,value));b.behavior = 25;}
    }
}
}}
