#include "runtime/host/GameHost.hpp"
#include "runtime/menu/Menu.hpp"
#include "runtime/training/Training.hpp"
#include <algorithm>

namespace kaikeidou {
namespace {
using S = Setting;
int cycle(int v, int limit, int delta) { return (v + limit + delta) % limit; }
}

MenuController::MenuController(GameState& state, GameHost& h, CombinedGameHost& g, ReplaySession& r, std::string rootPath)
    : w(state), host(h), game(g), session(r), root(std::move(rootPath)) {
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    display.desktop = true;
#endif
    options.load(root);
    mapping.configure(options);
    load_training(root,practice);
    rows.reserve(16);
    trail.reserve(8);
}

void MenuController::set_page(Page next, int selection) {
    dirty = true;
    page = next;
    cursor = selection;
    status.clear();
    waiting = false;
    held = true;
    repeat = 0;
}

void MenuController::push(Page next, int selection) {
    trail.push_back({page,cursor});
    set_page(next,selection);
}

void MenuController::home(int item) {
    trail.clear();
    set_page(Page::Title,item);
    w.menu.main_selected = item;
    w.menu.phase = w.menu.timer = w.menu.game_mode = 0;
    w.menu.outer_scene = 10;
    w.menu.replay_submode = 0;
    game.memory().reconcile();
}

void MenuController::returned(bool save) {
    if (save && session.can_save() && w.replay.cursor) {
        home(w.menu.main_selected);
        scan();
        push(Page::SavePrompt,1);
        return;
    }
    const bool playback = session.playing();
    session.leave();
    if (playback && page == Page::Details && !trail.empty()) {
        back();
        return;
    }
    home(playback ? 5 : int(w.menu.main_selected));
}

void MenuController::reset_input() {
    held = true;
    previous = repeat = 0;
    candidate = -1;
}

bool MenuController::busy() const { return page == Page::Busy; }

void MenuController::open_title(int index) {
    auto& m = w.menu;
    m.main_selected = index;
    m.game_mode = index == 3;
    m.phase = m.timer = 0;
    switch (index) {
    case 0: case 3: initialize_menu_difficulty(m); break;
    case 1: initialize_menu_extra_confirm(m); break;
    case 2: initialize_menu_omniverse_confirm(m); break;
    case 4: push(Page::Difficulty,practice.difficulty); break;
    case 5:
        scan();
        push(Page::Replay);
        if (!pending.empty()) push(Page::Migrate,1);
        break;
    case 6: menu_start_detail::initialize_music(m); break;
    case 7: push(Page::Options); break;
    }
    game.memory().reconcile();
    if (m.outer_scene != 10) {
        game.memory().clear(0xa71e08,256*4);
        game.memory().clear(0xa72208,16*4);
        game.memory().word(0xa71e08 + 44*4,1);
        game.memory().word(0xa72208 + w.savedata.bindings[4]*4,1);
    }
}

void MenuController::back(bool commit) {
    if (waiting || capture >= 0) { waiting = false; capture = -1; held = true; return; }
    if (page == Page::Busy) { finish_job("已取消"); return; }
    if (page == Page::SavePrompt) { session.leave(); home(w.menu.main_selected); return; }
    if (!commit) {
        if (page == Page::Bindings) (gamepad ? options.pad : options.keyboard) = priorBindings;
        if (page == Page::Picture || page == Page::Audio || page == Page::Controls ||
            page == Page::Touch || page == Page::Practice) change_settings(false);
    }
    if (trail.empty()) { home(w.menu.main_selected); return; }
    const auto saved = trail.back();
    trail.pop_back();
    set_page(saved.page,saved.cursor);
}

void MenuController::navigate(int delta) {
    const auto n = int(rows.size());
    if (!n) return;
    for (int i=0;i<n;++i) {
        cursor = cycle(cursor,n,delta);
        if (rows[cursor].enabled) break;
    }
    if (page == Page::Title) w.menu.main_selected = cursor;
}

void MenuController::move_name(int delta, bool vertical) {
    if (!vertical) cursor = cycle(cursor,int(letters.size())+2,delta);
    else if (delta < 0) {
        if (cursor >= 13) cursor -= 13;
        else cursor = cursor >= 10 ? 85 : cursor >= 6 ? 84 : cursor+78;
    } else {
        if (cursor < 72) cursor += 13;
        else cursor = cursor <= 74 ? 84 : cursor <= 77 ? 85 : cursor-78;
    }
}

void MenuController::volumes() {
    auto volume = [&](unsigned n) {return music_presentation_detail::volume(w.savedata.options[n],24);};
    host.set_volume(volume(1),w.music.audio_handle);
    const unsigned se = volume(2);
    for (auto sound : w.scene.sound_handles) if (sound) host.set_volume(se,sound);
}

void MenuController::change_settings(bool commit) {
    const bool restoreDisplay = page == Page::Picture && display.desktop && !commit &&
        (options[S::Display] != original[S::Display] || options.resolution() != original.resolution());
    if (commit) {
        if (!options.save(root)) { status = "无法保存设置"; return; }
        if (page == Page::Controls) mapping.configure(options);
        if (oldGameSettings != w.savedata.options) store_scores_and_settings(w.savedata,host);
        host.saved(root + "/controls.ini");
        original = options;
        oldGameSettings = w.savedata.options;
    } else {
        options = original;
        w.savedata.options = oldGameSettings;
        game.memory().reconcile();
        volumes();
    }
    if (restoreDisplay) action = HostAction::ApplyDisplay;
    ++revision;
}

void MenuController::adjust(int delta) {
    if (page == Page::Training) {
        auto& s = practice;
        const bool attack = s.section == 1 || s.section == 3;
        if (cursor == 0) {
            if (s.stage == 7) s.challenge = cycle(s.challenge,8,delta);
            else if (s.stage < 6) {
                s.stage = cycle(s.stage,6,delta);
                s.section = s.attack = 0;
            }
        } else if (cursor == 1 && s.stage != 7) {
            s.section = adjacent_section(s,delta);
            s.attack = 0;
        } else if (cursor == 2 && attack) {
            const auto list = training_attacks(s);
            auto current = std::find_if(list.begin(),list.end(),[&](auto& a){return a.entry==s.attack;});
            s.attack = list[cycle(int(current-list.begin()),int(list.size()),delta)].entry;
        } else {
            const auto slot = cursor - (s.stage == 7 ? 1 : attack ? 3 : 2);
            unsigned* fields[]{&s.lives,&s.bombs,&s.power,&s.oxygen,&s.hydrogen};
            constexpr int upper[]{8,8,400,63,383};
            if (slot>=0 && slot<5) {
                auto& value = *fields[slot];
                int step = (slot==2 || slot==4) && repeat>30 ? 10 : 1;
                if ((!value && delta<0) || (value==unsigned(upper[slot]) && delta>0))
                    value = delta<0 ? upper[slot] : 0;
                else value = std::clamp(int(value)+delta*step,0,upper[slot]);
            }
        }
        return;
    }
    if (page == Page::Imported) {
        const int count = int(rows.size());
        const int target = cycle(cursor / pageRows,(count+pageRows-1)/pageRows,delta);
        cursor = std::min(target*pageRows + cursor%pageRows,count-1);
        return;
    }
    auto& v = w.savedata.options;
    if (page == Page::Picture) {
        switch (cursor) {
        case 0: v[3]^=1;break;
        case 1: options[S::Smooth]^=1;break;
        case 2: options[S::Hitbox]^=1;break;
        case 3:
            options[S::Display]=cycle(options[S::Display],display.windows && !display.exclusive.empty()?3:2,delta);
            display.select(options);
            break;
        case 4: {
            auto& sizes = options[S::Display] ? display.exclusive : display.windowed;
            if (sizes.empty() || options[S::Display]==1) break;
            auto it=std::find_if(sizes.begin(),sizes.end(),[&](auto item){return item.key()==options.resolution();});
            options.resolution()=sizes[cycle(it==sizes.end()?0:int(it-sizes.begin()),int(sizes.size()),delta)].key();
            break;
        }
        case 5: options[S::Ask]^=1;break;
        }
        if (cursor==3 || cursor==4) action = HostAction::ApplyDisplay;
    } else if (page == Page::Audio) {
        if (!cursor) options[S::Music]^=1;
        else if (cursor<=2) {
            v[cursor] = std::clamp(int(v[cursor])+5*delta,0,100);
            volumes();
        }
    } else if (page == Page::Practice && !cursor) v[0]^=1;
    else if (page == Page::Touch) {
        if (!cursor) options[S::Touch]^=1;
        if (cursor==1) options[S::Mode]=cycle(options[S::Mode],3,delta);
        if (cursor>=2 && cursor<=4) options.values[unsigned(S::Hold)+cursor-2]^=1;
        if (cursor==5) options[S::Gain]=std::clamp(options[S::Gain]+delta*5,100,300);
    } else return;
    game.memory().reconcile();
    ++revision;
}

void MenuController::read_binding(std::array<std::uint8_t,256>& keys, unsigned& buttons) {
    candidate = -1;
    if (gamepad) {
        for (unsigned i=0; i<15; ++i)
            if (buttons & (1u<<i)) { candidate = i; break; }
        buttons = 0;
    } else {
        const auto cancel = original.keyboard[7];
        const auto back = keys[cancel];
        for (unsigned i=1; i<keys.size(); ++i)
            if (keys[i] && !RuntimeSettings::key_name(i).empty()) { candidate = i; break; }
        keys.fill(0);
        keys[cancel] = back;
    }
}

void MenuController::enter_bind(int code) {
    dirty = true;
    auto& mapping = gamepad ? options.pad : options.keyboard;
    auto other = std::find(mapping.begin(),mapping.end(),unsigned(code));
    if (other != mapping.end() && int(other-mapping.begin()) != cursor) {
        if (capture != code) {
            const auto& keys = original.keyboard;
            status = "按 " + RuntimeSettings::key_name(keys[4]) + " 确认交换，" +
                RuntimeSettings::key_name(keys[5]) + " 或 " + RuntimeSettings::key_name(keys[7]) + " 取消";
            capture = code;
            held = true;
            waiting = false;
            return;
        }
        *other = mapping[cursor];
    }
    mapping[cursor] = code;
    capture = -1;
    waiting = false;
    held = true;
    status.clear();
}

int MenuController::activate() {
    const bool last = cursor+1 == int(rows.size());
    switch (page) {
    case Page::Title:
        if (cursor == 8) return 1;
        open_title(cursor);break;
    case Page::Difficulty:
        if (practice.difficulty != unsigned(cursor)) {
            practice.stage = cursor>=4 ? cursor+2 : 0;
            practice.section = practice.attack = 0;
        }
        practice.difficulty = cursor;
        push(Page::Player,practice.character);break;
    case Page::Player:
        practice.character = cursor;push(Page::Weapon,practice.weapon);break;
    case Page::Weapon:
        practice.weapon = cursor;
        push(Page::Training,practice.stage==6?1:0);break;
    case Page::Training:
        if (last) begin_training();
        else adjust(1);
        break;
    case Page::Replay:
        if (cursor==0) push(Page::Local);
        else if (cursor==1) push(Page::Imported);
        else action = HostAction::ImportReplay;
        break;
    case Page::Local: case Page::Imported: open_film(cursor);break;
    case Page::Details:
        if (last) {file=selected.path;action=HostAction::ExportReplay;}
        else if (selected.info.format == ReplayFormat::Legacy) convert({selected.path},true);
        else if (!session.play(from_root(selected.path),cursor,false)) status=session.error();
        break;
    case Page::Migrate:
        if (cursor) back();
        else { back(); convert(std::move(pending),true); }
        break;
    case Page::Busy: back(); break;
    case Page::SavePrompt:
        if (cursor) back();
        else push(Page::Slots);
        break;
    case Page::Slots:
        slot=cursor;name.clear();
        if (!local[slot].path.empty()) push(Page::Overwrite,1);
        else push(Page::Name);
        break;
    case Page::Overwrite:
        if (cursor) back();
        else { back();push(Page::Name); }
        break;
    case Page::Name:
        if (cursor==int(letters.size())) {if (!name.empty()) name.pop_back();}
        else if (cursor==int(letters.size())+1) save_slot();
        else if (name.size()<8) {
            name += letters[cursor];
            if (name.size()==8) cursor=int(letters.size())+1;
        }
        break;
    case Page::Options: {
        static constexpr Page choices[]{Page::Picture,Page::Audio,Page::Controls,Page::Touch,Page::Practice,Page::Storage};
        if (cursor<6) {
            original = options;
            oldGameSettings = w.savedata.options;
            push(choices[cursor]);
        } else if (cursor==6) {
            confirm = HostAction::Assets;
            confirm_text="重新导入游戏资源？";push(Page::Confirm,1);
        } else back();
        break;
    }
    case Page::Confirm:
        if (!cursor) action = confirm;
        back();break;
    case Page::Controls: case Page::Picture: case Page::Audio: case Page::Practice: case Page::Touch:
        if (last) {
            change_settings(true);
            if (status.empty()) back(true);
        } else if (page==Page::Controls) {
            if (cursor==2) {
                options.keyboard = RuntimeSettings::keys;
                options.pad = RuntimeSettings::buttons;
            } else {
                gamepad = cursor==1;
                priorBindings = gamepad ? options.pad : options.keyboard;
                push(Page::Bindings);
            }
        } else if (page==Page::Touch && cursor==6) action=HostAction::EditLayout;
        else adjust(1);
        break;
    case Page::Bindings:
        if (last) back(true);
        else {
            waiting = held = true;
            status = gamepad ? "按下手柄按键，" : "按下键盘按键，";
            status += RuntimeSettings::key_name(original.keyboard[7]) + " 取消";
        }
        break;
    case Page::Storage:
        if (!cursor) action=HostAction::ExportSaves;
        else { confirm = HostAction::ImportSaves;confirm_text="导入将覆盖同名存档与录像，继续吗？";push(Page::Confirm,1); }
        break;
    }
    return 0;
}

int MenuController::frame() {
    const auto& keys = host.direct_motion.buf.keys;
    const auto buttons = host.direct_motion.buf.pad_state;
    auto pressed = [&](int n) { return keys[RuntimeSettings::keys[n]] || (buttons & (1u << w.savedata.bindings[n])); };
    unsigned input=0;
    for (int i=0;i<6;++i) if (pressed(i)) input |= 1u << i;
    if (pressed(7)) input |= 32;
    const unsigned down=input & ~previous;
    previous=input;
    const bool release = !(input & 48);
    int sound = -1;
    int result = 0;
    if (dirty) build();
    if (waiting) {
        if (input & 32) {
            waiting=false;held=true;status.clear();dirty=true;
        } else if (held) held = candidate >= 0 || !release;
        else if (candidate >= 0) enter_bind(candidate);
    } else if (held) {
        held = !release;
    } else if (capture>=0) {
        if (down & 32) {capture=-1;status.clear();held=true;}
        else if (down & 16) enter_bind(capture);
    } else if (down & 32) {
        status.clear();
        if (page==Page::Title) {
            if (cursor==8) return 1;
            cursor=8;w.menu.main_selected=8;
        } else back();
        sound=1;
    } else if (down & 16) {
        status.clear();
        dirty = true;
        if (page==Page::Name || (cursor<int(rows.size()) && rows[cursor].enabled)) {
            result=activate();sound=0;
        } else sound=1;
    } else {
        const int dir=input&15;
        if (direction!=dir) {direction=dir;repeat=0;}
        if (dir && (repeat==0 || (repeat>=18 && repeat%(repeat>48?2:5)==0))) {
            status.clear();dirty=true;
            const int sign=(dir&5)?-1:1;
            if (page==Page::Name) move_name(sign,dir&12);
            else if ((dir & 12) || page==Page::Player || page==Page::Weapon || page==Page::Migrate ||
                     page==Page::Confirm || page==Page::Overwrite || page==Page::SavePrompt) navigate(sign);
            else if (page==Page::Imported || (!rows.empty() && rows[cursor].enabled && cursor!=int(rows.size())-1)) adjust(sign);
            sound=2;
        }
        if (dir) ++repeat;
    }
    if (sound>=0 && !session.speeding()) {
        const auto h=w.scene.sound_handles[sound];
        host.stop_sound(h);
        host.play_sound(h,1,1);
    }
    if (w.menu.outer_scene==10 || busy()) {
        if (dirty) build();
        draw();
    }
    return result;
}
}
