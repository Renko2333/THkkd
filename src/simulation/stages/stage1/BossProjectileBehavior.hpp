// 恢复完整弹行为12..14，保留停顿帧、反弹顺序及共享方向对Boss槽的即时写入。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerOptions.hpp"

namespace kaikeidou {
inline void update_boss_projectile_motion(Projectile& projectile,ProjectileBehavior behavior,EnemyPool& enemies,
    const BossAttack& phase,StageState& parameters,unsigned precision){
    using namespace binary_float;
    const auto add_to=[&](std::uint64_t& field,std::uint64_t value){field = to_binary64(add(binary64(field),binary64(value),precision));};
    const auto multiply_by=[&](std::uint64_t& field,std::uint64_t value){field = to_binary64(multiply(binary64(field),binary64(value),precision));};
    const auto age=signedWord(projectile.age);
    if(behavior == ProjectileBehavior::GambleCharge){
        if(age==80){
            projectile.color[0] = 255;projectile.color[1] = 170;projectile.color[2] = 0;
            projectile.velocity.x = fp::stored(projectile.values[0]);
            projectile.velocity.y = fp::stored(projectile.values[1]);
            projectile.angle = fp::stored(projectile.values[2]);
            return;
        }
        add_to(projectile.position.x,projectile.velocity.x);add_to(projectile.position.y,projectile.velocity.y);
        if(age<80){multiply_by(projectile.velocity.x,projectile.values[3]);multiply_by(projectile.velocity.y,projectile.values[3]);}
        else{
            const auto x=fp::real(projectile.position.x),y=fp::real(projectile.position.y);
            if(y>468.||x<=-100.||x>=484.||y<=-150.)projectile.state = 0;
        }
        return;
    }
    if(behavior != ProjectileBehavior::GambleSelector&&behavior != ProjectileBehavior::GambleRelease)THKKD_THROW((std::out_of_range("Boss projectile behavior outside12..14")));
    if(age<=180){
        add_to(projectile.position.x,projectile.velocity.x);add_to(projectile.position.y,projectile.velocity.y);
        const auto x=fp::real(projectile.position.x);
        if(x<0.)projectile.velocity.x = projectile.velocity.x&fp::magnitudeMask;
        else if(x>384.)projectile.velocity.x = projectile.velocity.x|fp::signMask;
        if(fp::real(projectile.position.y)<0.)multiply_by(projectile.velocity.y,fp::bits(-1.0));
        if(age>=160){multiply_by(projectile.velocity.x,fp::bits(0.95));multiply_by(projectile.velocity.y,fp::bits(0.95));}
    }else if(age<=200){
        const auto x=fp::real(projectile.position.x);
        if(behavior == ProjectileBehavior::GambleSelector&&age==182){
            parameters.integers[0]=x<192.?0u:1u;
            if(parameters.difficulty==3){
                auto& enemy=enemies.enemies.at(phase.enemyIndex);enemy.age = 0;
                enemy.parameters.values[0] = to_binary64(integer(parameters.integers[0]*200u+92u));
                enemy.parameters.values[1] = fp::bits(70.0);
            }
        }else if(behavior == ProjectileBehavior::GambleRelease&&age==200&&((parameters.integers[0]==0&&x<192.)||(parameters.integers[0]!=0&&x>=192.))){
            projectile.kind = 2;projectile.age = 201;projectile.blend = 2;projectile.behavior = ProjectileBehavior::GambleSelector;
            add_to(projectile.position.y,fp::bits(-5.0));
        }
    }else{
        add_to(projectile.position.y,behavior == ProjectileBehavior::GambleSelector?fp::bits(5.0):fp::bits(3.5));
        if(fp::real(projectile.position.y)>480.)projectile.state = 0;
    }
}
}
