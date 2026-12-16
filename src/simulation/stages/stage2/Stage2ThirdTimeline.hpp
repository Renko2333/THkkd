// 二面part2完整67B790..67BF50，依次保留分配、实时帧重读、随机与清弹写入。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
namespace kaikeidou {
inline void stage2_third_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto signed_frame=[&](){return stage.frame>>31?std::int64_t(stage.frame)-0x100000000ll:std::int64_t(stage.frame);};
    const auto spawn=[&](std::uint32_t kind,std::uint32_t hp,std::uint32_t behavior,std::uint32_t items)->Enemy*{
        const auto slot=allocate_enemy(enemies);if(slot==-1)return nullptr;auto& enemy=enemies.enemies[static_cast<std::size_t>(slot)];
        enemy.kind = kind;enemy.maxHp = hp;enemy.hp = hp;enemy.behavior = behavior;enemy.drops = items;return &enemy;
    };
    const auto angle=[&](){return m.store(m.mul(random.real_number(0x40b88b0000000000ull,precision),binary_float::binary64(0x3f50624dd2f1a9fcull)));};
    const auto select=[&](std::array<std::uint64_t,6> values){return values[stage.difficulty<6?stage.difficulty:3];};
    if(signed_frame()>=60&&signed_frame()<=130){
        if(signed_frame()%11==0){
            if(auto* enemy=spawn(0,60,30,1)){enemy->position.x = 0x4079400000000000ull;enemy->position.y = m.store(m.integer(static_cast<std::uint32_t>((signed_frame()%7)*28+10)));enemy->parameters.values[0] = 0xc010000000000000ull;enemy->parameters.values[1] = angle();}
            if(auto* enemy=spawn(1,60,31,1)){enemy->position.x = 0xc034000000000000ull;enemy->position.y = m.store(m.integer(static_cast<std::uint32_t>((signed_frame()%7)*28+10)));enemy->parameters.values[0] = 0x4010000000000000ull;enemy->parameters.values[1] = angle();}
        }
    }else if(signed_frame()>=380&&signed_frame()<=550){
        if(signed_frame()%20==0){
            if(auto* enemy=spawn(2,90,32,1)){enemy->position.x = m.store(m.integer(signed_frame()%40?40u:90u));enemy->position.y = 0xc034000000000000ull;enemy->parameters.values[0] = 0x4020000000000000ull;enemy->parameters.values[1] = angle();}
            if(auto* enemy=spawn(2,90,32,1)){enemy->position.x = m.store(m.integer(signed_frame()%40?344u:294u));enemy->position.y = 0xc034000000000000ull;enemy->parameters.values[0] = 0x4020000000000000ull;enemy->parameters.values[1] = angle();}
        }
    }else if(stage.frame==800){
        if(auto* enemy=spawn(3,170000,33,3)){enemy->position.x = 0x4068000000000000ull;enemy->position.y = 0xc034000000000000ull;enemy->parameters.values[0] = 0x4024000000000000ull;}
    }else if(stage.frame==1200){
        if(auto* enemy=spawn(4,250000,34,2)){enemy->position.x = 0x4068000000000000ull;enemy->position.y = 0xc034000000000000ull;enemy->parameters.counters[0] = 0;enemy->parameters.values[0] = 0x4039000000000000ull;
            enemy->parameters.values[2] = select({{0x3ffb333333333333ull,0x3ffe666666666666ull,0x4000cccccccccccdull,0x4002666666666666ull,0,0}});}
    }else if(stage.frame==1700){
        if(auto* enemy=spawn(5,250000,35,1)){enemy->position.x = 0x4068000000000000ull;enemy->position.y = 0xc034000000000000ull;
            const std::array<std::uint32_t,6> rates{{50,30,25,20,0,0}};enemy->parameters.counters[0] = rates[stage.difficulty<6?stage.difficulty:3];enemy->parameters.counters[1] = 0;enemy->parameters.values[0] = 0x4028000000000000ull;
            enemy->parameters.values[1] = select({{0x3ff8000000000000ull,0x3ffb333333333333ull,0x3ffe666666666666ull,0x4000cccccccccccdull,0,0}});}
    }else if(stage.frame==2200)clear_projectiles(projectiles,100);
    else if(stage.frame==2240){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
