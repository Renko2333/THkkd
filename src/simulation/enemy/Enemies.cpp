#include "simulation/Systems.hpp"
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
void updateEnemies(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    auto& input = world.input;
    for (std::uint32_t slot = 0; slot < world.enemies.enemies.size(); ++slot) {
        auto& enemy = world.enemies.enemies[slot];
        if (enemy.active != 1) continue;
        switch (enemy.behavior) {
        case EnemyBehavior::Idle: break;
        case EnemyBehavior::OpeningCurve:
            update_opening_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case EnemyBehavior::PausedFormation:
            update_second_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case EnemyBehavior::VerticalSine:
            update_third_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case EnemyBehavior::WideVerticalSine:
            update_fourth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case EnemyBehavior::LateralOscillation: update_fifth_enemy(enemy, battleBits); break;
        case EnemyBehavior::HorizontalSine:
            update_sixth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case EnemyBehavior::CrossingShot:
            update_seventh_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case EnemyBehavior::ParabolaRight:
            update_eighth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                battlePrecision);
            break;
        case EnemyBehavior::ParabolaLeft:
            update_ninth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case EnemyBehavior::VerticalReversal:
            update_tenth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                               battlePrecision);
            break;
        case EnemyBehavior::CornerRight:
            update_eleventh_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                  battlePrecision);
            break;
        case EnemyBehavior::CornerLeft:
            update_twelfth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                 battlePrecision);
            break;
        case EnemyBehavior::FallingVolley:
            update_thirteenth_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage, random,
                                    battlePrecision);
            break;
        case EnemyBehavior::ApproachCenter:
        case EnemyBehavior::MidbossWander:
        case EnemyBehavior::Gamble:
        case EnemyBehavior::ApproachPoint:
            update_boss_enemy(enemy.behavior, enemy, world.projectiles, player.position.x, player.position.y, stage,
                              random, battlePrecision);
            break;
        case EnemyBehavior::CrossingFormation:
        case EnemyBehavior::CenterVolley:
        case EnemyBehavior::DepartingFormation:
        case EnemyBehavior::StationaryGuard:
            update_later_enemy(enemy.behavior, enemy, world.projectiles, player.position.x, player.position.y,
                               stage, random, battlePrecision);
            break;
        case EnemyBehavior::MudBoat: update_twenty_second_enemy(enemy, battlePrecision); break;
        case EnemyBehavior::TanukiWar:
            update_twenty_third_enemy(enemy, world.projectiles, world.effects, player.position.x, player.position.y,
                                      stage, random, battlePrecision);
            break;
        case EnemyBehavior::SecondStageDescent:
        case EnemyBehavior::WideSway:
        case EnemyBehavior::RisingArc:
        case EnemyBehavior::SideArc:
        case EnemyBehavior::SecondStageGuard:
            update_stage2_first_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::MagneticWhirlpool:
            update_stage2_midboss_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage,
                                        random, battlePrecision);
            break;
        case EnemyBehavior::AccelerateRight:
        case EnemyBehavior::AccelerateLeft:
        case EnemyBehavior::DownwardBurst:
        case EnemyBehavior::AimedEntrance:
        case EnemyBehavior::SpiralEntrance:
        case EnemyBehavior::FanEntrance:
            update_stage2_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::SecondBossEntrance:
        case EnemyBehavior::Ammonite:
        case EnemyBehavior::WhirlpoolOrbit:
        case EnemyBehavior::BubbleRing:
        case EnemyBehavior::BubbleRingHard:
        case EnemyBehavior::BubbleRingLunatic:
        case EnemyBehavior::NarutoWhirlpool: {
            const auto target = Stage2BossTarget::after(slot, world.enemies, player);
            update_stage2_boss_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player.position.x,
                                     player.position.y, stage, random, battlePrecision, target);
        } break;
        case EnemyBehavior::ThirdStageVolley:
        case EnemyBehavior::ColorVolley:
        case EnemyBehavior::CircularFormation:
        case EnemyBehavior::ThirdStageGuard:
            update_stage3_first_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::RisingWave:
        case EnemyBehavior::DriftingWave:
        case EnemyBehavior::GroupDescent:
        case EnemyBehavior::ThirdStageSentinel:
            update_stage3_first_enemy_late(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::LadleRings:
        case EnemyBehavior::BottomlessLadle:
            update_stage3_midboss_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                        player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::PausedFan:
        case EnemyBehavior::PausedStream:
            update_stage3_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::SwallowEntrance:
        case EnemyBehavior::SwallowFirstNonspell:
        case EnemyBehavior::SwallowSecondNonspell:
        case EnemyBehavior::SwallowThirdNonspell:
            update_stage3_boss_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::SwallowForecast:
            update_stage3_boss_enemy_final(enemy, world.projectiles, world.effects, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::FourthStageFormation:
        case EnemyBehavior::OrbitGuard:
        case EnemyBehavior::SineDescent:
        case EnemyBehavior::StraightDescent:
        case EnemyBehavior::DiagonalVolley:
        case EnemyBehavior::SideGuard:
        case EnemyBehavior::DownwardGuard:
        case EnemyBehavior::CenterGuard:
            update_stage4_first_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::FourthMidboss:
            update_stage4_midboss_enemy(enemy, world.projectiles, player.position.x, player.position.y, stage,
                                        random, battlePrecision);
            break;
        case EnemyBehavior::RotatingVolley:
        case EnemyBehavior::BurstCycle:
        case EnemyBehavior::DivingWave:
        case EnemyBehavior::SidePair:
            update_stage4_third_enemy(enemy.behavior, enemy, world.projectiles, player.position.x,
                                      player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::FourthBossEntrance:
        case EnemyBehavior::MirageFirstNonspell:
        case EnemyBehavior::MirageSecondNonspell:
        case EnemyBehavior::MirageThirdNonspell:
            update_stage4_boss_enemy_early(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, world.boss.actor, random, battlePrecision);
            break;
        case EnemyBehavior::Mirage:
        case EnemyBehavior::Perspective:
            update_stage4_boss_enemy_final(enemy.behavior, enemy, world.projectiles, player.position.x,
                                           player.position.y, stage, random, battlePrecision);
            break;
        case EnemyBehavior::VortexTrio:
        case EnemyBehavior::VortexPair:
        case EnemyBehavior::VortexDrift:
        case EnemyBehavior::VortexRing:
        case EnemyBehavior::VortexFan:
        case EnemyBehavior::VortexGuard:
            update_stage5_first_enemy(enemy.behavior, enemy, world.projectiles, player, stage, world.background,
                                      random, battlePrecision);
            break;
        case EnemyBehavior::FollowVortex:
        case EnemyBehavior::Chorus:
            update_stage5_midboss_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage,
                                        world.background, random, battlePrecision);
            break;
        case EnemyBehavior::VortexCross:
        case EnemyBehavior::VortexSpray:
        case EnemyBehavior::VortexSpiral:
            update_stage5_third_enemy(enemy.behavior, enemy, world.projectiles, player, stage, world.background,
                                      random, battlePrecision);
            break;
        case EnemyBehavior::ApproachWithDamping:
        case EnemyBehavior::SwingAroundCenter:
        case EnemyBehavior::StepAroundCenter:
        case EnemyBehavior::WaterDance:
            update_stage5_boss_early_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                           battlePrecision);
            break;
        case EnemyBehavior::SeasonalDanceEasy:
        case EnemyBehavior::SeasonalDanceNormal:
        case EnemyBehavior::SeasonalDanceHard:
        case EnemyBehavior::SeasonalDanceLunatic:
        case EnemyBehavior::Cider:
            update_stage5_boss_final_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                           battlePrecision);
            break;
        case EnemyBehavior::SixthStageGuard:
        case EnemyBehavior::SixthStageCross:
        case EnemyBehavior::SixthStageDive:
        case EnemyBehavior::CurveLeft:
        case EnemyBehavior::CurveRight:
            update_stage6_first_enemy(enemy.behavior, enemy, world.projectiles, player, stage, random,
                                      battlePrecision);
            break;
        case EnemyBehavior::RedAndPurple:
        case EnemyBehavior::BlueAndRed:
        case EnemyBehavior::GreenAndPurple:
            update_stage6_midboss_enemy(enemy.behavior, enemy, world.projectiles, player, stage, world.boss.actor,
                                        world.boss.clock, input.down(BattleKey::Focus), random, battlePrecision);
            break;
        case EnemyBehavior::AlternatingSpray:
        case EnemyBehavior::DoubleSpray:
        case EnemyBehavior::Birth:
        case EnemyBehavior::Evolution:
        case EnemyBehavior::TrenchVertical:
            update_stage6_boss_early_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage,
                                           random, battlePrecision);
            break;
        case EnemyBehavior::TrenchHorizontal:
        case EnemyBehavior::MarineBenefitForward:
        case EnemyBehavior::MarineBenefitReverse:
        case EnemyBehavior::MarineBenefitEdge:
            update_stage6_boss_final_enemy(enemy.behavior, enemy, slot, world.projectiles, player, stage, random,
                                           battlePrecision, actions);
            break;
        case EnemyBehavior::ExtraFormation:
        case EnemyBehavior::ExtraDescent:
        case EnemyBehavior::ExtraCurveLeft:
        case EnemyBehavior::ExtraCurveRight:
        case EnemyBehavior::ExtraOrbit:
        case EnemyBehavior::ExtraOrbitGuard:
        case EnemyBehavior::ExtraDrift:
            update_ex_first_enemy(enemy.behavior, enemy, slot, world.projectiles, player, stage, random,
                                  battlePrecision, actions);
            break;
        case EnemyBehavior::ExtraSweeper:
        case EnemyBehavior::ExtraFlyby:
        case EnemyBehavior::ExtraPairedVolley:
        case EnemyBehavior::ExtraRectangle:
        case EnemyBehavior::ExtraArcRight:
        case EnemyBehavior::ExtraArcLeft:
        case EnemyBehavior::ExtraSlowingArc:
        case EnemyBehavior::ExtraDiagonal:
        case EnemyBehavior::ExtraWaveGuard:
        case EnemyBehavior::ExtraFinalGuard:
        case EnemyBehavior::ExtraTrajectory:
            update_ex_third_enemy(enemy.behavior, enemy, world.projectiles, world.effects, player, stage, random,
                                  battlePrecision);
            break;
        case EnemyBehavior::ColdEquations:
        case EnemyBehavior::SpaceTime:
            update_ex_boss_enemy(enemy.behavior, slot, world.enemies, world.projectiles, player, stage,
                                 world.boss.clock, random, battlePrecision, actions);
            break;
        case EnemyBehavior::TanukiSlumber:
        case EnemyBehavior::MotherAndDaughter:
        case EnemyBehavior::Flood:
        case EnemyBehavior::DefyingFatePair:
        case EnemyBehavior::DefyingFateFan:
        case EnemyBehavior::LifeAndDeath:
        case EnemyBehavior::RevolvingEmitter:
        case EnemyBehavior::LightRing:
        case EnemyBehavior::LightOffsetRing:
        case EnemyBehavior::LightRandomRing:
        case EnemyBehavior::LightStream:
        case EnemyBehavior::LightPairs:
            update_omniverse_enemy(world.enemies, slot, enemy.behavior, world.projectiles, world, random,
                                   battlePrecision, actions);
            break;
        }
        update_enemy_animation(enemy, battlePrecision);
    }
}
}
