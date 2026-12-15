#pragma once
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase21(){
    if(stage.frame==32)services.retire_boss(0);else if(stage.frame==128)services.dialog(14);
    for(unsigned key=0;key<5;++key)if(signedWord(ex_boss_late_timeline_input(bindings[key],fire,input))>0)for(unsigned n=0;n<=key;++n)random.real_number(0x3ff0000000000000ull,precision);
}
inline void Engine::phase22(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(stage.frame==1){services.begin_boss_effect();presentation.entry_timer=1;}
    else if(stage.frame==30){
        enemy_at(integer(3)).parameters.values[0] = m.store(m.add(m.load(enemy_at(integer(3)).parameters.values[0]),m.constant(30.0)));enemy_at(integer(4)).parameters.values[0] = m.store(m.sub(m.load(enemy_at(integer(4)).parameters.values[0]),m.constant(30.0)));
        enemy_at(integer(2)).parameters.values[1] = m.store(m.add(m.load(enemy_at(integer(2)).parameters.values[1]),m.constant(40.0)));enemy_at(integer(3)).parameters.values[1] = m.store(m.add(m.load(enemy_at(integer(3)).parameters.values[1]),m.constant(50.0)));enemy_at(integer(4)).parameters.values[1] = m.store(m.add(m.load(enemy_at(integer(4)).parameters.values[1]),m.constant(50.0)));
    }else if(stage.frame==100){
        integer(5)=0;services.beginAttack(150,stage.bossHpMultiplier*16000u,spells::SpaceTime);
        enemy_at(integer(3)).maxHp = 13000;enemy_at(integer(3)).hp = 13000;enemy_at(integer(4)).maxHp = 13000;enemy_at(integer(4)).hp = 13000;
    }else if(stage.frame==160){
        for(unsigned i=2;i<=4;++i){enemy_at(integer(i)).behavior = 137;enemy_at(integer(i)).parameters.counters[1] = 0;enemy_at(integer(i)).parameters.counters[2] = 1;
            auto value=random.real_number(crt_sse2::bits(6283.0),precision);enemy_at(integer(i)).parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));value=random.real_number(crt_sse2::bits(6283.0),precision);enemy_at(integer(i)).parameters.values[1] = m.store(m.mul(value,m.constant(0.001)));
            enemy_at(integer(i)).parameters.values[2] = m.store(m.add(m.add(m.mul(m.integer(i),m.constant(0.0065)),m.constant(0.021)),m.constant(angle::pi)));enemy_at(integer(i)).parameters.values[3] = m.store(m.add(m.add(m.mul(m.integer(i),m.constant(0.0042)),m.constant(0.021)),m.constant(angle::pi)));enemy_at(integer(i)).age = i==2?0u:60u;
        }
        bullet(integer(0)).counters[1] = 1;bullet(integer(1)).counters[1] = 1;
    }
}
inline void Engine::phase23(){
    if(stage.frame==1){for(unsigned i=2;i<=4;++i)enemy_at(integer(i)).behavior = 0;clear_projectiles(pool,100);}
    else if(stage.frame==32){allocation.active=0;presentation.entry_state=0;set_effect_screen_shake(shake,10,8);
        for(unsigned i=0;i<80;++i)if(enemy_at(i).active==1){const auto y=enemy_at(i).position.y,x=enemy_at(i).position.x;const auto color=services.color(0,0,0);allocate_effect(effects,pool.sound_triggers,{1,color,x,y});enemy_at(i).active = 0;}clear_projectiles(pool,100);
    }else if(stage.frame==33)clear_projectiles(pool,100);else if(stage.frame==196){++stage.subphase;reset();}
}
inline void Engine::phase24(){if(stage.frame==128)services.dialog(15);}
inline void Engine::phase25(){
    if(stage.frame==1)services.award_stage_clear();else if(stage.frame==256)runtime.ending.fade=1;
    else if(stage.frame==511){services.pause_background();services.stop_music();services.return_to_title(fire.replay_variant);services.initialize_title_visuals();}
}
}}
