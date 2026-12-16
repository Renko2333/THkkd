#pragma once
#include "game/input/Bindings.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/BattleStep.hpp"
#include "GameState.hpp"
#include "game/input/DirectMovement.hpp"
#include "core/runtime/GameplayHostServices.hpp"
#include "core/stages/ExBossEarlyTimelineRuntimeServices.hpp"
#include "core/stages/ExBossMiddleTimelineRuntimeServices.hpp"
#include "core/stages/ExBossControlRuntimeServices.hpp"
#include "core/stages/ExBossHeavyRuntimeServices.hpp"
#include "core/stages/OmniverseWorldRuntimeServices.hpp"
#include <functional>
namespace kaikeidou {
struct GameplayHostContext {
    using U = std::uint32_t;
    GameState& game;
    DirectMotionState& motion;
    const std::vector<std::uint8_t>& samples;
    GameHost& platform;
    GameplayHostServices encounters;
    GameplayHostServices& player;
    GameplayHostFirst stage;
    GameplayHostTitleReturn title_return;
    GameplayHostLateTimeline extraClosing;
    ExBossEarlyTimelineRuntimeServices<GameplayHostServices> extraOpening;
    ExBossMiddleTimelineRuntimeServices<GameplayHostServices> extraMiddle;
    ExBossControlRuntimeServices extraControl;
    ExBossHeavyRuntimeServices<GameplayHostServices> extraPatterns;
    OmniverseWorldRuntimeServices<GameplayHostServices, GameplayHostLateTimeline> omniverse;
    GameplayHostEnemies damage;
    OmniverseBehaviorContext challenge;
    GameplayHostServices& stageTitle;

    void movePlayer() {
        move_player(motion, game.player, game.scene.logical_input, logicalBindings, game.input, samples,
                    game.replay.cursor, game.replay.mode != 0);
    }
    void present() { platform.present_gameplay(); }
    void advanceMusic() { update_music_presentation(game.music, battleBits); }
    GameplayHostContext(GameState& refs, GameHost& api, DirectMotionState& direct,
                        const std::vector<std::uint8_t>& inputs)
        : game(refs), motion(direct), samples(inputs), platform(api),
          encounters(refs, platform, battlePrecision, refs.scene), player(encounters), stage(encounters),
          title_return(encounters), extraClosing(encounters, title_return), extraOpening(encounters),
          extraMiddle(encounters), extraPatterns(encounters), omniverse(encounters, extraClosing),
          damage(encounters),
          challenge{refs.effects,  refs.runtime.effect_prefix, refs.shake, refs.player, refs.stage, refs.boss_stage,
                    refs.resources},
          stageTitle(encounters) {
        extraOpening.pixel = [this](U x, U y, U ink) { platform.draw_pixel(x, y, ink); };
        extraMiddle.line = [this](U x1, U y1, U x2, U y2, U ink, U width) {
            platform.draw_line(x1, y1, x2, y2, ink, width);
        };
        extraControl.circle = [this](U x, U y, U r, U ink, U fill) {
            return platform.draw_circle(x, y, r, ink, fill);
        };
        extraPatterns.circle = extraControl.circle;
        extraPatterns.line = [this](U x1, U y1, U x2, U y2, U ink, U width) {
            return platform.draw_line(x1, y1, x2, y2, ink, width);
        };
        omniverse.line = extraMiddle.line;
        omniverse.circle = [this](U x, U y, U r, U ink, U fill) { extraControl.draw_circle(x, y, r, ink, fill); };
    }
};
}
