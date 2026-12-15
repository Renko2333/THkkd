#include "game/session/Runtime.hpp"
#include "game/menu/Settings.hpp"

namespace kaikeidou {
void GameSession::sample_input() {
    auto& counters = world_.scene.logical_input;
    auto& keyboard = world_.scene.keyboard_counts;
    const auto& input = host_.direct_motion.buf;
    for (unsigned i = 0; i < counters.size(); ++i)
        counters[i] = (input.pad_state & (1u << i)) ? counters[i] + 1 : 0;
    for (unsigned i = 0; i < world_.savedata.bindings.size(); ++i) {
        auto key = RuntimeSettings::keys[i];
        auto& held = keyboard[key];
        held = input.keys[key] ? held + 1 : 0;
        auto& count = counters[world_.savedata.bindings[i]];
        count = std::max(count, held);
    }
}

void GameSession::play_effects() {
    if (host_.silent) return;
    const auto& flags = world_.projectiles.sound_triggers;
    for (unsigned i = 0; i < flags.size(); ++i) {
        if (flags[i] != 1) continue;
        auto handle = world_.assets.sounds[i];
        if (host_.invoke({MenuSceneApi::check_sound, {handle}, {}, {}}).eax) host_.stop_sound(handle);
        host_.play_sound(handle, 1, 1);
    }
}

bool GameSession::simulate() {
    auto& w = world_;
    auto& context = runtime_->gameplay;
    context.timeline.frame = w.patterns.game_frame;
    context.timeline.part = w.lifecycle.part;
    context.timeline.subphase = w.lifecycle.subphase;
    context.timeline.difficulty = w.lifecycle.difficulty;
    execute_gameplay_frame(context);
    w.patterns.game_frame = context.timeline.frame;
    w.lifecycle.part = context.timeline.part;
    w.lifecycle.subphase = context.timeline.subphase;
    synchronize();
    if (!playing())
        w.replay.allocations.front().bytes[w.replay.cursor] = static_cast<std::uint8_t>(w.fire.replay_buttons);
    ++w.replay.cursor;
    ++w.patterns.game_frame;
    synchronize();
    if (w.lifecycle.scene && training() && state() == SessionState::Defeated) {
        w.lifecycle.scene_phase = 1;
        w.lifecycle.scene_selection = w.lifecycle.scene == 5 ? 0 : 1;
        w.menu.timer = 0;
        synchronize();
        draw_pause();
    }
    return after_frame();
}

void GameSession::run_ending() {
    auto refs = world_.references();
    EndingCreditsRuntime sequence(runtime_->memory, refs, world_.scene.title, host_, true, 24);
    if (world_.menu.outer_scene == 101) sequence.ending();
    else sequence.credits();
    synchronize();
}

bool GameSession::step() {
    if (!host_.skip_pixels) host_.render_queue.begin_frame();
    sample_input();
    world_.projectiles.sound_triggers.fill(0);
    synchronize();
    if (world_.menu.outer_scene == 100) {
        if (world_.lifecycle.scene) {
            if (!update_pause()) return false;
        } else {
            const bool pause = world_.scene.logical_input[world_.savedata.bindings[7]] == 1;
            if (pause || (playing() && complete())) enter_pause(!pause);
            else if (!simulate()) return false;
        }
    } else run_ending();
    play_effects();
    if (!host_.skip_pixels) {
        draw_menu_scene_footer(534, 2, true, true, [this](const MenuSceneRequest& request) {
            return host_.invoke(request);
        });
    }
    throttle_menu_frame(world_.scene.timing, 24, host_);
    host_.finish_frame();
    return true;
}
}
