#pragma once
#include "simulation/stages/extra/SpaceTime.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/Rules.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/dialogue/Animation.hpp"
#include "simulation/dialogue/Scenes.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::dialogue {
inline bool animate(DialogueState& state, StageState& context, unsigned precision) {
    using fp::bits;
    using fp::real;
    auto& f = state.fields;
    animatePortraits(f, precision);
    if (f.speaker == 3) {
        if ((f.players[0] != keep && real(f.left[0].x) < -200.0) ||
            (f.opponents[0] != keep && real(f.right[0].x) > 584.0)) {
            f.line = 0;
            context.advancePhase();
        }
        return false;
    }
    if (state.titleTicks) {
        if (static_cast<std::int32_t>(state.titleTicks) >= 240) {
            if (static_cast<std::int32_t>(state.titleOpacity) < 255) state.titleOpacity += 15;
        } else if (static_cast<std::int32_t>(state.titleTicks) <= 60)
            state.titleOpacity -= 5;
        --state.titleTicks;
    }
    if (context.running() && f.wait) {
        if (!--f.wait)
            ++f.line;
        else {
            if (f.leftOffset != bits(999.0) && real(f.leftOffset) < 100.0)
                f.leftOffset = sum(f.leftOffset, bits(5.0), precision);
            if (f.rightOffset != bits(999.0) && real(f.rightOffset) < 100.0) {
                f.rightOffset = sum(f.rightOffset, bits(5.0), precision);
                f.rightScale = difference(f.rightScale, bits(0.005), precision);
            }
            return false;
        }
    }
    return true;
}

inline void update(BattleActions& actions, BattleInput& input) {
    auto& world = actions.world;
    auto& state = world.dialogue;
    auto& parameters = world.stage;
    auto& projectiles = world.projectiles;
    auto& enemies = world.enemies;
    auto& allocation = world.boss.actor;
    const auto& player = world.player;
    constexpr auto precision = battleBits;
    using fp::bits;
    auto& f = state.fields;
    if (!f.line || !animate(state, parameters, precision)) return;
    const auto character = parameters.loadout.character;
    const auto& line = dialogue::line(f.mode, character, f.line, parameters.running());
    show(state, line);
    if (line.cue == Cue::Bubble) {
        const auto number = f.line;
        if (markBubbleContacts(projectiles, player, precision) != 0) {
            f.speaker = 3;
            f.line = 0;
        }
        if (number == 3) f.line = 2;
    }
    const auto spawn = [&](BossId kind, EnemyBehavior behavior) -> Enemy& {
        const auto slot = actions.spawnBoss(kind);
        auto& e = enemies.slot(slot);
        const auto pose = entrance(line.event);
        e.behavior = behavior;
        e.position = {bits(pose.x), bits(pose.y)};
        e.motion().target({bits(pose.targetX), bits(pose.targetY)});
        return e;
    };
    if (line.event == Event::Stage1) {
        spawn(BossId::Konoha, EnemyBehavior::Approach);
    } else if (line.event == Event::Stage2) {
        spawn(BossId::Naruko, EnemyBehavior::SecondBossEntrance).parameters.counters[0] = 0;
    } else if (line.event == Event::Stage4) {
        auto& e = spawn(BossId::Kasumi, EnemyBehavior::FourthBossEntrance);
        e.motion().easeBy({bits(160.0), bits(40.0)});
        allocation.opacity = 0;
    } else if (line.event == Event::Stage6) {
        spawn(BossId::Mikoto, EnemyBehavior::Approach);
    } else if (line.event == Event::Title && !line.music) {
        state.titleTicks = 400;
        state.titleOpacity = 0;
    }
    if (line.event == Event::Extra)
        spawn(BossId::Kanpukugu, EnemyBehavior::Approach);
    else if (line.event == Event::ExtraTrio)
        stages::extra::spaceTime::spawnTrio(actions);
    else if (line.event == Event::ExtraOrbs)
        stages::extra::spaceTime::spawnMarkers(world);
    else if (line.event == Event::ExtraRewards)
        stages::extra::spaceTime::dropRewards(actions);

    if (line.music && !f.elapsed) actions.output.playMusic(line.music);
    if (line.event == Event::Title && line.music) {
        state.titleTicks = 400;
        state.titleOpacity = 0;
    }
    if (parameters.running() && !f.wait) {
        if (input.record(BattleKey::Advance)) {
            ++f.line;
            f.elapsed = 0;
        } else
            ++f.elapsed;
    }
}
}
