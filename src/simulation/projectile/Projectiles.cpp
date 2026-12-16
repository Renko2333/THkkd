#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/projectile/BasicProjectileBehavior.hpp"
#include "simulation/stages/stage1/BossProjectileBehavior.hpp"
#include "simulation/stages/extra/ExBossControlProjectiles.hpp"
#include "simulation/stages/extra/ExBossEarlyFinal.hpp"
#include "simulation/stages/extra/ExBossEnemies.hpp"
#include "simulation/stages/extra/ExBossHeavy.hpp"
#include "simulation/stages/extra/ExBossLateOther.hpp"
#include "simulation/stages/extra/ExBossMiddleFinal.hpp"
#include "simulation/stages/extra/ExBossMiddleProjectile.hpp"
#include "simulation/stages/extra/ExBossOpeningProjectile.hpp"
#include "simulation/stages/extra/ExFirstProjectiles.hpp"
#include "simulation/stages/extra/ExMidbossProjectile.hpp"
#include "simulation/stages/extra/ExThirdProjectiles.hpp"
#include "simulation/stages/stage1/FinalBossProjectileBehavior.hpp"
#include "simulation/stages/stage1/LaterProjectileBehavior.hpp"
#include "simulation/stages/omniverse/OmniverseProjectiles.hpp"
#include "simulation/projectile/ProjectileMotionBehavior.hpp"
#include "simulation/stages/stage2/Stage2BossProjectileBehavior.hpp"
#include "simulation/stages/stage2/Stage2MidbossProjectileBehavior.hpp"
#include "simulation/stages/stage2/Stage2ThirdProjectileBehavior.hpp"
#include "simulation/stages/stage3/Stage3BossProjectileEarly.hpp"
#include "simulation/stages/stage3/Stage3BossProjectileFinal.hpp"
#include "simulation/stages/stage3/Stage3MidbossProjectileBehavior.hpp"
#include "simulation/stages/stage4/Stage4BossProjectileEarly.hpp"
#include "simulation/stages/stage4/Stage4BossProjectileFinal.hpp"
#include "simulation/stages/stage4/Stage4FirstProjectileBehavior.hpp"
#include "simulation/stages/stage4/Stage4MidbossProjectile.hpp"
#include "simulation/stages/stage5/Stage5BossEarlyProjectile.hpp"
#include "simulation/stages/stage5/Stage5BossFinalProjectiles.hpp"
#include "simulation/stages/stage5/Stage5BossFinalSecondary.hpp"
#include "simulation/stages/stage5/Stage5FirstProjectiles.hpp"
#include "simulation/stages/stage5/Stage5MidbossProjectile.hpp"
#include "simulation/stages/stage6/Stage6BossEarlyProjectiles.hpp"
#include "simulation/stages/stage6/Stage6BossFinalProjectile.hpp"
#include "simulation/stages/stage6/Stage6FirstProjectiles.hpp"
#include "simulation/stages/stage6/Stage6MidbossProjectile.hpp"

namespace kaikeidou {
void updateProjectiles(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    update_projectiles(world.projectiles, [&](std::uint32_t behavior, std::uint32_t index) {
        switch (behavior) {
        case 0:
        case 1:
        case 2:
        case 3: update_basic_projectile(world.projectiles.bullets[index], behavior, battleBits); break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11: update_projectile_motion(world.projectiles.bullets[index], behavior, battleBits); break;
        case 12:
        case 13:
        case 14:
            update_boss_projectile_motion(world.projectiles.bullets[index], behavior, world.enemies,
                                          world.boss.attack, stage, battleBits);
            break;
        case 15:
        case 16: update_later_projectile_motion(world.projectiles.bullets[index], behavior, battleBits); break;
        case 22:
        case 23:
        case 24:
            update_stage2_midboss_projectile(world.projectiles, index, behavior, world.enemies, world.boss.attack,
                                             stage, battlePrecision);
            break;
        case 26:
        case 27:
        case 28: update_stage2_third_projectile(world.projectiles, index, behavior, battlePrecision); break;
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36: update_stage2_boss_projectile(world.projectiles, index, behavior, stage, battlePrecision); break;
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
            update_stage3_midboss_projectile(world.projectiles, index, behavior, player.position.x,
                                             player.position.y, stage, random, battlePrecision);
            break;
        case 42:
        case 43:
        case 44:
            update_stage3_boss_projectile_early(world.projectiles, index, behavior, player.position.x,
                                                player.position.y, stage, random, battlePrecision);
            break;
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
            update_stage3_boss_projectile_final(world.projectiles, index, behavior, player.position.x,
                                                player.position.y, stage, random, battlePrecision);
            break;
        case 51:
            update_stage4_first_projectile(world.projectiles, index, behavior, player.position.x, player.position.y,
                                           stage, random, battlePrecision);
            break;
        case 52: update_stage4_midboss_projectile(world.projectiles, index, stage, battlePrecision); break;
        case 54:
        case 55:
        case 56:
            update_stage4_boss_projectile_early(world.projectiles, index, behavior, player.position.x,
                                                player.position.y, stage, random, battlePrecision);
            break;
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
            update_stage4_boss_projectile_final(world.projectiles, index, behavior, player.position.x,
                                                player.position.y, stage, random, battlePrecision);
            break;
        case 68:
        case 69:
        case 70:
            update_stage5_first_projectile(behavior, world.projectiles, index, world.background, stage.frame,
                                           battlePrecision);
            break;
        case 71:
        case 72:
            update_stage5_midboss_projectile(world.projectiles, index, behavior, player, stage, world.background,
                                             random, battlePrecision);
            break;
        case 73:
        case 74:
        case 75:
        case 76:
        case 77:
        case 78:
            update_stage5_boss_early_projectile(world.projectiles, index, behavior, world.enemies,
                                                world.boss.attack, player, stage, random, battlePrecision);
            break;
        case 79:
        case 81:
        case 86: update_stage5_boss_final_projectile(world.projectiles, index, behavior, battlePrecision); break;
        case 80:
        case 82:
        case 83:
        case 84:
            update_stage5_boss_final_secondary(world.projectiles, index, behavior, world.enemies, world.boss.attack,
                                               player, stage, random, battlePrecision, true);
            break;
        case 85: update_stage6_first_projectile(world.projectiles, index, behavior, battlePrecision); break;
        case 87:
        case 88:
        case 90:
        case 91:
        case 92:
            update_stage6_midboss_projectile(world.projectiles, index, behavior, player, stage, random,
                                             battlePrecision);
            break;
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
        case 99:
            update_stage6_boss_early_projectile(world.projectiles, index, behavior, player, stage, random,
                                                battlePrecision);
            break;
        case 100:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
            update_stage6_boss_final_projectile(world.projectiles, index, behavior, player, stage, random,
                                                battlePrecision);
            break;
        case 108: update_ex_first_projectile(world.projectiles, index, behavior, battlePrecision); break;
        case 109:
        case 110:
        case 111:
        case 112:
            update_ex_midboss_projectile(world.projectiles, index, behavior, player, stage, world.shake, random,
                                         battlePrecision);
            break;
        case 113:
        case 114:
        case 115:
        case 116:
            update_ex_third_projectile(world.projectiles, index, behavior, world.enemies, player, stage, random,
                                       battlePrecision);
            break;
        case 117:
        case 118:
        case 119:
        case 120:
            update_ex_boss_opening_projectile(world.projectiles, index, behavior, stage, battlePrecision);
            break;
        case 128:
        case 129:
        case 130:
        case 131:
        case 132:
        case 133:
        case 134:
        case 135:
        case 136:
        case 137:
        case 138:
        case 139:
            update_ex_boss_middle_projectile(world.projectiles, index, behavior, world.effects, player, stage,
                                             random, battlePrecision);
            break;
        case 140:
        case 141:
        case 142:
        case 143:
        case 144:
        case 145:
        case 146:
        case 149:
        case 151:
            update_ex_boss_early_final_projectile(world.projectiles, index, behavior, world.enemies, world.effects,
                                                  world.shake, player, stage, world.boss.attack, random,
                                                  battlePrecision);
            break;
        case 121:
        case 122:
        case 147:
        case 148:
        case 150:
        case 152:
        case 153:
        case 154:
        case 155:
        case 156:
        case 157:
        case 158:
        case 159:
        case 163:
        case 164:
        case 165:
        case 166:
            update_ex_boss_middle_final_projectile(world.projectiles, index, behavior, world.enemies, player, stage,
                                                   world.boss.attack, random, battlePrecision);
            break;
        case 190: update_ex_boss_enemy_projectile(world.projectiles, index, battlePrecision); break;
        case 170:
        case 171:
        case 172:
        case 173:
        case 174:
        case 175:
        case 176:
            update_ex_boss_heavy_projectile(world.projectiles, index, behavior, player, stage, world.effects,
                                            random, battlePrecision, actions);
            break;
        case 189:
        case 191:
            update_ex_boss_control_projectile(world.projectiles, index, behavior, player, random, battlePrecision,
                                              actions);
            break;
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
        case 167:
        case 168:
        case 169:
        case 177:
        case 178:
        case 179:
        case 180:
        case 181:
        case 182:
        case 183:
        case 184:
        case 185:
        case 186:
        case 187:
        case 188:
        case 192:
        case 193:
            update_ex_boss_late_other_projectile(world.projectiles, index, behavior, player, stage, world.enemies,
                                                 world.boss.attack, random, battlePrecision);
            break;
        case 194:
        case 195:
        case 196:
        case 197:
        case 198:
        case 199:
        case 200:
        case 201:
        case 202:
        case 203:
        case 204:
        case 205:
        case 206:
        case 207:
        case 208:
        case 209:
        case 210:
        case 211:
        case 212:
        case 213:
        case 214:
        case 215:
        case 216:
        case 217:
        case 218:
        case 219:
        case 220:
        case 221:
        case 222:
        case 223:
        case 224:
        case 225:
        case 226:
            update_omniverse_projectile(world.projectiles, index, behavior, world.enemies, world, random,
                                        battlePrecision, actions);
            break;
        default:
            update_final_boss_projectile(world.projectiles, index, behavior, player, world.enemies,
                                         world.boss.attack, stage, random, battlePrecision);
            break;
        }
    });
}
}
