#include "simulation/math/PreciseMath.hpp"
#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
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
#include "simulation/stages/stage5/Stage5FirstProjectiles.hpp"
#include "simulation/stages/stage5/Stage5MidbossProjectile.hpp"
#include "simulation/stages/stage6/Stage6BossEarlyProjectiles.hpp"
#include "simulation/stages/stage6/Stage6BossFinalProjectile.hpp"
#include "simulation/stages/stage6/Stage6FirstProjectiles.hpp"
#include "simulation/stages/stage6/Stage6MidbossProjectile.hpp"

namespace kaikeidou {
namespace {
void checkField(Projectile& projectile) {
    const auto quadrant = static_cast<std::uint32_t>(projectile.behavior) & 3u;
    const auto x = fp::real(projectile.position.x);
    const auto y = fp::real(projectile.position.y);
    if ((quadrant < 2 ? x < -32. : x > 416.) || (quadrant % 2 == 0 ? y < -32. : y > 480.)) projectile.state = 0;
}

void translate(Projectile& projectile) {
    constexpr PreciseMath math{battleBits};
    for (const auto axis : {&Position::x, &Position::y})
        projectile.position.*axis =
            math.store(math.add(math.load(projectile.position.*axis), math.load(projectile.velocity.*axis)));
}

void accelerate(Projectile& projectile) {
    using namespace binary_float;
    for (const auto axis : {&Position::x, &Position::y}) {
        const auto multiplier = add(binary64(fp::bits(1.)), binary64(projectile.values[0]), battleBits);
        const auto displacement = multiply(multiplier, binary64(projectile.velocity.*axis), battleBits);
        projectile.position.*axis = to_binary64(add(displacement, binary64(projectile.position.*axis), battleBits));
    }
    projectile.values[0] =
        to_binary64(multiply(binary64(projectile.values[0]), binary64(projectile.values[1]), battleBits));
}

void ramp(Projectile& projectile) {
    using namespace binary_float;
    const auto age = signedWord(projectile.age);
    const auto start = signedWord(projectile.counters[0]);
    const auto end = signedWord(projectile.counters[1]);
    if (age >= end) {
        translate(projectile);
    } else if (age >= start) {
        const auto numerator = integer(projectile.age - projectile.counters[0]);
        const auto denominator = integer(projectile.counters[1] - projectile.counters[0]);
        const auto multiplier = binary64(to_binary64(divide(numerator, denominator, battleBits)));
        for (const auto axis : {&Position::x, &Position::y}) {
            const auto displacement = multiply(binary64(projectile.velocity.*axis), multiplier, battleBits);
            projectile.position.*axis =
                to_binary64(add(displacement, binary64(projectile.position.*axis), battleBits));
        }
    }
}

void updateMotion(BattleWorld& world, BattleActions& actions, Projectile& bullet, std::uint32_t index) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    const auto behavior = bullet.behavior;
    switch (behavior) {
    case ProjectileBehavior::StraightUpLeft:
    case ProjectileBehavior::StraightDownLeft:
    case ProjectileBehavior::StraightUpRight:
    case ProjectileBehavior::StraightDownRight:
        translate(bullet);
        checkField(bullet);
        break;
    case ProjectileBehavior::AccelerateUpLeft:
    case ProjectileBehavior::AccelerateDownLeft:
    case ProjectileBehavior::AccelerateUpRight:
    case ProjectileBehavior::AccelerateDownRight:
        accelerate(bullet);
        checkField(bullet);
        break;
    case ProjectileBehavior::RampUpLeft:
    case ProjectileBehavior::RampDownLeft:
    case ProjectileBehavior::RampUpRight:
    case ProjectileBehavior::RampDownRight:
        ramp(bullet);
        checkField(bullet);
        break;
    case ProjectileBehavior::GambleCharge:
    case ProjectileBehavior::GambleSelector:
    case ProjectileBehavior::GambleRelease:
        update_boss_projectile_motion(bullet, behavior, world.enemies, world.boss.attack, stage, battleBits);
        break;
    case ProjectileBehavior::CurvingShot:
    case ProjectileBehavior::SineShot: update_later_projectile_motion(bullet, behavior, battleBits); break;
    case ProjectileBehavior::WhirlpoolVertical:
    case ProjectileBehavior::WhirlpoolHorizontal:
    case ProjectileBehavior::MagneticWhirlpool:
        update_stage2_midboss_projectile(world.projectiles, index, behavior, world.enemies, world.boss.attack,
                                         stage, battlePrecision);
        break;
    case ProjectileBehavior::AimedTurn:
    case ProjectileBehavior::SpiralTurn:
    case ProjectileBehavior::WideTurn:
        update_stage2_third_projectile(world.projectiles, index, behavior, battlePrecision);
        break;
    case ProjectileBehavior::Ammonite:
    case ProjectileBehavior::SpiralPulse:
    case ProjectileBehavior::WhirlpoolX:
    case ProjectileBehavior::WhirlpoolY:
    case ProjectileBehavior::BubbleSeed:
    case ProjectileBehavior::BubbleOrbit:
    case ProjectileBehavior::BubbleBurst:
    case ProjectileBehavior::NarutoWhirlpool:
        update_stage2_boss_projectile(world.projectiles, index, behavior, stage, battlePrecision);
        break;
    case ProjectileBehavior::LadleRing:
    case ProjectileBehavior::LadleFork:
    case ProjectileBehavior::LadleSpray:
    case ProjectileBehavior::LadleWait:
    case ProjectileBehavior::LadleRelease:
        update_stage3_midboss_projectile(world.projectiles, index, behavior, player.position.x, player.position.y,
                                         stage, random, battlePrecision);
        break;
    case ProjectileBehavior::SwallowFirstFan:
    case ProjectileBehavior::SwallowSecondFan:
    case ProjectileBehavior::SwallowThirdFan:
        update_stage3_boss_projectile_early(world.projectiles, index, behavior, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
        break;
    case ProjectileBehavior::SwallowForecast:
    case ProjectileBehavior::ShortTrail:
    case ProjectileBehavior::LongTrail:
    case ProjectileBehavior::Storm:
    case ProjectileBehavior::Biwa:
    case ProjectileBehavior::RandomBend:
        update_stage3_boss_projectile_final(world.projectiles, index, behavior, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
        break;
    case ProjectileBehavior::FourthStageWave:
        update_stage4_first_projectile(world.projectiles, index, behavior, player.position.x, player.position.y,
                                       stage, random, battlePrecision);
        break;
    case ProjectileBehavior::ColorGate:
        update_stage4_midboss_projectile(world.projectiles, index, stage, battlePrecision);
        break;
    case ProjectileBehavior::MirageVolley:
    case ProjectileBehavior::MirageSeed:
    case ProjectileBehavior::MirageImage:
        update_stage4_boss_projectile_early(world.projectiles, index, behavior, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
        break;
    case ProjectileBehavior::SensoryEmitter:
    case ProjectileBehavior::SensorySpiral:
    case ProjectileBehavior::DreamSeal:
    case ProjectileBehavior::DreamShot:
    case ProjectileBehavior::DreamSealHard:
    case ProjectileBehavior::DreamShotHard:
    case ProjectileBehavior::AstralProjection:
    case ProjectileBehavior::PhantomMirror:
        update_stage4_boss_projectile_final(world.projectiles, index, behavior, player.position.x,
                                            player.position.y, stage, random, battlePrecision);
        break;
    case ProjectileBehavior::VortexTrio:
    case ProjectileBehavior::VortexPair:
    case ProjectileBehavior::VortexWave:
        update_stage5_first_projectile(behavior, world.projectiles, index, world.background, stage.frame,
                                       battlePrecision);
        break;
    case ProjectileBehavior::ChorusSpray:
    case ProjectileBehavior::ChorusRing:
        update_stage5_midboss_projectile(world.projectiles, index, behavior, player, stage, world.background,
                                         random, battlePrecision);
        break;
    case ProjectileBehavior::AimArrow:
    case ProjectileBehavior::AimRing:
    case ProjectileBehavior::WaterDanceHorizontal:
    case ProjectileBehavior::WaterDanceStream:
    case ProjectileBehavior::WaterDanceVertical:
        update_stage5_boss_early_projectile(world.projectiles, index, behavior, world.enemies, world.boss.attack,
                                            player, stage, random, battlePrecision);
        break;
    case ProjectileBehavior::SeasonalWave:
    case ProjectileBehavior::SeasonalDelay:
    case ProjectileBehavior::RisingRain:
        update_stage5_boss_final_projectile(world.projectiles, index, behavior, battlePrecision);
        break;
    case ProjectileBehavior::SixthStageGuard:
        update_stage6_first_projectile(world.projectiles, index, behavior, battlePrecision);
        break;
    case ProjectileBehavior::SirenFall:
    case ProjectileBehavior::SirenLine:
    case ProjectileBehavior::SirenOrbit:
        update_stage6_midboss_projectile(world.projectiles, index, behavior, player, stage, random,
                                         battlePrecision);
        break;
    case ProjectileBehavior::BirthArc:
    case ProjectileBehavior::Ribbon:
    case ProjectileBehavior::Spiral:
    case ProjectileBehavior::DelayRamp:
    case ProjectileBehavior::OceanArc:
    case ProjectileBehavior::OceanHoming:
    case ProjectileBehavior::BirthTarget:
        update_stage6_boss_early_projectile(world.projectiles, index, behavior, player, stage, random,
                                            battlePrecision);
        break;
    case ProjectileBehavior::TrenchStream:
    case ProjectileBehavior::Animal:
    case ProjectileBehavior::Mineral:
    case ProjectileBehavior::PlantSeed:
    case ProjectileBehavior::PlantLeaf:
        update_stage6_boss_final_projectile(world.projectiles, index, behavior, player, stage, random,
                                            battlePrecision);
        break;
    case ProjectileBehavior::ExtraOpening:
        update_ex_first_projectile(world.projectiles, index, behavior, battlePrecision);
        break;
    case ProjectileBehavior::HighTide:
    case ProjectileBehavior::HighTideFragment:
    case ProjectileBehavior::LowTide:
    case ProjectileBehavior::SaltMill:
        update_ex_midboss_projectile(world.projectiles, index, behavior, player, stage, world.shake, random,
                                     battlePrecision);
        break;
    case ProjectileBehavior::ExtraStream:
    case ProjectileBehavior::ExtraArc:
    case ProjectileBehavior::ExtraSpiral:
    case ProjectileBehavior::ExtraSpawner:
        update_ex_third_projectile(world.projectiles, index, behavior, world.enemies, player, stage, random,
                                   battlePrecision);
        break;
    case ProjectileBehavior::OrbitAnchor:
    case ProjectileBehavior::OrbitChild:
    case ProjectileBehavior::OrbitLink:
    case ProjectileBehavior::OrbitPivot:
        update_ex_boss_opening_projectile(world.projectiles, index, behavior, stage, battlePrecision);
        break;
    case ProjectileBehavior::SurpriseBurst:
    case ProjectileBehavior::SurpriseReturn:
    case ProjectileBehavior::PandoraOrbit:
    case ProjectileBehavior::PandoraChild:
    case ProjectileBehavior::PandoraDrift:
    case ProjectileBehavior::PandoraTurn:
    case ProjectileBehavior::HigherSelf:
    case ProjectileBehavior::Projection:
    case ProjectileBehavior::ProjectionUpLeft:
    case ProjectileBehavior::ProjectionDownLeft:
    case ProjectileBehavior::ProjectionUpRight:
    case ProjectileBehavior::ProjectionDownRight:
        update_ex_boss_middle_projectile(world.projectiles, index, behavior, world.effects, player, stage, random,
                                         battlePrecision);
        break;
    case ProjectileBehavior::AkashicRecord:
    case ProjectileBehavior::AkashicOrbit:
    case ProjectileBehavior::BroomStar:
    case ProjectileBehavior::Rewind:
    case ProjectileBehavior::RewindBurst:
    case ProjectileBehavior::RewindFragment:
        update_ex_boss_early_final_projectile(world.projectiles, index, behavior, world.enemies, world.effects,
                                              world.shake, player, stage, world.boss.attack, random,
                                              battlePrecision);
        break;
    case ProjectileBehavior::ReverseOrbit:
    case ProjectileBehavior::NestedOrbit:
    case ProjectileBehavior::ChickenAndEgg:
    case ProjectileBehavior::EggHoming:
    case ProjectileBehavior::ParallelMaze:
    case ProjectileBehavior::ParallelMazeReverse:
    case ProjectileBehavior::GridBlack:
    case ProjectileBehavior::GridWhite:
    case ProjectileBehavior::GravityOrbit:
    case ProjectileBehavior::GravityDrift:
    case ProjectileBehavior::CosmicDance:
    case ProjectileBehavior::DanseOrbit:
    case ProjectileBehavior::DanseDrift:
        update_ex_boss_middle_final_projectile(world.projectiles, index, behavior, world.enemies, player, stage,
                                               world.boss.attack, random, battlePrecision);
        break;
    case ProjectileBehavior::SpaceTimeLink:
        update_ex_boss_enemy_projectile(world.projectiles, index, battlePrecision);
        break;
    case ProjectileBehavior::Maelstrom:
    case ProjectileBehavior::SpaceTimeWeapon:
    case ProjectileBehavior::VerticalLineChild:
    case ProjectileBehavior::VerticalLineBurst:
    case ProjectileBehavior::HorizontalLineChild:
    case ProjectileBehavior::HorizontalLineBurst:
    case ProjectileBehavior::SpaceTimeSpiral:
        update_ex_boss_heavy_projectile(world.projectiles, index, behavior, player, stage, world.effects, random,
                                        battlePrecision, actions);
        break;
    case ProjectileBehavior::DialogueMarker:
    case ProjectileBehavior::SpaceTimeFragment:
        update_ex_boss_control_projectile(world.projectiles, index, behavior, player, random, battlePrecision,
                                          actions);
        break;
    case ProjectileBehavior::SatelliteAnchor:
    case ProjectileBehavior::SatelliteRing:
    case ProjectileBehavior::SatelliteSpoke:
    case ProjectileBehavior::SatelliteLoop:
    case ProjectileBehavior::SatelliteFollower:
    case ProjectileBehavior::SkylarkAnchor:
    case ProjectileBehavior::SkylarkWing:
    case ProjectileBehavior::SkylarkTrail:
    case ProjectileBehavior::White:
    case ProjectileBehavior::WhiteFragment:
    case ProjectileBehavior::Black:
    case ProjectileBehavior::BlackFragment:
    case ProjectileBehavior::Rainbow:
    case ProjectileBehavior::Future:
    case ProjectileBehavior::FutureOrbit:
    case ProjectileBehavior::FutureShard:
    case ProjectileBehavior::Past:
    case ProjectileBehavior::PastShard:
    case ProjectileBehavior::Present:
    case ProjectileBehavior::PresentShard:
    case ProjectileBehavior::SpaceTimeFinale:
    case ProjectileBehavior::SpaceTimeFinalShard:
        update_ex_boss_late_other_projectile(world.projectiles, index, behavior, player, stage, world.enemies,
                                             world.boss.attack, random, battlePrecision);
        break;
    case ProjectileBehavior::TanukiSlumber:
    case ProjectileBehavior::SlumberBurst:
    case ProjectileBehavior::MotherAndDaughter:
    case ProjectileBehavior::Flood:
    case ProjectileBehavior::FloodDrop:
    case ProjectileBehavior::CreationFirst:
    case ProjectileBehavior::CreationSecond:
    case ProjectileBehavior::CreationThird:
    case ProjectileBehavior::TimedShard:
    case ProjectileBehavior::LaneLeft:
    case ProjectileBehavior::LaneDown:
    case ProjectileBehavior::LaneRight:
    case ProjectileBehavior::LaneUp:
    case ProjectileBehavior::BirthdayEve:
    case ProjectileBehavior::TreeOfKnowledge:
    case ProjectileBehavior::KnowledgeTrail:
    case ProjectileBehavior::Lilith:
    case ProjectileBehavior::CreationBurst:
    case ProjectileBehavior::DefyingFate:
    case ProjectileBehavior::SaltAndLight:
    case ProjectileBehavior::SaltShard:
    case ProjectileBehavior::LightAnchor:
    case ProjectileBehavior::LightShard:
    case ProjectileBehavior::LightHoming:
    case ProjectileBehavior::BlackStar:
    case ProjectileBehavior::BlackStarRay:
    case ProjectileBehavior::BlackStarOrbit:
    case ProjectileBehavior::BlackStarShard:
    case ProjectileBehavior::LifeAndDeathShard:
    case ProjectileBehavior::LifeAndDeath:
    case ProjectileBehavior::DeathBurst:
    case ProjectileBehavior::MoreLight:
        update_omniverse_projectile(world.projectiles, index, behavior, world.enemies, world, random,
                                    battlePrecision, actions);
        break;
    case ProjectileBehavior::TanukiWave:
    case ProjectileBehavior::MudDrop:
    case ProjectileBehavior::MudBoat:
    case ProjectileBehavior::FallingFragment:
    case ProjectileBehavior::TanukiLink:
    case ProjectileBehavior::Stationary:
    case ProjectileBehavior::TanukiBurst:
    case ProjectileBehavior::TanukiAimed:
    case ProjectileBehavior::TanukiReverse:
        update_final_boss_projectile(world.projectiles, index, behavior, player, world.enemies, world.boss.attack,
                                     stage, random, battlePrecision);
        break;
    }
}
}
void updateProjectiles(BattleWorld& world, BattleActions& actions) {
    auto& pools = world.projectiles;
    for (std::uint32_t i = 0; i < pools.bullets.size(); ++i) {
        auto& bullet = pools.bullets[i];
        const auto state = bullet.state;
        const auto kind = bullet.kind;
        if (state == 1) {
            updateMotion(world, actions, bullet, i);
            ++bullet.age;
        } else if (state == 2 || state == 3) {
            const auto time = bullet.transitionTicks + 1u;
            bullet.transitionTicks = time;
            if (state == 2) {
                const auto boundary = kind == 22 ? 89u : (kind == 18 || kind == 26 || kind == 30 ? 29u : 9u);
                if (time == boundary) bullet.state = 1;
            } else if (time == (kind == 22 ? 90u : 10u))
                bullet.state = 0;
        }
    }

    updateBubbles(world);
}
}
