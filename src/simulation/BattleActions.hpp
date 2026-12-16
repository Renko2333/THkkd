#pragma once
#include "simulation/background/Video.hpp"
#include "simulation/boss/SpellCard.hpp"
#include <cstdint>

namespace kaikeidou {
struct BattleWorld;

struct BattleEvents {
    using U = std::uint32_t;
    virtual ~BattleEvents() = default;
    virtual void movePlayer() = 0;
    virtual void present() = 0;
    virtual void advanceMusic() = 0;
    virtual void startTitle() = 0;
    virtual void playMovie(MovieSlot slot, bool restart) = 0;
    virtual void pauseMovie(MovieSlot slot) = 0;
    virtual void closeMovie(MovieSlot slot) = 0;
    virtual void setViewport(const std::array<U, 16>& matrix) = 0;
    virtual void playMusic(U track, U mode) = 0;
    virtual void stopMusic() = 0;
    virtual void pauseBackground() = 0;
    virtual void controlMovies(bool restart) = 0;
    virtual void changeStage() = 0;
    virtual void announceSpell(SpellCard spell) = 0;
    virtual void recordSpell(bool timeout, bool captured) = 0;
    virtual void stageCleared() = 0;
    virtual void beginEnding(U character, bool continued) = 0;
    virtual void returnToTitle() = 0;
    virtual void drawPixel(U x, U y, U color) = 0;
    virtual void drawLine(U x1, U y1, U x2, U y2, U color, U width) = 0;
    virtual void drawCircle(U x, U y, U radius, U color, U fill) = 0;
};

struct BattleActions {
    using U = std::uint32_t;
    BattleWorld& world;
    BattleEvents& output;
    void damage(U slot, U amount);
    void defeatEnemy(U slot);
    void advancePhase(U mode);
    std::int32_t spawnBoss(U kind);
    void beginAttack(U seconds, U hp, SpellCard spell = {});
    void beginBossEffect();
    void retireBoss(U mode);
    void startDialogue(U mode);
    void clearProjectiles(std::int32_t mode);
    void awardStageClear();
    void dropItems();
    void effect(U kind, U ink, std::uint64_t x, std::uint64_t y);
    void resetOptions(U first, U last);
    void resetSpeed(std::uint64_t scale);
};
}
