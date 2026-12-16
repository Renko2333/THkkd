#include "simulation/math/PreciseMath.hpp"
#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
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
#include "simulation/stages/omniverse/OmniverseProjectiles.hpp"

#include "simulation/stages/stage1/Stage1Shots.hpp"
#include "simulation/stages/stage2/Stage2Shots.hpp"
#include "simulation/stages/stage3/Stage3Shots.hpp"
#include "simulation/stages/stage4/Stage4Shots.hpp"
#include "simulation/stages/stage5/Stage5Shots.hpp"
#include "simulation/stages/stage6/Stage6Shots.hpp"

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
    case ProjectileBehavior::GambleRelease: stages::stage1::shots::gamble(world, bullet, behavior); break;
    case ProjectileBehavior::CurvingShot:
    case ProjectileBehavior::SineShot: stages::stage1::shots::curvingShots(bullet, behavior); break;
    case ProjectileBehavior::WhirlpoolVertical:
    case ProjectileBehavior::WhirlpoolHorizontal:
    case ProjectileBehavior::MagneticWhirlpool: stages::stage2::shots::midboss(world, index, behavior); break;
    case ProjectileBehavior::AimedTurn:
    case ProjectileBehavior::SpiralTurn:
    case ProjectileBehavior::WideTurn: stages::stage2::shots::secondHalf(world, index, behavior); break;
    case ProjectileBehavior::Ammonite:
    case ProjectileBehavior::SpiralPulse:
    case ProjectileBehavior::WhirlpoolX:
    case ProjectileBehavior::WhirlpoolY:
    case ProjectileBehavior::BubbleSeed:
    case ProjectileBehavior::BubbleOrbit:
    case ProjectileBehavior::BubbleBurst:
    case ProjectileBehavior::NarutoWhirlpool: stages::stage2::shots::boss(world, index, behavior); break;
    case ProjectileBehavior::LadleRing:
    case ProjectileBehavior::LadleFork:
    case ProjectileBehavior::LadleSpray:
    case ProjectileBehavior::LadleWait:
    case ProjectileBehavior::LadleRelease: stages::stage3::shots::midboss(world, index, behavior); break;
    case ProjectileBehavior::SwallowFirstFan:
    case ProjectileBehavior::SwallowSecondFan:
    case ProjectileBehavior::SwallowThirdFan: stages::stage3::shots::earlyBoss(world, index, behavior); break;
    case ProjectileBehavior::SwallowForecast:
    case ProjectileBehavior::ShortTrail:
    case ProjectileBehavior::LongTrail:
    case ProjectileBehavior::Storm:
    case ProjectileBehavior::Biwa:
    case ProjectileBehavior::RandomBend: stages::stage3::shots::finalBoss(world, index, behavior); break;
    case ProjectileBehavior::FourthStageWave: stages::stage4::shots::opening(world, index); break;
    case ProjectileBehavior::ColorGate: stages::stage4::shots::midboss(world, index); break;
    case ProjectileBehavior::MirageVolley:
    case ProjectileBehavior::MirageSeed:
    case ProjectileBehavior::MirageImage: stages::stage4::shots::earlyBoss(world, index, behavior); break;
    case ProjectileBehavior::SensoryEmitter:
    case ProjectileBehavior::SensorySpiral:
    case ProjectileBehavior::DreamSeal:
    case ProjectileBehavior::DreamShot:
    case ProjectileBehavior::DreamSealHard:
    case ProjectileBehavior::DreamShotHard:
    case ProjectileBehavior::AstralProjection:
    case ProjectileBehavior::PhantomMirror: stages::stage4::shots::finalBoss(world, index, behavior); break;
    case ProjectileBehavior::VortexTrio:
    case ProjectileBehavior::VortexPair:
    case ProjectileBehavior::VortexWave: stages::stage5::shots::opening(world, index, behavior); break;
    case ProjectileBehavior::ChorusSpray:
    case ProjectileBehavior::ChorusRing: stages::stage5::shots::midboss(world, index, behavior); break;
    case ProjectileBehavior::AimArrow:
    case ProjectileBehavior::AimRing:
    case ProjectileBehavior::WaterDanceHorizontal:
    case ProjectileBehavior::WaterDanceStream:
    case ProjectileBehavior::WaterDanceVertical: stages::stage5::shots::earlyBoss(world, index, behavior); break;
    case ProjectileBehavior::SeasonalWave:
    case ProjectileBehavior::SeasonalDelay:
    case ProjectileBehavior::RisingRain: stages::stage5::shots::finalBoss(world, index, behavior); break;
    case ProjectileBehavior::SixthStageGuard: stages::stage6::shots::opening(world, index); break;
    case ProjectileBehavior::SirenFall:
    case ProjectileBehavior::SirenLine:
    case ProjectileBehavior::SirenOrbit: stages::stage6::shots::midboss(world, index, behavior); break;
    case ProjectileBehavior::BirthArc:
    case ProjectileBehavior::Ribbon:
    case ProjectileBehavior::Spiral:
    case ProjectileBehavior::DelayRamp:
    case ProjectileBehavior::OceanArc:
    case ProjectileBehavior::OceanHoming:
    case ProjectileBehavior::BirthTarget: stages::stage6::shots::earlyBoss(world, index, behavior); break;
    case ProjectileBehavior::TrenchStream:
    case ProjectileBehavior::Animal:
    case ProjectileBehavior::Mineral:
    case ProjectileBehavior::PlantSeed:
    case ProjectileBehavior::PlantLeaf: stages::stage6::shots::finalBoss(world, index, behavior); break;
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
    case ProjectileBehavior::TanukiReverse: stages::stage1::shots::tanukiShots(world, index, behavior); break;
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
