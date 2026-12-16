#include "simulation/stages/omniverse/LifeAndDeath.hpp"
#include "simulation/stages/stage6/MarineBenefit.hpp"
#include "simulation/stages/extra/SpaceTime.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"

#include "simulation/stages/stage1/Stage1Enemies.hpp"
#include "simulation/stages/stage2/Stage2Enemies.hpp"
#include "simulation/stages/stage3/Stage3Enemies.hpp"
#include "simulation/stages/stage4/Stage4Enemies.hpp"
#include "simulation/stages/stage5/Stage5Enemies.hpp"
#include "simulation/stages/stage6/Stage6Enemies.hpp"

#include "simulation/stages/extra/ExtraEnemies.hpp"

#include "simulation/stages/omniverse/ChallengeActors.hpp"

namespace kaikeidou {
namespace {
void approach(Enemy& enemy, std::uint64_t horizontal, std::uint64_t vertical) {
    const auto target = enemy.motion();
    easeInPlace(enemy.position.x, target.targetX, horizontal, battleBits);
    easeInPlace(enemy.position.y, target.targetY, vertical, battleBits);
}
void dampedApproach(Enemy& enemy) {
    auto path = enemy.motion();
    auto& divisor = path.divisorX;
    enemy.position.x = easeAllowZero(enemy.position.x, path.targetX, divisor, battleBits);
    enemy.position.y = easeAllowZero(enemy.position.y, path.targetY, divisor, battleBits);
    divisor = easeAllowZero(divisor, fp::bits(20.0), fp::bits(30.0), battleBits);
}
void animateEnemy(Enemy& enemy) {

    enemy.age = enemy.age + 1u;
    const auto kind_bits = enemy.kind;
    const auto kind = kind_bits >> 31 ? static_cast<std::int64_t>(kind_bits) - 0x100000000ll
                                      : static_cast<std::int64_t>(kind_bits);
    if (kind >= 10 && kind <= 99) return;
    const auto current = enemy.position.x, previous = enemy.previousX;
    const auto phase =
        binary_float::multiply(binary_float::integer(enemy.age), binary_float::binary64(fp::bits(.1)), battleBits);
    const auto animation = static_cast<std::int64_t>(std::floor(fp::real(binary_float::to_binary64(phase)))) % 2;
    if (!std::isnan(fp::real(current)) && !std::isnan(fp::real(previous)) &&
        fp::real(current) != fp::real(previous)) {
        enemy.facing = fp::real(previous) <= fp::real(current) ? 2u : 1u;
        enemy.sprite = static_cast<std::uint32_t>(animation) + 2u;
    } else {
        enemy.facing = 0;
        enemy.sprite = static_cast<std::uint32_t>(animation);
    }
    enemy.previousX = current;
}
}

void updateEnemies(BattleWorld& world, BattleActions& actions) {
    for (std::uint32_t slot = 0; slot < world.enemies.enemies.size(); ++slot) {
        auto& enemy = world.enemies.enemies[slot];
        if (enemy.active != 1) continue;
        switch (enemy.behavior) {
        case EnemyBehavior::Idle: break;
        case EnemyBehavior::OpeningCurve: stages::stage1::enemies::openingCurve(world, enemy); break;
        case EnemyBehavior::PausedFormation: stages::stage1::enemies::pausedFormation(world, enemy); break;
        case EnemyBehavior::VerticalSine: stages::stage1::enemies::verticalSine(world, enemy); break;
        case EnemyBehavior::WideVerticalSine: stages::stage1::enemies::wideVerticalSine(world, enemy); break;
        case EnemyBehavior::LateralOscillation: stages::stage1::enemies::lateralOscillation(enemy); break;
        case EnemyBehavior::HorizontalSine: stages::stage1::enemies::horizontalSine(world, enemy); break;
        case EnemyBehavior::CrossingShot: stages::stage1::enemies::crossingShot(world, enemy); break;
        case EnemyBehavior::ParabolaRight: stages::stage1::enemies::parabolaRight(world, enemy); break;
        case EnemyBehavior::ParabolaLeft: stages::stage1::enemies::parabolaLeft(world, enemy); break;
        case EnemyBehavior::VerticalReversal: stages::stage1::enemies::verticalReversal(world, enemy); break;
        case EnemyBehavior::CornerRight: stages::stage1::enemies::cornerRight(world, enemy); break;
        case EnemyBehavior::CornerLeft: stages::stage1::enemies::cornerLeft(world, enemy); break;
        case EnemyBehavior::FallingVolley: stages::stage1::enemies::fallingVolley(world, enemy); break;
        case EnemyBehavior::Approach: approach(enemy, fp::bits(20.0), fp::bits(20.0)); break;
        case EnemyBehavior::ApproachByAxis: {
            const auto path = enemy.motion();
            approach(enemy, path.divisorX, path.divisorY);
            break;
        }
        case EnemyBehavior::DampedApproach: dampedApproach(enemy); break;
        case EnemyBehavior::MidbossWander: stages::stage1::enemies::midbossWander(world, enemy); break;
        case EnemyBehavior::Gamble: stages::stage1::enemies::gamble(world, enemy); break;
        case EnemyBehavior::CrossingFormation:
        case EnemyBehavior::CenterVolley:
        case EnemyBehavior::DepartingFormation:
        case EnemyBehavior::StationaryGuard: stages::stage1::enemies::crossingWaves(world, enemy); break;
        case EnemyBehavior::MudBoat: stages::stage1::enemies::mudBoat(enemy); break;
        case EnemyBehavior::TanukiWar: stages::stage1::enemies::tanukiWar(world, enemy); break;
        case EnemyBehavior::SecondStageDescent:
        case EnemyBehavior::WideSway:
        case EnemyBehavior::RisingArc:
        case EnemyBehavior::SideArc:
        case EnemyBehavior::SecondStageGuard: stages::stage2::enemies::opening(world, enemy); break;
        case EnemyBehavior::MagneticWhirlpool: stages::stage2::enemies::midboss(world, enemy); break;
        case EnemyBehavior::AccelerateRight:
        case EnemyBehavior::AccelerateLeft:
        case EnemyBehavior::DownwardBurst:
        case EnemyBehavior::AimedEntrance:
        case EnemyBehavior::SpiralEntrance:
        case EnemyBehavior::FanEntrance: stages::stage2::enemies::secondHalf(world, enemy); break;
        case EnemyBehavior::SecondBossEntrance:
        case EnemyBehavior::Ammonite:
        case EnemyBehavior::WhirlpoolOrbit:
        case EnemyBehavior::BubbleRing:
        case EnemyBehavior::BubbleRingHard:
        case EnemyBehavior::BubbleRingLunatic:
        case EnemyBehavior::NarutoWhirlpool: {
            stages::stage2::enemies::boss(world, enemy, slot);
        } break;
        case EnemyBehavior::ThirdStageVolley:
        case EnemyBehavior::ColorVolley:
        case EnemyBehavior::CircularFormation:
        case EnemyBehavior::ThirdStageGuard: stages::stage3::enemies::openingEarly(world, enemy); break;
        case EnemyBehavior::RisingWave:
        case EnemyBehavior::DriftingWave:
        case EnemyBehavior::GroupDescent:
        case EnemyBehavior::ThirdStageSentinel: stages::stage3::enemies::openingLate(world, enemy); break;
        case EnemyBehavior::LadleRings:
        case EnemyBehavior::BottomlessLadle: stages::stage3::enemies::midboss(world, enemy); break;
        case EnemyBehavior::PausedFan:
        case EnemyBehavior::PausedStream: stages::stage3::enemies::secondHalf(world, enemy); break;
        case EnemyBehavior::SwallowEntrance:
        case EnemyBehavior::SwallowFirstNonspell:
        case EnemyBehavior::SwallowSecondNonspell:
        case EnemyBehavior::SwallowThirdNonspell: stages::stage3::enemies::earlyBoss(world, enemy); break;
        case EnemyBehavior::SwallowForecast: stages::stage3::enemies::finalBoss(world, enemy); break;
        case EnemyBehavior::FourthStageFormation:
        case EnemyBehavior::OrbitGuard:
        case EnemyBehavior::SineDescent:
        case EnemyBehavior::StraightDescent:
        case EnemyBehavior::DiagonalVolley:
        case EnemyBehavior::SideGuard:
        case EnemyBehavior::DownwardGuard:
        case EnemyBehavior::CenterGuard: stages::stage4::enemies::opening(world, enemy); break;
        case EnemyBehavior::FourthMidboss: stages::stage4::enemies::midboss(world, enemy); break;
        case EnemyBehavior::RotatingVolley:
        case EnemyBehavior::BurstCycle:
        case EnemyBehavior::DivingWave:
        case EnemyBehavior::SidePair: stages::stage4::enemies::secondHalf(world, enemy); break;
        case EnemyBehavior::FourthBossEntrance:
        case EnemyBehavior::MirageFirstNonspell:
        case EnemyBehavior::MirageSecondNonspell:
        case EnemyBehavior::MirageThirdNonspell: stages::stage4::enemies::earlyBoss(world, enemy); break;
        case EnemyBehavior::Mirage:
        case EnemyBehavior::Perspective: stages::stage4::enemies::finalBoss(world, enemy); break;
        case EnemyBehavior::VortexTrio:
        case EnemyBehavior::VortexPair:
        case EnemyBehavior::VortexDrift:
        case EnemyBehavior::VortexRing:
        case EnemyBehavior::VortexFan:
        case EnemyBehavior::VortexGuard: stages::stage5::enemies::opening(world, enemy); break;
        case EnemyBehavior::FollowVortex:
        case EnemyBehavior::Chorus: stages::stage5::enemies::midboss(world, enemy); break;
        case EnemyBehavior::VortexCross:
        case EnemyBehavior::VortexSpray:
        case EnemyBehavior::VortexSpiral: stages::stage5::enemies::secondHalf(world, enemy); break;
        case EnemyBehavior::SwingAroundCenter:
        case EnemyBehavior::StepAroundCenter:
        case EnemyBehavior::WaterDance: stages::stage5::enemies::earlyBoss(world, enemy); break;
        case EnemyBehavior::SeasonalDanceEasy:
        case EnemyBehavior::SeasonalDanceNormal:
        case EnemyBehavior::SeasonalDanceHard:
        case EnemyBehavior::SeasonalDanceLunatic:
        case EnemyBehavior::Cider: stages::stage5::enemies::finalBoss(world, enemy); break;
        case EnemyBehavior::SixthStageGuard:
        case EnemyBehavior::SixthStageCross:
        case EnemyBehavior::SixthStageDive:
        case EnemyBehavior::CurveLeft:
        case EnemyBehavior::CurveRight: stages::stage6::enemies::opening(world, enemy); break;
        case EnemyBehavior::RedAndPurple:
        case EnemyBehavior::BlueAndRed:
        case EnemyBehavior::GreenAndPurple: stages::stage6::enemies::midboss(world, enemy); break;
        case EnemyBehavior::AlternatingSpray:
        case EnemyBehavior::DoubleSpray:
        case EnemyBehavior::Birth:
        case EnemyBehavior::Evolution:
        case EnemyBehavior::TrenchVertical: stages::stage6::enemies::earlyBoss(world, enemy); break;
        case EnemyBehavior::TrenchHorizontal: stages::stage6::enemies::trenchHorizontal(world, enemy); break;
        case EnemyBehavior::MarineBenefitForward:
        case EnemyBehavior::MarineBenefitReverse: stages::stage6::marineBenefit::orbit(actions, enemy, slot); break;
        case EnemyBehavior::MarineBenefitEdge: stages::stage6::marineBenefit::descend(world, enemy); break;
        case EnemyBehavior::ExtraFormation:
        case EnemyBehavior::ExtraDescent:
        case EnemyBehavior::ExtraCurveLeft:
        case EnemyBehavior::ExtraCurveRight:
        case EnemyBehavior::ExtraOrbit:
        case EnemyBehavior::ExtraOrbitGuard:
        case EnemyBehavior::ExtraDrift: stages::extra::enemies::opening(actions, enemy, slot); break;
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
        case EnemyBehavior::ExtraTrajectory: stages::extra::enemies::secondHalf(world, enemy); break;
        case EnemyBehavior::ColdEquations: stages::extra::enemies::coldEquations(actions, enemy, slot); break;
        case EnemyBehavior::SpaceTime: stages::extra::spaceTime::fire(world, enemy); break;
        case EnemyBehavior::TanukiSlumber:
            stages::omniverse::ChallengeActors{actions, slot}.enemyTanukiSlumber();
            break;
        case EnemyBehavior::MotherAndDaughter:
            stages::omniverse::ChallengeActors{actions, slot}.enemyMotherAndDaughter();
            break;
        case EnemyBehavior::Flood: stages::omniverse::ChallengeActors{actions, slot}.enemyFlood(); break;
        case EnemyBehavior::DefyingFatePair:
            stages::omniverse::ChallengeActors{actions, slot}.enemyDefyingFatePair();
            break;
        case EnemyBehavior::DefyingFateFan:
            stages::omniverse::ChallengeActors{actions, slot}.enemyDefyingFateFan();
            break;
        case EnemyBehavior::LifeAndDeath:
            stages::omniverse::lifeAndDeath::fire(world, enemy);
            break;
        case EnemyBehavior::RevolvingEmitter:
            stages::omniverse::lifeAndDeath::moveEmitter(enemy);
            break;
        case EnemyBehavior::LightRing:
        case EnemyBehavior::LightOffsetRing:
        case EnemyBehavior::LightRandomRing:
        case EnemyBehavior::LightStream:
        case EnemyBehavior::LightPairs: stages::omniverse::ChallengeActors{actions, slot}.lightEmitters(); break;
        }
        animateEnemy(enemy);
    }
}
}
