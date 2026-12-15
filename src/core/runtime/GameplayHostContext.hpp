// 旧连续探针局部Context的生产引用组装，关卡函数只由GameplayFrame执行。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/runtime/GameplayFrame.hpp"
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
    void render_gameplay() { platform.present_gameplay(); }

    using U = std::uint32_t;
    GameState* state;
    const std::array<std::uint32_t, 9>& bindings;
    std::array<std::uint32_t, 16>& counters;
    std::uint32_t& current_line;
    BattleInput& controls;
    DirectMotionState& motion;
    const std::vector<std::uint8_t>& samples;
    const std::uint32_t& cursor;
    Random& random;
    RandomPrecision precision;
    GameMath& math;
    GameHost& platform;
    GameplayHostServices death_services;
    GameplayHostServices& player_services;
    GameplayHostFirst services;
    GameplayHostTitleReturn title_return;
    GameplayHostLateTimeline ex_late_services;
    ExBossEarlyTimelineRuntimeServices<GameplayHostServices> ex_boss_services;
    ExBossMiddleTimelineRuntimeServices<GameplayHostServices> ex_middle_services;
    ExBossControlRuntimeServices ex_control_services;
    ExBossHeavyRuntimeServices<GameplayHostServices> ex_heavy_services;
    OmniverseWorldRuntimeServices<GameplayHostServices, GameplayHostLateTimeline> omni_services;
    GameplayHostEnemies enemy_services;
    OmniverseBehaviorContext omni_context;
    GameplayHostServices& title_resources;

    static constexpr bool replay_world = true, boss_world = true, resource_world = true, extended_world = true,
                          full_six_world = true, ex_world = true, omniverse_world = true, action_world = true,
                          dialogue_world = true, presentation_world = true;
    void move_player() {
        kaikeidou::move_player(motion, state->player, counters, bindings, controls, samples, cursor,
                               state->replay.mode != 0);
    }
    void present_fps() {}
    GameplayHostContext(GameState& refs, GameHost& api, DirectMotionState& direct,
                        const std::vector<std::uint8_t>& inputs)
        : state(&refs), bindings(refs.savedata.bindings), counters(refs.scene.logical_input),
          current_line(refs.dialogue.fields.line), controls(refs.input), motion(direct), samples(inputs),
          cursor(refs.replay.cursor), random(refs.random), precision(RandomPrecision::bits24), math(api.math),
          platform(api), death_services(refs, platform, math, precision, refs.scene),
          player_services(death_services), services(death_services), title_return(death_services),
          ex_late_services(death_services, title_return), ex_boss_services(death_services),
          ex_middle_services(death_services), ex_heavy_services(death_services),
          omni_services(death_services, ex_late_services), enemy_services(death_services),
          omni_context{
              refs.effects,  refs.runtime.effect_prefix, refs.shake, refs.player, refs.stage, refs.boss_stage,
              refs.resources},
          title_resources(death_services) {
        ex_boss_services.pixel = [this](U x, U y, U ink) { platform.draw_pixel(x, y, ink); };
        ex_middle_services.line = [this](U x1, U y1, U x2, U y2, U ink, U width) {
            platform.draw_line(x1, y1, x2, y2, ink, width);
        };
        ex_control_services.circle = [this](U x, U y, U r, U ink, U fill) {
            return platform.draw_circle(x, y, r, ink, fill);
        };
        ex_heavy_services.circle = ex_control_services.circle;
        ex_heavy_services.line = [this](U x1, U y1, U x2, U y2, U ink, U width) {
            return platform.draw_line(x1, y1, x2, y2, ink, width);
        };
        omni_services.line = ex_middle_services.line;
        omni_services.circle = [this](U x, U y, U r, U ink, U fill) {
            ex_control_services.draw_circle(x, y, r, ink, fill);
        };
    }
};
}
