#include "simulation/effects/Sound.hpp"
#include "game/input/Bindings.hpp"
#include "game/session/Runtime.hpp"

namespace kaikeidou {
namespace {
enum class Choice { Resume, Continue, Title, Retry };

struct PauseOptions {
    std::string_view heading;
    std::array<Choice, 3> choices;
    unsigned count;

    unsigned retryIndex() const {
        return unsigned(std::find(choices.begin(), choices.begin() + count, Choice::Retry) - choices.begin());
    }
};

constexpr PauseOptions paused{"暂停", {Choice::Resume, Choice::Title, Choice::Retry}, 3};
constexpr PauseOptions game_over{"满身疮痍", {Choice::Continue, Choice::Title, Choice::Retry}, 3};
constexpr PauseOptions failed{"满身疮痍", {Choice::Title, Choice::Retry}, 2};
constexpr PauseOptions cleared{"练习结束", {Choice::Title, Choice::Retry}, 2};
constexpr PauseOptions challenge_over{"满身疮痍", {Choice::Retry, Choice::Title}, 2};
constexpr PauseOptions challenge_clear{"结束", {Choice::Retry, Choice::Title}, 2};

const PauseOptions& options(BattleStatus status) {
    switch (status) {
    case BattleStatus::Paused: return paused;
    case BattleStatus::Defeated: return game_over;
    case BattleStatus::PracticeDefeated: return failed;
    case BattleStatus::PracticeCleared: return cleared;
    case BattleStatus::ChallengeDefeated: return challenge_over;
    default: return challenge_clear;
    }
}

std::string_view label(Choice choice, BattleStatus status) {
    switch (choice) {
    case Choice::Resume: return "解除暂停";
    case Choice::Continue: return "继续挑战";
    case Choice::Title: return "回到标题";
    case Choice::Retry:
        return status == BattleStatus::ChallengeDefeated || status == BattleStatus::ChallengeCleared ? "再挑战"
                                                                                                     : "从头开始";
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
    world_.stage.status = BattleStatus::Paused;
    world_.pause = {PausePhase::Choose, unsigned(playing())};
    world_.replay.ended = finished;
    host_.pauseBackground();
    host_.music.pause();
    host_.present_gameplay();
}

void GameSession::showTrainingRetry() {
    world_.pause = {PausePhase::Choose, options(world_.stage.status).retryIndex()};
    draw_pause();
}

void GameSession::draw_pause() {
    if (host_.skip_pixels) return;
    const auto& life = world_.stage;
    auto& q = host_.render_queue;
    if (!life.paused()) {
        const bool fading = world_.pause.phase == PausePhase::Fade;
        q.set_blend(3, fading ? int(world_.pause.ticks * 2) : 180);
        q.draw_box(0, 0, 640, 480, life.status == BattleStatus::PracticeCleared ? 0xff00ff : 0x00ffff);
        q.set_blend(0, 255);
        if (fading) return;
    }
    const auto& page = options(life.status);
    auto text = [&](int x, int y, std::string_view value, unsigned color) {
        q.draw_string(x, y, value.data(), value.size(), color, world_.assets.fonts[15], 0, 0);
    };
    text(50, 260, page.heading, 0xffffff);
    for (unsigned i = 0; i < page.count; ++i) {
        if (world_.replay.ended && page.choices[i] == Choice::Resume) continue;
        const auto value =
            training() && page.choices[i] == Choice::Retry ? "重新开始" : label(page.choices[i], life.status);
        text(100, 300 + int(i * 40), value, i == world_.pause.cursor ? 0xffff8c : 0x828282);
    }
}

void GameSession::count_attempt() {
    if (host_.isolated || !world_.boss.attack.casting()) return;
    const auto& run = tape_.run;
    const unsigned pilot = run.loadout.index();
    const auto spell = world_.boss.attack.spell;
    ++world_.savedata.spellHistory[pilot][spell - 1].attempts;
    host_.saveProgress();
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
    const auto stage = world_.stage.index;
    start_stage();
    world_.scene.title.save_disabled = 1;
    auto& player = world_.player;
    player.continues = player.continues + 1;
    player.power = stage ? 400 : 200;
    player.lives = stage == 6 ? 2 : 4;
    player.bombs = stage == 6 ? 2 : 4;
    captured_ = 0;
    host_.direct_motion.reset_recording();
    host_.reset_motion();
    return true;
}

bool GameSession::update_pause() {
    auto& w = world_;
    auto& life = w.stage;
    auto& phase = w.pause.phase;
    auto& cursor = w.pause.cursor;
    auto& timer = w.pause.ticks;
    const bool pausing = life.paused();
    const auto& page = options(life.status);
    const bool instant = training() && (pausing || life.defeated());
    if (phase == PausePhase::Fade) {
        if (!timer) host_.pauseBackground();
        host_.present_gameplay();
        draw_pause();
        if (++timer == 90) {
            phase = PausePhase::Choose;
            timer = 0;
            if (life.status == BattleStatus::Defeated && !host_.isolated) {
                const auto& s = tape_.run;
                w.savedata.route(s.difficulty, s.loadout).score = w.player.score;
                host_.saveProgress();
            }
        }
        return true;
    }
    const auto pressed = [&](unsigned action) { return w.scene.logical_input[logicalBindings[action]] == 1; };
    bool commit = false;
    if (restart_requested_) {
        restart_requested_ = false;
        cursor = page.retryIndex();
        phase = PausePhase::Confirm;
        timer = 1;
        commit = instant;
    } else if (phase == PausePhase::Confirm) {
        commit = ++timer == 20;
    } else {
        const unsigned first = world_.replay.ended ? 1u : 0u;
        if (pressed(2)) {
            cursor = cursor == first ? page.count - 1 : cursor - 1;
            w.projectiles.sounds.raise(SoundCue::Select);
        }
        if (pressed(3)) {
            cursor = cursor + 1 == page.count ? first : cursor + 1;
            w.projectiles.sounds.raise(SoundCue::Select);
        }
        if (pausing && !first && (pressed(7) || (pressed(4) && page.choices[cursor] == Choice::Resume))) {
            host_.controlMovies(false);
            host_.music.resume();
            life.status = BattleStatus::Playing;
            w.pause = {};
        } else if (pressed(4)) {
            const auto choice = page.choices[cursor];
            if (choice == Choice::Continue) {
                if (!continue_game()) return false;
            } else {
                phase = PausePhase::Confirm;
                timer = 0;
                commit = instant && choice == Choice::Retry;
            }
        }
    }
    if (commit) {
        if (page.choices[cursor] == Choice::Title) {
            count_attempt();
            open_title(true);
            return true;
        }
        if (!retry()) return false;
    }
    host_.present_gameplay();
    if (!life.running()) draw_pause();
    return true;
}
}
