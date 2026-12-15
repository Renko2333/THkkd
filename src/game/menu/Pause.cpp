#include "game/session/Runtime.hpp"
#include "core/shared/BackgroundMoviePause.hpp"

namespace kaikeidou {
namespace {
enum class Choice { Resume, Continue, Title, Retry };

struct PauseOptions {
    std::string_view heading;
    std::array<Choice, 3> choices;
    unsigned count;
};

constexpr PauseOptions paused{"暂停", {Choice::Resume, Choice::Title, Choice::Retry}, 3};
constexpr PauseOptions game_over{"满身疮痍", {Choice::Continue, Choice::Title, Choice::Retry}, 3};
constexpr PauseOptions failed{"满身疮痍", {Choice::Title, Choice::Retry}, 2};
constexpr PauseOptions cleared{"练习结束", {Choice::Title, Choice::Retry}, 2};
constexpr PauseOptions challenge_over{"满身疮痍", {Choice::Retry, Choice::Title}, 2};
constexpr PauseOptions challenge_clear{"结束", {Choice::Retry, Choice::Title}, 2};

const PauseOptions& options(unsigned scene) {
    switch (scene) {
    case 1: return paused;
    case 2: return game_over;
    case 3: return failed;
    case 4: return cleared;
    case 5: return challenge_over;
    default: return challenge_clear;
    }
}

std::string_view label(Choice choice, unsigned scene) {
    switch (choice) {
    case Choice::Resume: return "解除暂停";
    case Choice::Continue: return "继续挑战";
    case Choice::Title: return "回到标题";
    case Choice::Retry: return scene >= 5 ? "再挑战" : "从头开始";
    }
    return {};
}
}

bool GameSession::can_retry() const {
    return state() == SessionState::Paused || (training() && state() == SessionState::Defeated);
}

void GameSession::request_retry() {
    if (can_retry()) restart_requested_ = true;
}

void GameSession::enter_pause(bool finished) {
    auto& life = world_.lifecycle;
    life.scene = 1;
    life.scene_phase = 0;
    life.scene_selection = playing();
    world_.pause.eof_flags = finished;
    synchronize();
    pause_stage_background(world_.resources, static_cast<StageBackgroundServices&>(host_));
    host_.music.pause();
    host_.present_gameplay();
}

void GameSession::draw_pause() {
    if (host_.skip_pixels) return;
    const auto& life = world_.lifecycle;
    auto& q = host_.render_queue;
    if (life.scene != 1) {
        q.set_blend(3, life.scene_phase ? 180 : int(world_.menu.timer * 2));
        q.draw_box(0, 0, 640, 480, life.scene == 4 ? 0xff00ff : 0x00ffff);
        q.set_blend(0, 255);
        if (!life.scene_phase) return;
    }
    const auto& page = options(life.scene);
    auto text = [&](int x, int y, std::string_view value, unsigned color) {
        q.draw_string(x, y, value.data(), value.size(), color, world_.assets.fonts[15], 0, 0, true);
    };
    text(50, 260, page.heading, 0xffffff);
    for (unsigned i = 0; i < page.count; ++i) {
        if (world_.pause.eof_flags && page.choices[i] == Choice::Resume) continue;
        const auto value = training() && page.choices[i] == Choice::Retry ? "重新开始" : label(page.choices[i], life.scene);
        text(100, 300 + int(i * 40), value, i == life.scene_selection ? 0xffff8c : 0x828282);
    }
}

void GameSession::count_attempt() {
    if (host_.isolated || world_.lifecycle.boss_state != 2) return;
    const auto& run = tape_.run;
    const unsigned pilot = run.character * 3 + run.weapon;
    const auto spell = world_.boss_phase.spell_index;
    if (run.mode == GameMode::Omniverse)
        ++world_.savedata.extra_spells[(pilot * 40 + spell - 153) * 2];
    else
        ++world_.savedata.spells[(pilot * 160 + spell) * 2];
}

bool GameSession::retry() {
    count_attempt();
    if (playing() || training()) return restore_start(true);
    captured_ = 0;
    if (!init(tape_.run.stage)) return false;
    host_.reset_music_clock();
    return snapshot();
}

bool GameSession::continue_game() {
    const auto stage = world_.lifecycle.stage;
    auto refs = world_.references();
    game_start_entry_detail::initialize(refs, runtime_->memory, 1, true, 24, host_.math, host_);
    world_.scene.title.save_disabled = 1;
    auto& player = world_.player;
    player.word(0x24, player.word(0x24) + 1);
    player.word(8, stage ? 400 : 200);
    player.word(0x14, stage == 6 ? 2 : 4);
    player.word(0x18, stage == 6 ? 2 : 4);
    captured_ = 0;
    host_.direct_motion.reset_recording();
    host_.reset_motion();
    synchronize();
    return true;
}

bool GameSession::update_pause() {
    auto& w = world_;
    auto& life = w.lifecycle;
    auto& phase = life.scene_phase;
    auto& cursor = life.scene_selection;
    auto& timer = w.menu.timer;
    const bool pausing = life.scene == 1;
    const auto& page = options(life.scene);
    const bool instant = training() && (pausing || state() == SessionState::Defeated);
    if (!pausing && !phase && !instant) {
        if (!timer) pause_stage_background(w.resources, static_cast<StageBackgroundServices&>(host_));
        host_.present_gameplay();
        draw_pause();
        if (++timer == 90) {
            phase = 1;
            timer = 0;
            if (life.scene == 2 && !host_.isolated) {
                const auto& s = tape_.run;
                w.savedata.scores[(s.difficulty * 3 + s.character) * 3 + s.weapon] = w.player.word(0x10);
                store_scores_and_settings(w.savedata, host_);
            }
        }
        synchronize();
        return true;
    }
    const auto pressed = [&](unsigned action) {
        return w.scene.logical_input[w.savedata.bindings[action]] == 1;
    };
    const bool waiting = pausing ? phase != 0 : phase > 1;
    bool commit = false;
    if (restart_requested_) {
        restart_requested_ = false;
        cursor = unsigned(std::find(page.choices.begin(), page.choices.end(), Choice::Retry) - page.choices.begin());
        phase = pausing ? 2 : 3;
        timer = 1;
        commit = instant;
    } else if (waiting) {
        commit = ++timer == 20;
    } else {
        const unsigned first = world_.pause.eof_flags ? 1u : 0u;
        if (pressed(2)) {
            cursor = cursor == first ? page.count - 1 : cursor - 1;
            w.projectiles.sound_triggers[2] = 1;
        }
        if (pressed(3)) {
            cursor = cursor + 1 == page.count ? first : cursor + 1;
            w.projectiles.sound_triggers[2] = 1;
        }
        if (pausing && !first && (pressed(7) || (pressed(4) && page.choices[cursor] == Choice::Resume))) {
            control_stage_movies(0, w.resources, static_cast<GameStartEntryServices&>(host_));
            host_.music.resume();
            life.scene = 0;
        } else if (pressed(4)) {
            const auto choice = page.choices[cursor];
            if (choice == Choice::Continue) {
                if (!continue_game()) return false;
            } else {
                phase = choice == Choice::Title ? (pausing ? 1 : 2) : (pausing ? 2 : 3);
                timer = 0;
                commit = instant && choice == Choice::Retry;
            }
        }
    }
    synchronize();
    if (commit) {
        if (page.choices[cursor] == Choice::Title) {
            count_attempt();
            open_title(true);
            return true;
        }
        if (!retry()) return false;
    }
    host_.present_gameplay();
    if (life.scene) draw_pause();
    return true;
}
}
