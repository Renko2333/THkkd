// 完整恢复敌人行为14..17；行为0对应61f690空函数，计时及动画由原调用方另行推进。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/player/OptionsMotion.hpp"

namespace kaikeidou {
namespace boss_enemy_detail {


inline void ease(std::uint64_t& field,std::uint64_t target,std::uint64_t divisor,RandomPrecision precision){
    field = easeToward(field,target,divisor,static_cast<unsigned>(precision));
}
inline void move(Enemy& enemy,const StageState& parameters,std::uint64_t divisor,RandomPrecision precision){
    ease(enemy.position.x,parameters.reals[0],divisor,precision);ease(enemy.position.y,parameters.reals[1],divisor,precision);
}
inline std::uint64_t to_degrees(std::uint64_t angle,unsigned bits){using namespace binary_float;return to_binary64(divide(multiply(binary64(angle),integer(180),bits),binary64(fp::bits(angle::pi)),bits));}
inline std::uint64_t to_radians(std::uint64_t angle,unsigned bits){using namespace binary_float;return to_binary64(divide(multiply(binary64(angle),binary64(fp::bits(angle::pi)),bits),integer(180),bits));}
inline void choose_target(Enemy& enemy,std::uint64_t player_x,StageState& parameters,Random& random,RandomPrecision precision,bool sixteenth){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    enemy.age = 0;
    const auto px=fp::real(player_x);const auto clamped=px<120.?120.:(px>264.?264.:px);
    if(fp::real(enemy.position.x)>clamped){
        const auto shift=random.real_number(fp::bits(80.),precision);
        parameters.reals[0]=to_binary64(add(subtract(binary64(enemy.position.x),shift,bits),integer(20),bits));
    }else{
        const auto shift=random.real_number(fp::bits(80.),precision);
        parameters.reals[0]=to_binary64(subtract(add(shift,binary64(enemy.position.x),bits),integer(20),bits));
    }
    if(fp::real(parameters.reals[0])<60.)parameters.reals[0]=to_binary64(add(random.real_number(fp::bits(30.),precision),integer(60),bits));
    else if(fp::real(parameters.reals[0])>324.)parameters.reals[0]=to_binary64(subtract(integer(324),random.real_number(fp::bits(30.),precision),bits));
    parameters.reals[1]=to_binary64(add(random.real_number(fp::bits(sixteenth?40.:70.),precision),integer(sixteenth?35u:40u),bits));
}
inline void fire(Enemy& enemy,ProjectilePools& projectiles,std::uint64_t player_x,std::uint64_t player_y,
    const StageState& parameters,RandomPrecision precision,bool sixteenth){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    const auto dx=to_binary64(subtract(binary64(player_x),binary64(enemy.position.x),bits));
    const auto dy=to_binary64(subtract(binary64(player_y),binary64(enemy.position.y),bits));
    const auto aim=to_binary64(trig::atan2(dy,dx));
    const auto vx=to_binary64(multiply(trig::cosine(aim),binary64(parameters.reals[3]),bits));
    const auto vy=to_binary64(multiply(trig::sine(aim),binary64(parameters.reals[3]),bits));
    const auto degrees=to_degrees(aim,bits);
    for(unsigned ring=0;ring<(sixteenth?2u:1u);++ring){
        for(std::uint32_t i=0;signedWord(i)<=signedWord(parameters.integers[sixteenth?0:4]);++i){
            const auto slot=allocate_projectile(projectiles,{10,0,{{0,255,10}},0,255,1,41});
            if(slot==-1)continue;
            auto& bullet=projectiles.bullets[static_cast<std::size_t>(slot)];bullet.behavior = ProjectileBehavior::GambleCharge;
            bullet.position.x = enemy.position.x;bullet.position.y = enemy.position.y;
            Number offset;
            if(sixteenth){const auto value=signedWord(i*360u)/signedWord(parameters.integers[0]+1u);offset=integer(static_cast<std::uint32_t>(value));}
            else offset=multiply(integer(i),binary64(parameters.reals[2]),bits);
            const auto angle=to_radians(to_binary64(add(offset,binary64(degrees),bits)),bits);
            bullet.angle = angle;
            const auto cos=trig::cosine(angle);
            bullet.velocity.x = to_binary64(sixteenth?multiply(cos,binary64(fp::bits(3.5)),bits):add(cos,cos,bits));
            const auto sin=trig::sine(angle);
            bullet.velocity.y = to_binary64(sixteenth?multiply(sin,binary64(fp::bits(3.5)),bits):add(sin,sin,bits));
            bullet.values[0] = vx;bullet.values[1] = vy;bullet.values[2] = aim;
            bullet.values[3] = sixteenth?(ring?fp::bits(0.985):fp::bits(0.93)):fp::bits(0.99);bullet.age = 0;
        }
    }
}
}
inline void update_fourteenth_enemy(Enemy& enemy,RandomPrecision precision){
    boss_enemy_detail::ease(enemy.position.x,enemy.parameters.values[0],fp::bits(20.),precision);
    boss_enemy_detail::ease(enemy.position.y,enemy.parameters.values[1],fp::bits(20.),precision);
}
inline void update_seventeenth_enemy(Enemy& enemy,RandomPrecision precision){
    boss_enemy_detail::ease(enemy.position.x,enemy.parameters.values[0],enemy.parameters.values[2],precision);
    boss_enemy_detail::ease(enemy.position.y,enemy.parameters.values[1],enemy.parameters.values[3],precision);
}
inline void update_fifteenth_enemy(Enemy& enemy,ProjectilePools& projectiles,std::uint64_t player_x,std::uint64_t player_y,
    StageState& parameters,Random& random,RandomPrecision precision){
    boss_enemy_detail::move(enemy,parameters,fp::bits(30.),precision);
    const auto age=enemy.age;
    if(age==parameters.integers[0]||age==parameters.integers[1]||age==parameters.integers[2])
        boss_enemy_detail::fire(enemy,projectiles,player_x,player_y,parameters,precision,false);
    else if(age==parameters.integers[3])boss_enemy_detail::choose_target(enemy,player_x,parameters,random,precision,false);
}
inline void update_sixteenth_enemy(Enemy& enemy,ProjectilePools& projectiles,std::uint64_t player_x,std::uint64_t player_y,
    StageState& parameters,Random& random,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
    boss_enemy_detail::move(enemy,parameters,fp::bits(signedWord(enemy.age)>=150?18.:30.),precision);
    const auto age=enemy.age;
    if(age==150||age==200)boss_enemy_detail::fire(enemy,projectiles,player_x,player_y,parameters,precision,true);
    else if(age==155){
        if(fp::real(parameters.reals[0])<=192.)parameters.reals[0]=to_binary64(add(random.real_number(fp::bits(80.),precision),integer(242),bits));
        else parameters.reals[0]=to_binary64(binary_float::subtract(integer(142),random.real_number(fp::bits(80.),precision),bits));
        parameters.reals[1]=to_binary64(add(random.real_number(fp::bits(40.),precision),integer(35),bits));
    }else if(age==270)boss_enemy_detail::choose_target(enemy,player_x,parameters,random,precision,true);
}
inline void update_boss_enemy(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& projectiles,std::uint64_t player_x,std::uint64_t player_y,
    StageState& parameters,Random& random,RandomPrecision precision){
    switch(behavior){case EnemyBehavior::Idle:return;case EnemyBehavior::ApproachCenter:update_fourteenth_enemy(enemy,precision);return;case EnemyBehavior::MidbossWander:update_fifteenth_enemy(enemy,projectiles,player_x,player_y,parameters,random,precision);return;
    case EnemyBehavior::Gamble:update_sixteenth_enemy(enemy,projectiles,player_x,player_y,parameters,random,precision);return;case EnemyBehavior::ApproachPoint:update_seventeenth_enemy(enemy,precision);return;default:THKKD_THROW((std::out_of_range("Boss enemy behavior outside recovered range")));}
}
}
