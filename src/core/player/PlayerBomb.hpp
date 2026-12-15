// 完整65e330/65d7b0炸弹更新和65d470初始化，原屏震、速度及屏内筛选依赖同序执行。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/player/PlayerBombPool.hpp"
#include "core/player/PlayerBombContext.hpp"
#include "core/player/PlayerShotFireContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/player/PlayerOptions.hpp"
#include "core/math/FiniteSqrt.hpp"
#include "core/shared/FloorToInt32.hpp"
namespace kaikeidou {
inline void reset_player_bomb_speed(PlayerState& player,std::uint32_t character,std::uint64_t multiplier,unsigned precision){
    const options_motion_detail::Arithmetic m{precision};
    player.fastSpeed = m.store(m.mul(m.n(character==1?5.:4.5),m.q(multiplier)));
    player.slowSpeed = m.store(m.mul(m.n(2.),m.q(multiplier)));
    player.fastDiagonal = m.store(m.div(m.q(player.fastSpeed),finite_square_root(crt_sse2::bits(2.),precision)));
    player.slowDiagonal = m.store(m.div(m.q(player.slowSpeed),finite_square_root(crt_sse2::bits(2.),precision)));
}
inline bool player_bomb_enemy_visible(const Enemy& enemy){
    const auto x=crt_sse2::real(enemy.quad(0x38)),y=crt_sse2::real(enemy.quad(0x40));return x>0.&&x<384.&&y>0.&&y<448.;
}
inline void initialize_player_bomb(PlayerState& player,PlayerBombPool& pool,const PlayerShotFireContext& fire,
    BossPhaseContext& boss,EffectShake& shake,GameMath& math,unsigned precision){
    const options_motion_detail::Arithmetic m{precision};auto& b=pool.bombs[0];
    player.bombs = player.bombs-1u;player.state = 0;
    player.bombTicks = player_bomb_durations.at(fire.options.character*3u+fire.options.weapon);
    player.bombCaption.x = crt_sse2::bits(-384.);player.bombCaption.y = crt_sse2::bits(128.);boss.bomb_flag=1;
    const auto selector=fire.options.character*10u+fire.options.weapon;
    const auto at_player=[&](){b.position.x = options_detail::stored_bits(player.position.x);b.position.y = options_detail::stored_bits(player.position.y);};
    if(selector==0){
        player.invincibility = player.bombTicks+20u;at_player();b.scale = crt_sse2::bits(0.);b.radius = crt_sse2::bits(.1);b.phase = crt_sse2::bits(0.);b.rotation = crt_sse2::bits(14.);b.intensity = crt_sse2::bits(255.);
        b.spin = m.store(m.mul(math.sine(b.phase),m.q(b.rotation)));
    }else if(selector==1){
        player.invincibility = player.bombTicks+20u;b.center.x = options_detail::stored_bits(player.position.x);b.center.y = options_detail::stored_bits(player.position.y);
        b.scale = 0x3fe921fb54442d28ull;b.radius = crt_sse2::bits(128.);b.phase = crt_sse2::bits(10.);b.rotation = crt_sse2::bits(0.);b.intensity = crt_sse2::bits(10.);b.spin = crt_sse2::bits(.18);b.orbScale = crt_sse2::bits(1.);
    }else if(selector==2){player.invincibility = player.bombTicks+20u;at_player();b.scale = crt_sse2::bits(0.);b.radius = crt_sse2::bits(0.);}
    else if(selector==10){player.invincibility = player.bombTicks+20u;b.scale = crt_sse2::bits(0.);pool.bombs[1].scale = crt_sse2::bits(2.);b.phase = crt_sse2::bits(0.);b.rotation = crt_sse2::bits(0.);b.intensity = crt_sse2::bits(0.);b.spin = crt_sse2::bits(0.);}
    else if(selector==11||selector==12||selector==20){
        player.invincibility = player.bombTicks+60u;reset_player_bomb_speed(player,fire.options.character,crt_sse2::bits(selector==11?.1:.3),precision);
        set_effect_screen_shake(shake,4,player_bomb_durations[selector==11?4:selector==12?5:6]);
    }else if(selector==21)player.invincibility = player.bombTicks+20u;
    else if(selector==22){player.invincibility = player.bombTicks+20u;at_player();b.scale = crt_sse2::bits(0.);b.radius = crt_sse2::bits(0.);b.strength = 32;}
}
inline void update_player_bombs(PlayerState& player,PlayerBombPool& pool,PlayerBombContext& context,
    PlayerShotFireContext& fire,BossPhaseContext& boss,const EnemyDamageContext& damage,const EnemyPool& enemies,
    EffectShake& shake,Random& random,PlayerShotFireInput& input,GameMath& math,unsigned precision){
    using options_detail::signed_word;const options_motion_detail::Arithmetic m{precision};auto& b=pool.bombs[0];
    if(player.bombs!=0&&(player.state==0||player.state==1||(player.state==2&&signed_word(player.stateTicks)>=40))&&player.bombTicks==0){
        auto key=input.read_counter(context.bomb_binding);
        if(fire.replay_variant){key=key!=0?1u:0u;if(fire.replay_mode!=0)key=(fire.replay_buttons>>4)&1u;else fire.replay_buttons|=key*16u;}
        if(key==1&&fire.fire_lock==0)initialize_player_bomb(player,pool,fire,boss,shake,math,precision);
    }
    if(player.bombTicks==0)return;
    if(signed_word(damage.field_a7eaac-damage.field_a7eaa4)>signed_word(damage.field_a7eab0))boss.bomb_flag=1;
    if(signed_word(player.bombTicks)<30)player.bombCaption.x = ease_option_value(player.bombCaption.x,crt_sse2::bits(-384.),crt_sse2::bits(20.),precision);
    else if(crt_sse2::real(player.bombCaption.y)<428.){
        if(crt_sse2::real(player.bombCaption.x)<0.)player.bombCaption.x = ease_option_value(player.bombCaption.x,crt_sse2::bits(1.),crt_sse2::bits(12.),precision);
        else player.bombCaption.y = ease_option_value(player.bombCaption.y,crt_sse2::bits(429.),crt_sse2::bits(12.),precision);
    }
    const auto duration=player_bomb_durations.at(fire.options.character*3u+fire.options.weapon);
    if(signed_word(player.bombTicks)>signed_word(duration-32u))context.screen_tint=static_cast<std::uint8_t>((player.bombTicks-(duration-32u))*6u+63u);
    else if(signed_word(player.bombTicks)<32)context.screen_tint=static_cast<std::uint8_t>((32u-player.bombTicks)*6u+63u);
    const auto add = [&](std::uint64_t& field, binary_float::Number value) { field = m.store(m.add(m.q(field), value)); };
    const auto addc = [&](std::uint64_t& field, double value) { add(field, m.n(value)); };
    const auto mulc = [&](std::uint64_t& field, double value) { field = m.store(m.mul(m.q(field), m.n(value))); };
    const auto selector=fire.options.character*10u+fire.options.weapon;const auto timer=signed_word(player.bombTicks);
    if(selector==0){
        if(timer<=40){mulc(b.rotation, .707);addc(b.intensity, -6.2);}
        else{add(b.scale, m.q(b.radius));mulc(b.radius, .96);addc(b.phase, .043);}
        b.spin = m.store(m.mul(math.sine(b.phase),m.q(b.rotation)));
    }else if(selector==1){
        if(timer<=signed_word(player_bomb_durations[1]-10u)){addc(b.spin, .0001);if(timer<20)addc(b.orbScale, -.05);}
        for(const auto& e:enemies.enemies)if(e.word(0)==1&&player_bomb_enemy_visible(e)){
            const auto x=m.store(m.sub(m.q(e.quad(0x38)),m.q(b.center.x)));
            const auto y=m.store(m.sub(m.q(e.quad(0x40)),m.q(b.center.y)));const auto angle=m.store(math.atan2(y,x));
            add(b.center.x, m.mul(math.cosine(angle),m.q(b.intensity)));add(b.center.y, m.mul(math.sine(angle),m.q(b.intensity)));break;
        }
        for(std::uint32_t i=0;i<8;++i){
            const auto angle=m.store(m.add(m.div(m.mul(m.i(i),m.q(0x400921fb54442d28ull)),m.n(4.)),m.q(b.scale)));
            const auto radius=m.store(m.mul(math.sine(b.rotation),m.q(b.radius)));
            pool.bombs[i].position.x = m.store(m.add(m.mul(math.cosine(angle),m.q(radius)),m.q(b.center.x)));
            pool.bombs[i].position.y = m.store(m.add(m.mul(math.sine(angle),m.q(radius)),m.q(b.center.y)));
        }
        add(b.scale, m.q(b.spin));addc(b.rotation, .05);
    }else if(selector==2){addc(b.position.y, -2.);addc(b.scale, -.07);if(timer>=signed_word(player_bomb_durations[2]-20u))addc(b.radius, .05);else if(timer<20)addc(b.radius, -.05);}
    else if(selector==10){
        if(timer>=signed_word(player_bomb_durations[3]-19u))addc(b.phase, 12.75);else if(timer<20)addc(b.phase, -12.75);
        const auto dx=m.store(m.mul(math.cosine(b.rotation),m.n(128.))),dy=m.store(m.mul(math.sine(b.rotation),m.n(128.)));
        b.position.x = m.store(m.add(m.q(player.position.x),m.q(dx)));b.position.y = m.store(m.add(m.q(player.position.y),m.q(dy)));
        pool.bombs[1].position.x = m.store(m.sub(m.q(player.position.x),m.q(dx)));pool.bombs[1].position.y = m.store(m.sub(m.q(player.position.y),m.q(dy)));
        addc(b.rotation, -.1);addc(b.scale, .00714);add(pool.bombs[1].scale, m.n(-.00714));
    }else if(selector==11){
        for(auto& v:pool.bombs)if(v.active==1){add(v.position.y, m.n(-32.));add(v.scale, m.q(v.radius));v.radius = m.store(m.mul(m.q(v.radius),m.n(.6)));if(crt_sse2::real(v.position.y)<-256.)v.active = 0;}
        if(timer>=20)for(auto& v:pool.bombs)if(v.active==0){v.active = 1;v.position.x = options_detail::stored_bits(player.position.x);v.position.y = options_detail::stored_bits(player.position.y);v.scale = crt_sse2::bits(.6);v.radius = crt_sse2::bits(.4);return;}
    }else if(selector==12){
        b.column() = floor_to_int32(m.store(m.div(m.add(m.q(player.position.x),m.n(32.)),m.n(64.))));
        b.row = floor_to_int32(m.store(m.div(m.q(player.position.y),m.n(64.))));
    }else if(selector==20){
        for(auto& v:pool.bombs)if(v.active==1){add(v.position.x, m.q(v.radius));add(v.position.y, m.q(v.phase));if(crt_sse2::real(v.position.x)<-32.)v.active = 0;}
        if(timer>=40)for(auto& v:pool.bombs)if(v.active==0){
            v.active = 1;v.position.x = crt_sse2::bits(416.);
            const auto offset=m.store(m.sub(random.real_number(crt_sse2::bits(128.),static_cast<RandomPrecision>(precision)),m.n(64.)));
            v.position.y = m.store(m.add(m.q(player.position.y),m.q(offset)));
            const auto angle=m.store(m.mul(m.i(player.bombTicks),m.n(.1)));
            v.scale = m.store(m.add(m.mul(math.sine(angle),m.n(.2)),m.q(0x400921fb54442d28ull)));
            v.radius = m.store(m.mul(math.cosine(v.scale),m.n(16.)));v.phase = m.store(m.mul(math.sine(v.scale),m.n(16.)));
            v.rotation = m.store(m.sub(m.n(255.),m.mul(m.q(offset&0x7fffffffffffffffull),m.n(3.))));return;
        }
    }else if(selector==21){
        for(auto& v:pool.bombs)if(v.active==1){add(v.position.y, m.q(v.scale));if(crt_sse2::real(v.position.y)<-90.)v.active = 0;}
        if(timer>=20&&player.bombTicks%4u!=0)for(auto& v:pool.bombs)if(v.active==0){
            v.active = 1;v.position.x = m.store(m.add(random.real_number(crt_sse2::bits(400.),static_cast<RandomPrecision>(precision)),m.n(-8.)));v.position.y = crt_sse2::bits(538.);
            v.scale = m.store(m.sub(m.mul(m.i(player.bombTicks-player_bomb_durations[7]),m.n(.07)),m.n(17.)));v.radius = crt_sse2::bits(90.);return;
        }
    }else if(selector==22){
        if(timer>=signed_word(player_bomb_durations[8]-99u)){add(b.scale, m.q(b.radius));addc(b.radius, .00015);}
        else if(timer>=signed_word(player_bomb_durations[8]-119u)){mulc(b.scale, 1.147);if(player.bombTicks==player_bomb_durations[8]-100u)set_effect_screen_shake(shake,4,player.bombTicks);}
        else if(timer<21){mulc(b.scale, .85);if(player.bombTicks==20)b.strength = 16;}
        else if(player.bombTicks==player_bomb_durations[8]-120u)b.strength = 20;
    }
}
}
