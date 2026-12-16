// 恢复完整弹行为12..14，保留停顿帧、反弹顺序及共享方向对Boss槽的即时写入。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerOptions.hpp"

namespace kaikeidou {
inline void update_boss_projectile_motion(Projectile& projectile,std::uint32_t behavior,EnemyPool& enemies,
    const BossAttack& phase,StageState& parameters,unsigned precision){
    using namespace binary_float;
    const auto add_to=[&](std::uint64_t& field,std::uint64_t value){field = to_binary64(add(binary64(field),binary64(value),precision));};
    const auto multiply_by=[&](std::uint64_t& field,std::uint64_t value){field = to_binary64(multiply(binary64(field),binary64(value),precision));};
    const auto age=signedWord(projectile.age);
    if(behavior==12){
        if(age==80){
            projectile.color[0] = 255;projectile.color[1] = 170;projectile.color[2] = 0;
            projectile.velocity.x = options_detail::stored_bits(projectile.values[0]);
            projectile.velocity.y = options_detail::stored_bits(projectile.values[1]);
            projectile.angle = options_detail::stored_bits(projectile.values[2]);
            return;
        }
        add_to(projectile.position.x,projectile.velocity.x);add_to(projectile.position.y,projectile.velocity.y);
        if(age<80){multiply_by(projectile.velocity.x,projectile.values[3]);multiply_by(projectile.velocity.y,projectile.values[3]);}
        else{
            const auto x=crt_sse2::real(projectile.position.x),y=crt_sse2::real(projectile.position.y);
            if(y>468.||x<=-100.||x>=484.||y<=-150.)projectile.state = 0;
        }
        return;
    }
    if(behavior!=13&&behavior!=14)THKKD_THROW((std::out_of_range("Boss projectile behavior outside12..14")));
    if(age<=180){
        add_to(projectile.position.x,projectile.velocity.x);add_to(projectile.position.y,projectile.velocity.y);
        const auto x=crt_sse2::real(projectile.position.x);
        if(x<0.)projectile.velocity.x = projectile.velocity.x&0x7fffffffffffffffull;
        else if(x>384.)projectile.velocity.x = projectile.velocity.x|0x8000000000000000ull;
        if(crt_sse2::real(projectile.position.y)<0.)multiply_by(projectile.velocity.y,0xbff0000000000000ull);
        if(age>=160){multiply_by(projectile.velocity.x,0x3fee666666666666ull);multiply_by(projectile.velocity.y,0x3fee666666666666ull);}
    }else if(age<=200){
        const auto x=crt_sse2::real(projectile.position.x);
        if(behavior==13&&age==182){
            parameters.integers[0]=x<192.?0u:1u;
            if(parameters.difficulty==3){
                auto& enemy=enemies.enemies.at(phase.enemyIndex);enemy.age = 0;
                enemy.parameters.values[0] = to_binary64(integer(parameters.integers[0]*200u+92u));
                enemy.parameters.values[1] = 0x4051800000000000ull;
            }
        }else if(behavior==14&&age==200&&((parameters.integers[0]==0&&x<192.)||(parameters.integers[0]!=0&&x>=192.))){
            projectile.kind = 2;projectile.age = 201;projectile.blend = 2;projectile.behavior = 13;
            add_to(projectile.position.y,0xc014000000000000ull);
        }
    }else{
        add_to(projectile.position.y,behavior==13?0x4014000000000000ull:0x400c000000000000ull);
        if(crt_sse2::real(projectile.position.y)>480.)projectile.state = 0;
    }
}
}
