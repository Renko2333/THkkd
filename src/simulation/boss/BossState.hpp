#pragma once
#include <array>
#include <cstdint>
namespace kaikeidou {
struct BossActor {
    std::uint32_t kind = UINT32_MAX;
    std::uint32_t active = 0, showMarker = 0, opacity = 0;
};

enum class AttackKind : std::uint32_t { Inactive, Nonspell, Spell };

struct BossAttack {
    AttackKind kind = AttackKind::Inactive;
    std::uint32_t enemyIndex = 0;
    std::uint32_t playerHit = 0, usedBomb = 0;
    std::uint32_t remainingSpells = 0, spell = 0, result = 0, resultTicks = 0;
    std::uint32_t bonus = 0, bonusLoss = 0, ringPhase = 0;

    bool active() const { return kind != AttackKind::Inactive; }
    bool casting() const { return kind == AttackKind::Spell; }
};

struct BossClock {
    std::uint32_t immunity = 0, secondsRemaining = 0, duration = 0, graceSeconds = 0;
    std::uint32_t frameInSecond = 0;
};

struct SpellPanel {
    std::uint64_t textX = 0, textY = 0, portraitX = 0, portraitOpacity = 0;
};
struct BossEntrance {
    std::uint64_t size = 0, angle = 0, pulse = 0, speed = 0, damping = 0;
};
struct SpellRing {
    std::uint64_t x = 0, y = 0, scale = 0, decay = 0;
};

struct BossAnimation {
    std::uint32_t portraitVisible = 0;
    std::array<char, 32> name{};
    SpellPanel panel;
    std::uint32_t entryState = 0, entryTimer = 0;
    BossEntrance entrance;
    SpellRing ring;
};

struct BossState {
    BossActor actor;
    BossAttack attack;
    BossClock clock;
    BossAnimation animation;
};
}
