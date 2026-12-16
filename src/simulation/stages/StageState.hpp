#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/stages/AttackPhase.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class StagePart : std::uint32_t { FirstHalf, Midboss, SecondHalf, Boss };

enum class BattleStatus : std::uint32_t {
    Playing,
    Paused,
    Defeated,
    PracticeDefeated,
    PracticeCleared,
    ChallengeDefeated,
    ChallengeCleared
};

struct StageState {
    std::uint32_t index = 0, part = 0, subphase = 0, frame = 0;
    Loadout loadout;
    std::uint32_t difficulty = 0, practice = 0;
    BattleStatus status = BattleStatus::Playing;
    std::uint8_t flash = 0;
    std::uint32_t bossHpMultiplier = 0;
    std::array<std::uint32_t, 40> integers{};
    std::array<std::uint64_t, 30> reals{};

    constexpr bool challenge(Challenge id) const { return index == 7 && part == static_cast<std::uint32_t>(id); }
    constexpr bool marineBenefit() const {
        return index == 5 && section() == StagePart::Boss && phase<Stage6Attack>() == Stage6Attack::MarineBenefit;
    }
    constexpr bool requiresBubble() const {
        if (index == 4) return section() == StagePart::Boss;
        if (index == 5)
            return (section() == StagePart::Midboss && phase<Stage6Midboss>() == Stage6Midboss::SilentSiren) ||
                   marineBenefit();
        if (index == 6 && section() == StagePart::Boss)
            return phase<ExtraAttack>() == ExtraAttack::Physics || phase<ExtraAttack>() == ExtraAttack::Dance;
        return challenge(Challenge::Origin) && phase<ChallengePhase>() == ChallengePhase::Attack &&
               loadout.character != 2;
    }
    constexpr bool running() const { return status == BattleStatus::Playing; }
    constexpr bool paused() const { return status == BattleStatus::Paused; }
    constexpr bool defeated() const {
        return status == BattleStatus::Defeated || status == BattleStatus::PracticeDefeated ||
               status == BattleStatus::ChallengeDefeated;
    }
    constexpr StagePart section() const { return static_cast<StagePart>(part); }
    template <class Phase> constexpr Phase phase() const { return static_cast<Phase>(subphase); }
    template <class Phase> void enter(Phase target, std::uint32_t initialFrame = 0) {
        subphase = static_cast<std::uint32_t>(target);
        frame = initialFrame;
    }
    void advancePhase() {
        ++subphase;
        frame = 0;
    }
    void advancePart() {
        ++part;
        subphase = 0;
        frame = 0;
    }
    void advanceStage() {
        ++index;
        part = subphase = frame = 0;
    }
};
}
