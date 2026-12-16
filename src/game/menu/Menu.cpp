#include "storage/Preferences.hpp"
#include "simulation/effects/Sound.hpp"
#include <optional>
#include "game/input/Bindings.hpp"
#include "game/session/GameHost.hpp"
#include "game/menu/Menu.hpp"
#include "game/training/Training.hpp"
#include <algorithm>

namespace kaikeidou {
namespace {
using S = Setting;
int cycle(int v, int limit, int delta) {
    return (v + limit + delta) % limit;
}
}

MenuController::MenuController(GameSession& run, std::string rootPath)
    : w(run.world()), host(run.host()), session(run), root(std::move(rootPath)) {
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    display.desktop = true;
#endif
    preferences::loadControls(root, options);
    session.input().configure(options.keyboard, options.pad);
    preferences::loadTraining(root, practice);
    rows.reserve(16);
    trail.reserve(8);
}

void MenuController::set_page(Page next, int selection) {
    dirty = true;
    page = next;
    transition = Transition::None;
    cursor = selection;
    if (page == Page::Difficulty) {
        rank_position = cursor;
        card_scales.fill(.8);
        card_alpha.fill(0);
        rank_badge_y = -34;
    }
    if (page == Page::Player && portraits[0].scale == 0) {
        for (int i = 0; i < 3; ++i) {
            auto& p = portraits[(cursor + i) % 3];
            p = {i == 0 ? 320. : i == 1 ? 480. : 160., 375., .8, 0.};
        }
        weapon_x.fill(320.);
    }
    if (page == Page::Music) {
        scroll = 0;
        track_offset.fill(64);
    }
    status.clear();
    waiting = false;
    held = true;
    repeat = 0;
}

void MenuController::push(Page next, int selection) {
    trail.push_back({page, cursor});
    set_page(next, selection);
}

void MenuController::home(int item) {
    trail.clear();
    set_page(Page::Title, item);
    w.menu.selection = item;
    w.pause = {};
    w.stage.practice = 0;
    w.screen = Screen::Title;
}

void MenuController::returned() {
    if (session.can_save()) {
        home(w.menu.selection);
        scan();
        push(Page::SavePrompt, 1);
        return;
    }
    const bool playback = session.playing();
    session.leave();
    if (playback && page == Page::Details && !trail.empty()) {
        back();
        return;
    }
    home(playback ? replay_index : int(w.menu.selection));
}

void MenuController::reset_input() {
    held = true;
    previous = repeat = 0;
    candidate = -1;
}

bool MenuController::busy() const {
    return page == Page::Busy;
}

void MenuController::open_start(GameMode selected) {
    mode = selected;
    auto& run = selection();
    run.mode = mode;
    portraits = {};
    weapon_opacity = 0;
    weapon_alpha = {};
    if (mode == GameMode::Extra || mode == GameMode::Omniverse) {
        run.stage = mode == GameMode::Extra ? 6 : 7;
        run.difficulty = run.stage - 2;
        push(Page::Difficulty);
    } else {
        if (mode != GameMode::Training) {
            if (run.difficulty >= 4) run.difficulty = 1;
            run.stage = run.challenge = 0;
        }
        push(Page::Difficulty, run.difficulty);
    }
}

void MenuController::launch() {
    auto& run = selection();
    run.matchless = mode == GameMode::Practice && w.savedata.options.matchless;
    if (!session.record(run)) {
        status = session.error();
        session.leave();
    }
}

void MenuController::choose_weapon(int weapon) {
    auto& run = selection();
    run.loadout.weapon = weapon;
    switch (mode) {
    case GameMode::Training: push(Page::Training, practice.stage == 6 ? 1 : 0); break;
    case GameMode::Practice: push(Page::Stage, run.stage); break;
    case GameMode::Omniverse: push(Page::Opponent, run.challenge); break;
    default: launch(); break;
    }
}

void MenuController::back(bool commit) {
    if (waiting || capture >= 0) {
        waiting = false;
        capture = -1;
        held = true;
        return;
    }
    if (page == Page::Busy) {
        finish_job("已取消");
        return;
    }
    if (page == Page::Music && w.music.current_track) host.music.menu(0);
    if (page == Page::SavePrompt) {
        session.leave();
        home(w.menu.selection);
        return;
    }
    if (!commit) {
        if (page == Page::Bindings) (gamepad ? options.pad : options.keyboard) = priorBindings;
        if (page == Page::Picture || page == Page::Audio || page == Page::Controls || page == Page::Touch ||
            page == Page::Practice)
            change_settings(false);
    }
    if (trail.empty()) {
        home(w.menu.selection);
        return;
    }
    const auto saved = trail.back();
    trail.pop_back();
    set_page(saved.page, saved.cursor);
}

void MenuController::navigate(int delta) {
    const auto n = int(rows.size());
    if (!n) return;
    for (int i = 0; i < n; ++i) {
        cursor = cycle(cursor, n, delta);
        if (rows[cursor].enabled) break;
    }
    last_move = delta;
    if (page == Page::Title) w.menu.selection = cursor;
    if (page == Page::Music) scroll = std::clamp(scroll, cursor - 9, cursor);
}

void MenuController::move_name(int delta, bool vertical) {
    if (!vertical)
        cursor = cycle(cursor, int(letters.size()) + 2, delta);
    else if (delta < 0) {
        if (cursor >= 13)
            cursor -= 13;
        else
            cursor = cursor >= 10 ? 85 : cursor >= 6 ? 84 : cursor + 78;
    } else {
        if (cursor < 72)
            cursor += 13;
        else
            cursor = cursor <= 74 ? 84 : cursor <= 77 ? 85 : cursor - 78;
    }
}

void MenuController::volumes() {
    host.updateSoundLevels();
}

void MenuController::change_settings(bool commit) {
    const bool restoreDisplay =
        page == Page::Picture && display.desktop && !commit &&
        (options[S::Display] != original[S::Display] || options.resolution() != original.resolution());
    if (commit) {
        if (!preferences::saveControls(root, options)) {
            status = "无法保存设置";
            return;
        }
        if (page == Page::Controls) session.input().configure(options.keyboard, options.pad);
        if (oldGameSettings != w.savedata.options) {
            host.saveProgress();
            if (!host.flushProgress()) {
                status = "无法保存游戏设置";
                return;
            }
        }
        host.saved(root + "/" + preferences::controlsFile);
        original = options;
        oldGameSettings = w.savedata.options;
    } else {
        options = original;
        w.savedata.options = oldGameSettings;
        volumes();
    }
    if (restoreDisplay) action = HostAction::ApplyDisplay;
    ++revision;
}

void MenuController::adjust(int delta) {
    using A = Action;
    const auto action_id = rows[cursor].action;
    if (page == Page::Training) {
        auto& s = practice;
        auto change = [&](unsigned& value, int limit, bool accelerate = false) {
            const int step = accelerate && repeat > 30 ? 10 : 1;
            if ((!value && delta < 0) || (int(value) == limit && delta > 0))
                value = delta < 0 ? limit : 0;
            else
                value = std::clamp(int(value) + delta * step, 0, limit);
        };
        switch (action_id) {
        case A::Opponent: s.challenge = cycle(s.challenge, 8, delta); break;
        case A::Stage:
            s.stage = cycle(s.stage, 6, delta);
            s.section = s.attack = 0;
            break;
        case A::Section:
            s.section = adjacent_section(s, delta);
            s.attack = 0;
            break;
        case A::Attack: {
            const auto list = training_attacks(s);
            auto current = std::find_if(list.begin(), list.end(), [&](auto& a) { return a.entry == s.attack; });
            s.attack = list[cycle(int(current - list.begin()), int(list.size()), delta)].entry;
            break;
        }
        case A::Lives: change(s.lives, 8); break;
        case A::Bombs: change(s.bombs, 8); break;
        case A::Power: change(s.power, 400, true); break;
        case A::Oxygen: change(s.oxygen, 63); break;
        case A::Hydrogen: change(s.hydrogen, 383, true); break;
        default: break;
        }
        return;
    }
    if (page == Page::Imported) {
        const int count = int(rows.size());
        const int target = cycle(cursor / pageRows, (count + pageRows - 1) / pageRows, delta);
        cursor = std::min(target * pageRows + cursor % pageRows, count - 1);
        return;
    }
    auto& v = w.savedata.options;
    switch (action_id) {
    case A::Background: v.backgrounds = !v.backgrounds; break;
    case A::Smooth: options[S::Smooth] ^= 1; break;
    case A::Hitbox: options[S::Hitbox] ^= 1; break;
    case A::Display:
        options[S::Display] =
            cycle(options[S::Display], display.windows && !display.exclusive.empty() ? 3 : 2, delta);
        display.select(options);
        action = HostAction::ApplyDisplay;
        break;
    case A::Resolution: {
        auto& sizes = options[S::Display] ? display.exclusive : display.windowed;
        if (sizes.empty() || options[S::Display] == 1) return;
        auto it =
            std::find_if(sizes.begin(), sizes.end(), [&](auto item) { return item.key() == options.resolution(); });
        options.resolution() =
            sizes[cycle(it == sizes.end() ? 0 : int(it - sizes.begin()), int(sizes.size()), delta)].key();
        action = HostAction::ApplyDisplay;
        break;
    }
    case A::Prompt: options[S::Ask] ^= 1; break;
    case A::Bgm: options[S::Music] ^= 1; break;
    case A::BgmVolume:
    case A::SeVolume: {
        auto& volume = action_id == A::BgmVolume ? v.musicVolume : v.effectVolume;
        volume = std::clamp(int(volume) + 5 * delta, 0, 100);
        volumes();
        break;
    }
    case A::Matchless: v.matchless = !v.matchless; break;
    case A::Touch: options[S::Touch] ^= 1; break;
    case A::Movement: options[S::Mode] = cycle(options[S::Mode], 3, delta); break;
    case A::Fire: options[S::Hold] ^= 1; break;
    case A::Slow: options[S::Toggle] ^= 1; break;
    case A::DoubleTap: options[S::DoubleTap] ^= 1; break;
    case A::Gain: options[S::Gain] = std::clamp(options[S::Gain] + delta * 5, 100, 300); break;
    default: return;
    }
    ++revision;
}

bool MenuController::captureBinding(const KeyboardState& keys, unsigned buttons) {
    if (!waiting) return false;
    auto& input = session.input();
    candidate = -1;
    if (gamepad) {
        for (unsigned i = 0; i < 15; ++i)
            if (buttons & (1u << i)) {
                candidate = i;
                break;
            }
        input.sample(keys, 0);
    } else {
        for (unsigned i = 1; i < keys.size(); ++i)
            if (keys[i] && !RuntimeSettings::key_name(i).empty()) {
                candidate = i;
                break;
            }
        static constexpr KeyboardState released{};
        input.sample(released, buttons);
        if (keys[original.keyboard[unsigned(Control::Pause)]]) input.press(Control::Pause);
    }
    return true;
}

void MenuController::enter_bind(int code) {
    dirty = true;
    auto& mapping = gamepad ? options.pad : options.keyboard;
    auto other = std::find(mapping.begin(), mapping.end(), unsigned(code));
    if (other != mapping.end() && int(other - mapping.begin()) != rows[cursor].index) {
        if (capture != code) {
            const auto& keys = original.keyboard;
            status = "按 " + RuntimeSettings::key_name(keys[unsigned(Control::Confirm)]) + " 确认交换，" +
                     RuntimeSettings::key_name(keys[unsigned(Control::Cancel)]) + " 或 " +
                     RuntimeSettings::key_name(keys[unsigned(Control::Pause)]) + " 取消";
            capture = code;
            held = true;
            waiting = false;
            return;
        }
        *other = mapping[rows[cursor].index];
    }
    mapping[rows[cursor].index] = code;
    capture = -1;
    waiting = false;
    held = true;
    status.clear();
}

int MenuController::activate() {
    if (page == Page::Name) {
        if (cursor == int(letters.size())) {
            if (!name.empty()) name.pop_back();
        } else if (cursor == int(letters.size()) + 1)
            save_slot();
        else if (name.size() < 8) {
            name += letters[cursor];
            if (name.size() == 8) cursor = int(letters.size()) + 1;
        }
        return 0;
    }
    if (page == Page::Training) {
        begin_training();
        return 0;
    }
    using A = Action;
    const Row& row = rows[cursor];
    switch (row.action) {
    case A::Quit: return 1;
    case A::Options: push(Page::Options); break;
    case A::Music: push(Page::Music); break;
    case A::Library:
        scan();
        push(Page::Replay);
        break;
    case A::Start: open_start(GameMode(row.index)); break;
    case A::Difficulty: {
        auto& run = selection();
        if (run.difficulty != unsigned(row.index)) {
            run.stage = row.index >= 4 ? row.index + 2 : 0;
            run.section = run.attack = 0;
        }
        run.difficulty = row.index;
        push(Page::Player, run.loadout.character);
        break;
    }
    case A::Character: {
        auto& run = selection();
        if (run.loadout.character != unsigned(row.index)) run.loadout.weapon = 0;
        run.loadout.character = row.index;
        push(Page::Weapon, run.loadout.weapon);
        break;
    }
    case A::Weapon: choose_weapon(row.index); break;
    case A::ChooseStage:
        campaign.stage = row.index;
        launch();
        break;
    case A::ChooseOpponent:
        campaign.challenge = row.index;
        launch();
        break;
    case A::Track: host.music.menu(row.index); break;
    case A::Open:
        if (page == Page::Options) {
            original = options;
            oldGameSettings = w.savedata.options;
        }
        push(row.target);
        break;
    case A::Back:
    case A::Decline: back(); break;
    case A::Confirm:
        if (page == Page::SavePrompt)
            push(Page::Slots);
        else if (page == Page::Overwrite) {
            back();
            push(Page::Name);
        } else {
            action = confirm;
            back();
        }
        break;
    case A::LoadReplay: action = HostAction::ImportReplay; break;
    case A::OpenReplay: open_film(row.index); break;
    case A::ExportReplay:
        file = selected.path;
        action = HostAction::ExportReplay;
        break;
    case A::Watch:
        if (!session.play(from_root(selected.path), row.index))
            status = session.error();
        else if (session.seeking())
            wait_for_stage();
        break;
    case A::SaveSlot:
        slot = row.index;
        name.clear();
        if (!local[slot].path.empty())
            push(Page::Overwrite, 1);
        else
            push(Page::Name);
        break;
    case A::Assets:
        confirm = HostAction::Assets;
        confirm_text = "重新导入游戏资源？";
        push(Page::Confirm, 1);
        break;
    case A::SaveOptions:
        change_settings(true);
        if (status.empty()) back(true);
        break;
    case A::Defaults:
        options.keyboard = defaultKeys;
        options.pad = defaultButtons;
        break;
    case A::Keyboard:
    case A::Gamepad:
        gamepad = row.action == A::Gamepad;
        priorBindings = gamepad ? options.pad : options.keyboard;
        push(Page::Bindings);
        break;
    case A::Layout: action = HostAction::EditLayout; break;
    case A::FinishBindings: back(true); break;
    case A::Bind:
        waiting = held = true;
        status = gamepad ? "按下手柄按键，" : "按下键盘按键，";
        status += RuntimeSettings::key_name(original.keyboard[unsigned(Control::Pause)]) + " 取消";
        break;
    case A::ExportSaves: action = HostAction::ExportSaves; break;
    case A::ImportSaves:
        confirm = HostAction::ImportSaves;
        confirm_text = "导入将覆盖同名存档与录像，继续吗？";
        push(Page::Confirm, 1);
        break;
    default: adjust(1); break;
    }
    return 0;
}

int MenuController::transition_duration() const {
    return page == Page::Difficulty && transition == Transition::Confirm ? 40 : 20;
}

bool MenuController::close_page(Transition reason) {
    const bool confirming = reason == Transition::Confirm;
    switch (page) {
    case Page::Title:
        if (!confirming || rows[cursor].action == Action::Quit) return false;
        break;
    case Page::Difficulty: break;
    case Page::Music:
    case Page::Player:
        if (confirming) return false;
        break;
    case Page::Weapon:
        if (!confirming || (mode != GameMode::Story && mode != GameMode::Extra)) return false;
        break;
    case Page::Stage:
    case Page::Opponent:
        if (!confirming) return false;
        break;
    default: return false;
    }
    transition = reason;
    elapsed = 0;
    return true;
}

int MenuController::frame() {
    constexpr auto horizontal = controlBit(Control::Left) | controlBit(Control::Right);
    constexpr auto vertical = controlBit(Control::Up) | controlBit(Control::Down);
    constexpr auto confirm = controlBit(Control::Confirm), cancel = controlBit(Control::Cancel);
    constexpr auto decisions = confirm | cancel;
    const auto actions = session.input().actions();
    unsigned input = actions & (horizontal | vertical | decisions);
    if (actions & controlBit(Control::Pause)) input |= cancel;
    const unsigned down = input & ~previous;
    previous = input;
    const bool release = !(input & decisions);
    std::optional<SoundCue> sound;
    int result = 0;
    if (dirty) build();
    if (transition != Transition::None) {
        if (++elapsed < transition_duration() && !down) {
            draw();
            return 0;
        }
        const auto ending = transition;
        transition = Transition::None;
        if (ending == Transition::Confirm)
            result = activate();
        else
            back();
        if (result || w.screen != Screen::Title) return result;
        if (dirty) build();
        held = !release && !(down & decisions);
    }
    if (waiting) {
        if (input & cancel) {
            waiting = false;
            held = true;
            status.clear();
            dirty = true;
        } else if (held)
            held = candidate >= 0 || !release;
        else if (candidate >= 0)
            enter_bind(candidate);
    } else if (held) {
        held = !release;
    } else if (capture >= 0) {
        if (down & cancel) {
            capture = -1;
            status.clear();
            held = true;
        } else if (down & confirm)
            enter_bind(capture);
    } else if (down & cancel) {
        status.clear();
        if (page == Page::Title) {
            if (rows[cursor].action == Action::Quit) return 1;
            const auto quit =
                std::find_if(rows.begin(), rows.end(), [](const Row& r) { return r.action == Action::Quit; });
            w.menu.selection = cursor = int(quit - rows.begin());
        } else if (!close_page(Transition::Back))
            back();
        sound = SoundCue::Cancel;
    } else if (down & confirm) {
        status.clear();
        dirty = true;
        if (page == Page::Name || (cursor < int(rows.size()) && rows[cursor].enabled)) {
            if (!close_page(Transition::Confirm)) result = activate();
            sound = SoundCue::Confirm;
        } else
            sound = SoundCue::Cancel;
    } else {
        const int dir = input & (horizontal | vertical);
        if (direction != dir) {
            direction = dir;
            repeat = 0;
        }
        if (dir && (repeat == 0 || (repeat >= 18 && repeat % (repeat > 48 ? 2 : 5) == 0))) {
            status.clear();
            dirty = true;
            const int sign = (dir & (controlBit(Control::Left) | controlBit(Control::Up))) ? -1 : 1;
            if (page == Page::Name)
                move_name(sign, dir & vertical);
            else if ((dir & vertical) || page == Page::Player || page == Page::Weapon || page == Page::Difficulty ||
                     page == Page::Confirm || page == Page::Overwrite || page == Page::SavePrompt)
                navigate(sign);
            else if (!rows.empty() && rows[cursor].enabled)
                adjust(sign);
            sound = SoundCue::Select;
        }
        if (dir) ++repeat;
    }
    if (sound && !session.speeding()) host.playEffect(*sound);
    if (w.screen == Screen::Title || busy()) {
        if (dirty) build();
        draw();
    }
    return result;
}
}
