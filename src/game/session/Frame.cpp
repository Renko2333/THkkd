#include "simulation/BattleStep.hpp"
#include "game/input/Bindings.hpp"
#include "game/session/Runtime.hpp"
#include "game/menu/Settings.hpp"
#include "presentation/render/Footer.hpp"

namespace kaikeidou {
void GameSession::sample_input() {
    auto& counters = world_.scene.logical_input;
    auto& keyboard = world_.scene.keyboard_counts;
    const auto& input = host_.direct_motion.buf;
    for (unsigned i = 0; i < counters.size(); ++i)
        counters[i] = (input.pad_state & (1u << i)) ? counters[i] + 1 : 0;
    for (unsigned i = 0; i < logicalBindings.size(); ++i) {
        auto key = RuntimeSettings::keys[i];
        auto& held = keyboard[key];
        held = input.keys[key] ? held + 1 : 0;
        auto& count = counters[logicalBindings[i]];
        count = std::max(count, held);
    }
}

void GameSession::play_effects() {
    if (host_.silent) return;
    const auto& flags = world_.projectiles.sound_triggers;
    for (unsigned i = 0; i < flags.size(); ++i) {
        if (flags[i] != 1) continue;
        auto handle = world_.assets.sounds[i];
        if (host_.sound_playing(handle)) host_.stop_sound(handle);
        host_.play_sound(handle, 1, 1);
    }
}

bool GameSession::simulate() {
    auto& w = world_;
    const auto& options = w.savedata.options;
    stepBattle(w, runtime_->events, {options.matchless, options.backgrounds});
    if (!playing()) tape_.inputs[w.replay.cursor] = static_cast<std::uint8_t>(w.input.recorded);
    ++w.replay.cursor;
    ++w.stage.frame;
    if (w.stage.scene && training() && state() == SessionState::Defeated) {
        w.stage.scene_phase = 1;
        w.stage.scene_selection = w.stage.scene == 5 ? 0 : 1;
        w.menu.timer = 0;
        draw_pause();
    }
    return after_frame();
}

bool GameSession::step() {
    if (!host_.skip_pixels) host_.render_queue.begin_frame();
    sample_input();
    world_.projectiles.sound_triggers.fill(0);
    if (world_.menu.outer_scene == 100) {
        if (world_.stage.scene) {
            if (!update_pause()) return false;
        } else {
            const bool pause = world_.scene.logical_input[logicalBindings[7]] == 1;
            if (pause || (playing() && complete()))
                enter_pause(!pause);
            else if (!simulate())
                return false;
        }
    } else
        run_ending();
    play_effects();
    if (!host_.skip_pixels) drawAttribution(host_.render_queue);
    host_.finish_frame();
    return true;
}
}
