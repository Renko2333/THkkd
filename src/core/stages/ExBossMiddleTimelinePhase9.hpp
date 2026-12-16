#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase9(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}
    else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase9_reimu();else if(character==1)phase9_marisa();else phase9_sanae();
}
inline void Engine::phase9_reimu(){
    auto& s=pool.secondary[0];
    if(stage.frame==1){actions.beginAttack(76,stage.bossHpMultiplier*25000u,spells::Brane);enemy().contactDisabled = 1;}
    else if(stage.frame==60){effect(12,{{200,0,200}});costume(3);}
    else if(stage.frame==100){
        s.targetRadius = crt_sse2::bits(180.0);pool.sounds.raise(SoundCue::Bubble);
        for(unsigned i=0;i<3;++i){const auto a=random.real_number(crt_sse2::bits(6283.0),precision);real(i)=m.store(m.mul(a,m.constant(0.001)));}
        real(3)=crt_sse2::bits(angle::pi);real(5)=0;real(6)=crt_sse2::bits(8.0);real(7)=0;real(10)=crt_sse2::bits(0.0038);real(11)=crt_sse2::bits(0.0048);real(12)=crt_sse2::bits(0.0058);
    }else if(stage.frame==160)target(224.0,20.0);
    else if(stage.frame==220){
        s.behavior = 147;s.values[0] = 0;
        for(unsigned i=1;i<=9;++i)for(unsigned j=0;j<=9;++j){
            const auto slot=allocate_projectile(pool,{9,0,{{255u-i*25u,0,i*25u}},2,255,1,41});if(slot==-1)continue;
            auto value=trig::cosine(m.store(m.mul(m.integer(j),m.constant(0.6283185307179601))));const auto cx=m.store(value);
            value=trig::sine(m.store(m.mul(m.integer(i),m.constant(0.31415926535898003))));ex_vectors[i*10u+j].x = binary_float::to_binary32(m.mul(value,m.load(cx)));
            value=trig::sine(m.store(m.mul(m.integer(j),m.constant(0.6283185307179601))));const auto sy=m.store(value);
            value=trig::sine(m.store(m.mul(m.integer(i),m.constant(0.31415926535898003))));ex_vectors[i*10u+j].y = binary_float::to_binary32(m.mul(value,m.load(sy)));
            value=trig::cosine(m.store(m.mul(m.integer(i),m.constant(0.31415926535898003))));ex_vectors[i*10u+j].z = binary_float::to_binary32(value);
            // 原5CC6A0从j读取初位置，随后仍以i*10+j保存弹槽索引。
            auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[j].x),m.load(real(5))),m.load(s.position.x)));
            b.position.y = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[j].y),m.load(real(5))),m.load(s.position.y)));b.behavior = 25;b.clearProtected = 1;bullet(i*10u+j).linkedSlot() = static_cast<std::uint32_t>(slot);
        }
        for(unsigned i=0;i<2;++i){
            const auto slot=allocate_projectile(pool,{1,0,{{255u-i*255u,0,i*255u}},2,255,1,41});if(slot==-1)continue;
            ex_vectors[i].x = 0;ex_vectors[i].y = 0;const auto value=trig::cosine(m.store(m.mul(m.integer(i),m.constant(angle::pi))));ex_vectors[i].z = binary_float::to_binary32(value);
            auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[i].x),m.load(real(5))),m.load(s.position.x)));
            b.position.y = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[i].y),m.load(real(5))),m.load(s.position.y)));b.behavior = 25;b.clearProtected = 1;bullet(i).linkedSlot() = static_cast<std::uint32_t>(slot);
        }
    }else if(stage.frame==260)enemy().parameters.values[1] = crt_sse2::bits(50.0);
    if(frame()<220)return;
    constexpr std::array<double,4> increments{{0.003,0.004,0.005,0.0152}};
    for(unsigned i=0;i<4;++i)real(i)=m.store(m.add(m.load(real(i)),m.constant(increments[i])));
    easeInPlace(real(5),real(6),crt_sse2::bits(150.0),m.precision);easeInPlace(real(6),crt_sse2::bits(180.0),crt_sse2::bits(150.0),m.precision);
    const auto rotate=[&](unsigned index){
        for(unsigned axis=0;axis<3;++axis){const auto sine=trig::sine(real(axis));const auto angle=m.store(m.add(m.mul(sine,m.constant(0.0025)),m.load(real(10u+axis))));stage6_rotate_float3(axis,ex_vectors[index],angle,m.precision);}
        const auto slot=bullet(index).linkedSlot();auto& b=bullet(slot);b.position.x = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[index].x),m.load(real(5))),m.load(s.position.x)));
        b.position.y = m.store(m.add(m.mul(binary_float::finite_binary32(ex_vectors[index].y),m.load(real(5))),m.load(s.position.y)));
        const auto z=binary_float::finite_binary32(ex_vectors[index].z);b.opacity = index<2?colorInteger(m.add(m.mul(z,m.constant(100.0)),m.constant(145.0))):colorInteger(m.div(m.mul(z,m.constant(86.5)),m.constant(1.732)))+168u;
    };
    for(unsigned i=1;i<=9;++i)for(unsigned j=0;j<=9;++j)rotate(i*10u+j);for(unsigned i=0;i<2;++i)rotate(i);
}
inline void Engine::phase9_marisa(){
    auto& s=pool.secondary[0];
    if(stage.frame==1){actions.beginAttack(76,stage.bossHpMultiplier*19000u,spells::ChickenAndEgg);enemy().contactDisabled = 1;}
    else if(stage.frame==60){effect(12,{{255,255,255}});costume(3);}
    else if(stage.frame==100){s.targetRadius = crt_sse2::bits(120.0);pool.sounds.raise(SoundCue::Bubble);}
    else if(stage.frame==160){target(224.0,20.0);effect(12,{{255,0,0}});const auto a=random.real_number(crt_sse2::bits(6283.0),precision);real(0)=m.store(m.mul(a,m.constant(0.001)));real(1)=crt_sse2::bits(0.001);real(2)=crt_sse2::bits(200.0);real(3)=0;integer(10)=0xffffffffu;integer(11)=60;}
    else if(stage.frame==200){
        for(unsigned i=0;i<5;++i){const auto slot=allocate_projectile(pool,{2,1,{{255,0,0}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            const auto angle=m.mul(m.integer(i),m.constant(angle::pi));b.values[0] = m.store(m.div(m.add(angle,angle),m.constant(5.0)));b.values[2] = real(2);
            auto value=trig::cosine(m.store(m.add(m.load(real(0)),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(value,m.load(b.values[2])),m.load(s.position.x)));
            value=trig::sine(m.store(m.add(m.load(real(0)),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[2])),m.load(s.position.y)));b.behavior = 148;b.clearProtected = 1;b.counters[0] = 0;b.counters[1] = 0;integer(i)=static_cast<std::uint32_t>(slot);
        }
        const auto slot=allocate_projectile(pool,{18,1,{{255,240,0}},0,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);b.behavior = 150;b.clearProtected = 1;}enemy().parameters.values[1] = crt_sse2::bits(60.0);
    }
    if(frame()>=211&&frame()<=270)real(1)=m.store(m.add(m.load(real(1)),m.constant(0.00023)));
    if(frame()<211)return;
    const auto sine=trig::sine(real(3));real(0)=m.store(m.add(m.add(m.mul(sine,m.constant(0.006)),m.load(real(1))),m.load(real(0))));real(3)=m.store(m.add(m.load(real(3)),m.constant(0.01)));
    if(--integer(11))return;
    if(++integer(10)==5){for(unsigned i=0;i<5;++i){bullet(integer(i)).counters[0] = 1;bullet(integer(i)).counters[1] = 1;}integer(10)=0xffffffffu;integer(11)=90;}
    else{bullet(integer(integer(10))).counters[0] = 1;integer(11)=integer(10)==4?90u:60u;}
}
inline void Engine::phase9_sanae(){
    auto& s=pool.secondary[0];
    if(stage.frame==1){actions.beginAttack(90,stage.bossHpMultiplier*17000u,spells::ColdEquations);enemy().contactDisabled = 1;}
    else if(stage.frame==60){effect(12,{{255,255,255}});costume(3);}
    else if(stage.frame==100){s.targetRadius = crt_sse2::bits(160.0);pool.sounds.raise(SoundCue::Bubble);integer(2)=50;real(0)=crt_sse2::bits(1e-05);}
    if(frame()<150)return;
    if(signedWord(integer(2))>=1){
        --integer(2);if(integer(2)==40)effect_at(15,{{255,0,255}},s.position.x,s.position.y);
        else if(integer(2)==0){
            const auto source=spawnColoredEffect(effects,effect_prefix,pool.sounds,5,99999999,136,s.position.x,s.position.y);
            const auto slot=allocate_enemy(enemies);if(slot!=-1){auto& b=enemies.enemies.at(static_cast<std::uint32_t>(slot));auto& a=source==-1?effect_prefix:effects.effects.at(static_cast<std::uint32_t>(source));
                b.kind = a.enemyKind;b.maxHp = a.enemyHp;b.hp = b.maxHp;b.behavior = a.enemyBehavior;b.position.x = a.position.x;b.position.y = a.position.y;b.parameters.counters[0] = 60;b.parameters.counters[1] = b.parameters.counters[0];b.parameters.values[0] = crt_sse2::bits(0.2855993321445273);b.parameters.values[1] = crt_sse2::bits(0.392699081698725);
            }
            enemy().parameters.values[0] = crt_sse2::bits(compare(m.constant(192.0),m.load(s.position.x))>=0?344.0:40.0);
        }
    }else if(compare(m.constant(20.0),m.load(s.targetRadius))<0)s.targetRadius = m.store(m.sub(m.load(s.targetRadius),m.constant(0.03)));
}
}}
