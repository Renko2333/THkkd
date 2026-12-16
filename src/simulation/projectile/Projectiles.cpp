#include "simulation/stages/omniverse/LifeAndDeath.hpp"
#include "simulation/stages/extra/SpaceTime.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"

#include "simulation/stages/stage1/Stage1Shots.hpp"
#include "simulation/stages/stage2/Stage2Shots.hpp"
#include "simulation/stages/stage3/Stage3Shots.hpp"
#include "simulation/stages/stage4/Stage4Shots.hpp"
#include "simulation/stages/stage5/Stage5Shots.hpp"
#include "simulation/stages/stage6/Stage6Shots.hpp"

#include "simulation/stages/extra/ExtraShots.hpp"
#include "simulation/stages/extra/ExtraBeams.hpp"
#include "simulation/stages/extra/ExtraSatellites.hpp"

#include "simulation/stages/omniverse/ChallengeActors.hpp"

namespace kaikeidou {
namespace {
void checkField(Projectile& projectile) {
    const auto quadrant = static_cast<std::uint32_t>(projectile.behavior) & 3u;
    const auto x = fp::real(projectile.position.x);
    const auto y = fp::real(projectile.position.y);
    if ((quadrant < 2 ? x < -32. : x > 416.) || (quadrant % 2 == 0 ? y < -32. : y > 480.))
        projectile.phase = BulletPhase::Free;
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
    case ProjectileBehavior::ExtraOpening: stages::extra::shots::opening(world, index); break;
    case ProjectileBehavior::HighTide:
    case ProjectileBehavior::HighTideFragment:
    case ProjectileBehavior::LowTide:
    case ProjectileBehavior::SaltMill: stages::extra::shots::midboss(world, index, behavior); break;
    case ProjectileBehavior::ExtraStream:
    case ProjectileBehavior::ExtraArc:
    case ProjectileBehavior::ExtraSpiral:
    case ProjectileBehavior::ExtraSpawner: stages::extra::shots::secondHalf(world, index, behavior); break;
    case ProjectileBehavior::OrbitAnchor:
    case ProjectileBehavior::OrbitChild:
    case ProjectileBehavior::OrbitLink:
    case ProjectileBehavior::OrbitPivot: stages::extra::shots::openingNonspells(world, index, behavior); break;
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
        stages::extra::shots::giftsAndAscension(world, index, behavior);
        break;
    case ProjectileBehavior::AkashicRecord:
    case ProjectileBehavior::AkashicOrbit:
    case ProjectileBehavior::BroomStar:
    case ProjectileBehavior::Rewind:
    case ProjectileBehavior::RewindBurst:
    case ProjectileBehavior::RewindFragment: stages::extra::shots::memory(world, index, behavior); break;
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
    case ProjectileBehavior::DanseDrift: stages::extra::shots::physicsAndDance(world, index, behavior); break;
    case ProjectileBehavior::SpaceTimeLink: stages::extra::spaceTime::moveLink(bullet); break;
    case ProjectileBehavior::Maelstrom: stages::extra::shots::Beam{actions, index}.maelstrom(); break;
    case ProjectileBehavior::SpaceTimeWeapon: stages::extra::shots::Beam{actions, index}.spaceTimeWeapon(); break;
    case ProjectileBehavior::VerticalLineChild:
        stages::extra::shots::Beam{actions, index}.verticalLineChild();
        break;
    case ProjectileBehavior::VerticalLineBurst:
        stages::extra::shots::Beam{actions, index}.verticalLineBurst();
        break;
    case ProjectileBehavior::HorizontalLineChild:
        stages::extra::shots::Beam{actions, index}.horizontalLineChild();
        break;
    case ProjectileBehavior::HorizontalLineBurst:
        stages::extra::shots::Beam{actions, index}.horizontalLineBurst();
        break;
    case ProjectileBehavior::SpaceTimeSpiral: stages::extra::shots::Beam{actions, index}.spaceTimeSpiral(); break;
    case ProjectileBehavior::DialogueMarker: stages::extra::spaceTime::moveMarker(actions, bullet); break;
    case ProjectileBehavior::SpaceTimeFragment: stages::extra::spaceTime::moveFragment(world, bullet); break;
    case ProjectileBehavior::SatelliteAnchor:
        stages::extra::shots::Satellite{world, index}.satelliteAnchor();
        break;
    case ProjectileBehavior::SatelliteRing: stages::extra::shots::Satellite{world, index}.satelliteRing(); break;
    case ProjectileBehavior::SatelliteSpoke: stages::extra::shots::Satellite{world, index}.satelliteSpoke(); break;
    case ProjectileBehavior::SatelliteLoop: stages::extra::shots::Satellite{world, index}.satelliteLoop(); break;
    case ProjectileBehavior::SatelliteFollower:
        stages::extra::shots::Satellite{world, index}.satelliteFollower();
        break;
    case ProjectileBehavior::SkylarkAnchor: stages::extra::shots::Satellite{world, index}.skylarkAnchor(); break;
    case ProjectileBehavior::SkylarkWing: stages::extra::shots::Satellite{world, index}.skylarkWing(); break;
    case ProjectileBehavior::SkylarkTrail: stages::extra::shots::Satellite{world, index}.skylarkTrail(); break;
    case ProjectileBehavior::White: stages::extra::shots::Satellite{world, index}.white(); break;
    case ProjectileBehavior::WhiteFragment: stages::extra::shots::Satellite{world, index}.whiteFragment(); break;
    case ProjectileBehavior::Black: stages::extra::shots::Satellite{world, index}.black(); break;
    case ProjectileBehavior::BlackFragment: stages::extra::shots::Satellite{world, index}.blackFragment(); break;
    case ProjectileBehavior::Rainbow: stages::extra::shots::Satellite{world, index}.rainbow(); break;
    case ProjectileBehavior::Future: stages::extra::shots::Satellite{world, index}.future(); break;
    case ProjectileBehavior::FutureOrbit: stages::extra::shots::Satellite{world, index}.futureOrbit(); break;
    case ProjectileBehavior::FutureShard: stages::extra::shots::Satellite{world, index}.futureShard(); break;
    case ProjectileBehavior::Past: stages::extra::shots::Satellite{world, index}.past(); break;
    case ProjectileBehavior::PastShard: stages::extra::shots::Satellite{world, index}.pastShard(); break;
    case ProjectileBehavior::Present: stages::extra::shots::Satellite{world, index}.present(); break;
    case ProjectileBehavior::PresentShard: stages::extra::shots::Satellite{world, index}.presentShard(); break;
    case ProjectileBehavior::SpaceTimeFinale:
        stages::extra::shots::Satellite{world, index}.spaceTimeFinale();
        break;
    case ProjectileBehavior::SpaceTimeFinalShard:
        stages::extra::shots::Satellite{world, index}.spaceTimeFinalShard();
        break;
    case ProjectileBehavior::TanukiSlumber:
        stages::omniverse::ChallengeActors{actions, index}.shotTanukiSlumber();
        break;
    case ProjectileBehavior::SlumberBurst:
        stages::omniverse::ChallengeActors{actions, index}.shotSlumberBurst();
        break;
    case ProjectileBehavior::MotherAndDaughter:
        stages::omniverse::ChallengeActors{actions, index}.shotMotherAndDaughter();
        break;
    case ProjectileBehavior::Flood: stages::omniverse::ChallengeActors{actions, index}.shotFlood(); break;
    case ProjectileBehavior::FloodDrop: stages::omniverse::ChallengeActors{actions, index}.shotFloodDrop(); break;
    case ProjectileBehavior::CreationFirst:
    case ProjectileBehavior::CreationSecond:
    case ProjectileBehavior::CreationThird:
        stages::omniverse::ChallengeActors{actions, index}.creationTracks();
        break;
    case ProjectileBehavior::TimedShard: stages::omniverse::ChallengeActors{actions, index}.shotTimedShard(); break;
    case ProjectileBehavior::LaneLeft:
    case ProjectileBehavior::LaneDown:
    case ProjectileBehavior::LaneRight:
    case ProjectileBehavior::LaneUp: stages::omniverse::ChallengeActors{actions, index}.shotLane(); break;
    case ProjectileBehavior::BirthdayEve:
        stages::omniverse::ChallengeActors{actions, index}.shotBirthdayEve();
        break;
    case ProjectileBehavior::TreeOfKnowledge:
        stages::omniverse::ChallengeActors{actions, index}.shotTreeOfKnowledge();
        break;
    case ProjectileBehavior::KnowledgeTrail:
        stages::omniverse::ChallengeActors{actions, index}.shotKnowledgeTrail();
        break;
    case ProjectileBehavior::Lilith: stages::omniverse::ChallengeActors{actions, index}.shotLilith(); break;
    case ProjectileBehavior::CreationBurst:
        stages::omniverse::ChallengeActors{actions, index}.shotCreationBurst();
        break;
    case ProjectileBehavior::DefyingFate:
        stages::omniverse::ChallengeActors{actions, index}.shotDefyingFate();
        break;
    case ProjectileBehavior::SaltAndLight:
        stages::omniverse::ChallengeActors{actions, index}.shotSaltAndLight();
        break;
    case ProjectileBehavior::SaltShard: stages::omniverse::ChallengeActors{actions, index}.shotSaltShard(); break;
    case ProjectileBehavior::LightAnchor:
        stages::omniverse::ChallengeActors{actions, index}.shotLightAnchor();
        break;
    case ProjectileBehavior::LightShard: stages::omniverse::ChallengeActors{actions, index}.shotLightShard(); break;
    case ProjectileBehavior::LightHoming:
        stages::omniverse::ChallengeActors{actions, index}.shotLightHoming();
        break;
    case ProjectileBehavior::BlackStar: stages::omniverse::ChallengeActors{actions, index}.shotBlackStar(); break;
    case ProjectileBehavior::BlackStarRay:
        stages::omniverse::ChallengeActors{actions, index}.shotBlackStarRay();
        break;
    case ProjectileBehavior::BlackStarOrbit:
        stages::omniverse::ChallengeActors{actions, index}.shotBlackStarOrbit();
        break;
    case ProjectileBehavior::BlackStarShard:
        stages::omniverse::ChallengeActors{actions, index}.shotBlackStarShard();
        break;
    case ProjectileBehavior::LifeAndDeathShard: stages::omniverse::lifeAndDeath::moveShard(bullet); break;
    case ProjectileBehavior::LifeAndDeath: stages::omniverse::lifeAndDeath::emitRing(world, bullet); break;
    case ProjectileBehavior::DeathBurst: stages::omniverse::lifeAndDeath::moveBurst(world, bullet); break;
    case ProjectileBehavior::MoreLight: stages::omniverse::ChallengeActors{actions, index}.shotMoreLight(); break;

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
        switch (bullet.phase) {
        case BulletPhase::Free: break;
        case BulletPhase::Flying:
            updateMotion(world, actions, bullet, i);
            ++bullet.age;
            break;
        case BulletPhase::Appearing: {
            const auto kind = bullet.kind;
            const auto boundary =
                kind == BulletKind::Familiar
                    ? 89u
                    : (kind == BulletKind::LargeOrb || kind == BulletKind::GiantOrb || kind == BulletKind::HeavyOrb
                           ? 29u
                           : 9u);
            if (++bullet.transitionTicks == boundary) bullet.phase = BulletPhase::Flying;
            break;
        }
        case BulletPhase::Clearing:
            if (++bullet.transitionTicks == (bullet.kind == BulletKind::Familiar ? 90u : 10u))
                bullet.phase = BulletPhase::Free;
            break;
        }
    }

    updateBubbles(world);
}
}
