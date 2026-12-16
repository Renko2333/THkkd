#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage1/BossEnemyBehavior.hpp"
#include "simulation/stages/stage1/EnemyEighthBehavior.hpp"
#include "simulation/stages/stage1/EnemyEleventhBehavior.hpp"
#include "simulation/stages/extra/ExBossEnemies.hpp"
#include "simulation/stages/extra/ExFirstEnemies.hpp"
#include "simulation/stages/extra/ExThirdEnemies.hpp"
#include "simulation/stages/stage1/EnemyFifthBehavior.hpp"
#include "simulation/stages/stage1/EnemyFourthBehavior.hpp"
#include "simulation/stages/stage1/EnemyLaterBehavior.hpp"
#include "simulation/stages/stage1/EnemyNinthBehavior.hpp"
#include "simulation/stages/omniverse/OmniverseEnemies.hpp"
#include "simulation/stages/stage1/EnemyOpeningBehavior.hpp"
#include "simulation/stages/stage1/EnemySecondBehavior.hpp"
#include "simulation/stages/stage1/EnemySeventhBehavior.hpp"
#include "simulation/stages/stage1/EnemySixthBehavior.hpp"
#include "simulation/stages/stage2/Stage2BossEnemyBehavior.hpp"
#include "simulation/stages/stage2/Stage2FirstEnemyBehavior.hpp"
#include "simulation/stages/stage2/Stage2MidbossEnemyBehavior.hpp"
#include "simulation/stages/stage2/Stage2ThirdEnemyBehavior.hpp"
#include "simulation/stages/stage3/Stage3BossEnemyEarly.hpp"
#include "simulation/stages/stage3/Stage3BossEnemyFinal.hpp"
#include "simulation/stages/stage3/Stage3FirstEnemyEarly.hpp"
#include "simulation/stages/stage3/Stage3FirstEnemyLate.hpp"
#include "simulation/stages/stage3/Stage3MidbossEnemyBehavior.hpp"
#include "simulation/stages/stage3/Stage3ThirdEnemyBehavior.hpp"
#include "simulation/stages/stage4/Stage4BossEnemyEarly.hpp"
#include "simulation/stages/stage4/Stage4BossEnemyFinal.hpp"
#include "simulation/stages/stage4/Stage4FirstEnemyBehavior.hpp"
#include "simulation/stages/stage4/Stage4MidbossEnemy.hpp"
#include "simulation/stages/stage4/Stage4ThirdEnemyBehavior.hpp"
#include "simulation/stages/stage5/Stage5BossEarlyEnemy.hpp"
#include "simulation/stages/stage5/Stage5BossFinalEnemies.hpp"
#include "simulation/stages/stage5/Stage5FirstEnemies.hpp"
#include "simulation/stages/stage5/Stage5MidbossEnemy.hpp"
#include "simulation/stages/stage5/Stage5ThirdEnemies.hpp"
#include "simulation/stages/stage6/Stage6BossEarlyEnemies.hpp"
#include "simulation/stages/stage6/Stage6BossFinalEnemy.hpp"
#include "simulation/stages/stage6/Stage6FirstEnemies.hpp"
#include "simulation/stages/stage6/Stage6MidbossEnemy.hpp"
#include "simulation/stages/stage1/EnemyTenthBehavior.hpp"
#include "simulation/stages/stage1/EnemyThirdBehavior.hpp"
#include "simulation/stages/stage1/EnemyThirteenthBehavior.hpp"
#include "simulation/stages/stage1/EnemyTwelfthBehavior.hpp"
#include "simulation/stages/stage1/EnemyBossNextBehavior.hpp"

namespace kaikeidou {
inline void updateEnemies(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    auto& input = world.input;
    for (std::uint32_t slot = 0; slot < world.enemies.enemies.size(); ++slot) {
        auto& enemy = world.enemies.enemies[slot];
        if (enemy.active != 1) continue;
        switch (enemy.behavior) {
        case 0: break;
        case 1:
            update_opening_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case 2:
            update_second_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case 3:
            update_third_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case 4:
            update_fourth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case 5: update_fifth_enemy(enemy, battleBits); break;
        case 6:
            update_sixth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case 7:
            update_seventh_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case 8:
            update_eighth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case 9:
            update_ninth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case 10:
            update_tenth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case 11:
            update_eleventh_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                  battlePrecision);
            break;
        case 12:
            update_twelfth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case 13:
            update_thirteenth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                    battlePrecision);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            update_boss_enemy(enemy.behavior, enemy, world.projectiles, player.position.x, player.position.y, stage,
                              random, battlePrecision);
            break;
        case 18:
        case 19:
        case 20:
        case 21:
            update_later_enemy(enemy.behavior, enemy, world.projectiles, player.position.x, player.position.y,
                               stage, random, battlePrecision);
            break;
        case 22: update_twenty_second_enemy(enemy, battlePrecision); break;
        case 23:
            update_twenty_third_enemy(enemy, world.projectiles, world.effects, player.position.x, player.position.y,
                                      stage, random, battlePrecision);
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
            update_stage2_first_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case 29:
            update_stage2_midboss_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage,
                                        random, battlePrecision);
            break;
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
            update_stage2_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42: {
            const auto target = Stage2BossTarget::after(slot, world.enemies, player);
            update_stage2_boss_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player.position.x,
                                     player.position.y, stage, random, battlePrecision, target);
        } break;
        case 43:
        case 44:
        case 45:
        case 46:
            update_stage3_first_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
            break;
        case 47:
        case 48:
        case 49:
        case 50:
            update_stage3_first_enemy_late(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case 51:
        case 52:
            update_stage3_midboss_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                        player.position.y, stage, random, battlePrecision);
            break;
        case 53:
        case 54:
            update_stage3_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case 55:
        case 56:
        case 57:
        case 58:
            update_stage3_boss_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case 59:
            update_stage3_boss_enemy_final(enemy, world.projectiles, world.effects, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
            update_stage4_first_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case 68:
            update_stage4_midboss_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage,
                                        random, battlePrecision);
            break;
        case 69:
        case 70:
        case 71:
        case 72:
            update_stage4_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case 73:
        case 74:
        case 75:
        case 76:
            update_stage4_boss_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, world.boss.actor, random,
                                           battlePrecision);
            break;
        case 77:
        case 78:
            update_stage4_boss_enemy_final(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 84:
            update_stage5_first_enemy(enemy.behavior, enemy, world.projectiles, player, stage, world.background,
                                      random, battlePrecision);
            break;
        case 85:
        case 86:
            update_stage5_midboss_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage,
                                        world.background, random, battlePrecision);
            break;
        case 87:
        case 88:
        case 89:
            update_stage5_third_enemy(enemy.behavior, enemy, world.projectiles, player, stage, world.background,
                                      random, battlePrecision);
            break;
        case 90:
        case 91:
        case 92:
        case 93:
            update_stage5_boss_early_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                           battlePrecision);
            break;
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
            update_stage5_boss_final_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                           battlePrecision);
            break;
        case 99:
        case 100:
        case 101:
        case 102:
        case 103:
            update_stage6_first_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                      battlePrecision);
            break;
        case 106:
        case 107:
        case 108:
            update_stage6_midboss_enemy(enemy.behavior, enemy, world.projectiles, player, stage,
                                        world.boss.actor, world.boss.clock, input.down(BattleKey::Focus),
                                        random, battlePrecision);
            break;
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
            update_stage6_boss_early_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage,
                                           random, battlePrecision);
            break;
        case 114:
        case 116:
        case 117:
        case 138:
            update_stage6_boss_final_enemy(enemy.behavior, enemy, slot, world.projectiles, player, stage, random,
                                           battlePrecision, actions);
            break;
        case 118:
        case 119:
        case 120:
        case 121:
        case 122:
        case 123:
        case 124:
            update_ex_first_enemy(enemy.behavior, enemy, slot, world.projectiles, player, stage, random,
                                  battlePrecision, actions);
            break;
        case 125:
        case 126:
        case 127:
        case 128:
        case 129:
        case 130:
        case 131:
        case 132:
        case 133:
        case 134:
        case 135:
            update_ex_third_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage, random,
                                  battlePrecision);
            break;
        case 136:
        case 137:
            update_ex_boss_enemy(enemy.behavior, slot, world.enemies, world.projectiles, player, stage,
                                 world.boss.clock, random, battlePrecision, actions);
            break;
        case 139:
        case 140:
        case 141:
        case 142:
        case 143:
        case 144:
        case 145:
        case 146:
        case 147:
        case 148:
        case 149:
        case 150:
            update_omniverse_enemy(world.enemies, slot, enemy.behavior, world.projectiles, world, random,
                                   battlePrecision, actions);
            break;
        }
        update_enemy_animation(enemy, battlePrecision);
    }
}
}
