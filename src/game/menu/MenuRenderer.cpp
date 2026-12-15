#include "game/session/GameHost.hpp"
#include "game/menu/Menu.hpp"
#include "game/training/Training.hpp"
#include <algorithm>

namespace kaikeidou {
namespace {
using S = Setting;
constexpr const char* ranks[]{"Easy","Normal","Hard","Lunatic","Extra","Omniverse"};
constexpr const char* people[]{"Reimu","Marisa","Sanae"};
constexpr const char* weapons[]{"A","B","C"};
constexpr const char* modes[]{"原版限速","不限速","摇杆"};
constexpr const char* display_modes[]{"窗口","无边框全屏","独占全屏"};
constexpr const char* action_names[]{"左","右","上","下","射击 / 确认","符卡 / 返回","低速","暂停 / 返回","跳过 / 快进","暂停后重试"};
std::string padded(unsigned n) {
    return (n < 10 ? "0" : "") + std::to_string(n);
}
const char* toggle(bool value) { return value ? "ON" : "OFF"; }
std::string pilot(const RunSpec& s) { return std::string(people[s.character]) + " " + weapons[s.weapon]; }
std::string player_name(const ReplayInfo& info) {
    auto end = std::find(info.name.begin(),info.name.end(),0);
    std::string text(info.name.begin(), end);
    return text.empty() ? "--------" : text;
}
std::string stage_name(unsigned stage) {
    if (stage == 6) return "Extra";
    if (stage == 7) return "Omniverse";
    return "Stage " + std::to_string(stage + 1);
}
Attack chosen_attack(const RunSpec& spec) {
    auto attacks = training_attacks(spec);
    const auto match = std::find_if(attacks.begin(),attacks.end(),[&](const Attack& a){return a.entry == spec.attack;});
    return std::move(*match);
}
void label(RenderQueue& q, int x, int y, std::string_view t, unsigned color, int size,
           bool gbk = false, unsigned font = 0xfffffffeu) {
    q.set_default_font_size(size);
    q.draw_string(x,y,t.data(),t.size(),color,font,0,0,!gbk);
}
}

void MenuController::build() {
    dirty = false;
    rows.clear();
    using A = Action;
    auto add = [&](A action, std::string key, std::string value = {}, bool enabled = true,
                   bool gbk = false, int index = 0, Page target = Page::Title) {
        rows.push_back({action, std::move(key), std::move(value), enabled, gbk, index, target});
    };
    auto open = [&](Page target, const char* label) {
        add(A::Open, label, {}, true, false, 0, target);
    };
    const auto& s = practice;
    const auto& v = w.savedata.options;
    switch (page) {
    case Page::Title:
        for (int i = 0; i < 9; ++i) {
            const int old = i == 5 ? 4 : i == 6 ? 5 : i;
            add(A::Title, i == 4 ? "Training" : std::string(menu_start_label(old,w.savedata,true)),{},
                (i != 1 || extra_unlocked(w.savedata,-1,-1)) && (i != 2 || omniverse_unlocked(w.savedata)), false, i);
        }
        break;
    case Page::Difficulty: title = "Rank Select"; for (int i = 0; i < int(std::size(ranks)); ++i) add(A::Difficulty, ranks[i], {}, true, false, i); break;
    case Page::Player: title = "Player Select"; for (int i = 0; i < int(std::size(people)); ++i) add(A::Character, people[i], {}, true, false, i); break;
    case Page::Weapon:
        title = "Weapon Select";
        for (int i = 0; i < int(std::size(weapons)); ++i)
            add(A::Weapon, std::string(people[s.character]) + " " + weapons[i], {}, true, false, i);
        break;
    case Page::Training: {
        title = "Training";
        if (s.stage == 7) add(A::Opponent, "Opponent",std::string(menu_character_practice_detail::boss_text(s.challenge)),true,true);
        else {
            add(A::Stage, "Stage",stage_name(s.stage),s.stage < 6);
            add(A::Section, "Section",section_name(s.section));
            if (s.section == 1 || s.section == 3) {
                auto a = chosen_attack(s);
                add(A::Attack, "Attack",std::move(a.name),true,a.gbk);
            }
        }
        add(A::Lives, "Player",std::to_string(s.lives));
        add(A::Bombs, "Bomb",std::to_string(s.bombs));
        add(A::Power, "Power",std::to_string(s.power / 100) + "." + padded(s.power % 100));
        add(A::Oxygen, "Oxygen",std::to_string(s.oxygen));
        add(A::Hydrogen, "Hydrogen",std::to_string(s.hydrogen));
        break;
    }
    case Page::Replay:
        title = "Replay";
        open(Page::Local, "本地录像");
        open(Page::Imported, "导入的录像");
        add(A::LoadReplay, "导入录像");
        break;
    case Page::Local: case Page::Imported: case Page::Slots: {
        title = page == Page::Slots ? "Save Replay" : page == Page::Local ? "Replay" : "Imported Replay";
        const auto& list = page == Page::Imported ? imported : local;
        for (unsigned i=0; i<list.size(); ++i) {
            auto& f = list[i];
            auto& info = f.info;
            auto format = info.format;
            std::string desc = "--------";
            bool gbk = false;
            if (!f.path.empty()) {
                if (format == ReplayFormat::Invalid) desc = "无法读取";
                else {
                    const auto& run = info.run;
                    desc = pilot(run) + "   " + ranks[run.difficulty];
                    if (run.mode == GameMode::Training) desc += "   Training";
                    if (run.mode == GameMode::Practice) desc += "   Practice";
                    if (info.lastStage < 6) desc += "   " + stage_name(info.lastStage);
                    if (info.lastStage == 7) {
                        desc += "   ";
                        desc += menu_character_practice_detail::boss_text(run.challenge);
                        gbk = true;
                    }
                }
            }
            add(page == Page::Slots ? A::SaveSlot : A::OpenReplay, "No." + padded(i) + "  " + (f.path.empty() ? "--------" : player_name(info)),desc,
                page == Page::Slots ? f.path.empty() || format == ReplayFormat::Structured :
                    format != ReplayFormat::Invalid, gbk, int(i));
        }
        if (list.empty()) add(A::Back, "暂无录像", {}, false);
        if (!rows[cursor].enabled) navigate(1);
        break;
    }
    case Page::Details: {
        title = "Replay";
        const auto& f = selected.info;
        if (f.format != ReplayFormat::Invalid) {
            const auto& run = f.run;
            if (run.stage == 7) {
                add(A::Watch, run.mode == GameMode::Training ? "Training" : "Omniverse",
                    std::string(menu_character_practice_detail::boss_text(run.challenge)),true,true);
            } else if (run.mode == GameMode::Training) {
                auto a = run.attack ? chosen_attack(run) : Attack{0,section_name(run.section),false};
                add(A::Watch, "Training  " + stage_name(run.stage),std::move(a.name),true,a.gbk);
            } else {
                for (auto n=run.stage;n<=f.lastStage;++n)
                    add(A::Watch, run.mode == GameMode::Practice ? "Practice  " + stage_name(n) : stage_name(n),
                        {}, true, false, int(n - run.stage));
            }
        }
        add(A::ExportReplay, "导出录像");
        break;
    }
    case Page::Busy:
        title = session.preparing() ? "Training" : "Replay";
        add(A::Back, "取消"); break;
    case Page::Confirm: case Page::SavePrompt: case Page::Overwrite:
        title = page == Page::Confirm ? "Option" : "Save Replay";
        add(A::Confirm, "是");add(A::Decline, "否");break;
    case Page::Name: title = "Name Entry";break;
    case Page::Options:
        title = "Option";
        open(Page::Picture, "画面设置");
        open(Page::Audio, "声音设置");
        open(Page::Controls, "按键设置");
        open(Page::Touch, "触控设置");
        open(Page::Practice, "Practice 设置");
        open(Page::Storage, "存档管理");
        add(A::Assets, "重新导入资源");
        add(A::Back, "返回");
        break;
    case Page::Picture:
        title = "Display";
        add(A::Background, "Background",toggle(v[3]));add(A::Smooth, "高刷新率",toggle(options[S::Smooth]));add(A::Hitbox, "判定点常显",toggle(options[S::Hitbox]));
        if (display.desktop) add(A::Display, "显示模式",display_modes[options[S::Display]]);
        if (display.windows) {
            const auto code = options.resolution();
            const auto width = code >> 16, height = code & 65535;
            add(A::Resolution, "分辨率",options[S::Display] == 1 ? "桌面" :
                width ? std::to_string(width) + " x " + std::to_string(height) : "960 x 720",options[S::Display] != 1);
            add(A::Prompt, "每次启动时询问",toggle(options[S::Ask]));
        }
        add(A::SaveOptions, "保存");break;
    case Page::Audio:
        title = "Sound";
        add(A::Bgm, "BGM",toggle(options[S::Music]));add(A::BgmVolume, "BGM Volume",std::to_string(v[1]));add(A::SeVolume, "SE Volume",std::to_string(v[2]));
        add(A::SaveOptions, "保存");break;
    case Page::Practice:
        title = "Practice";add(A::Matchless, "Matchless",toggle(v[0]));add(A::SaveOptions, "保存");break;
    case Page::Controls: title = "Key Config"; add(A::Keyboard, "键盘");add(A::Gamepad, "手柄");add(A::Defaults, "恢复默认");add(A::SaveOptions, "保存");break;
    case Page::Bindings:
        title = gamepad ? "Gamepad" : "Keyboard";
        for (unsigned i=0;i<std::size(action_names);++i)
            add(A::Bind, action_names[i],waiting && cursor == int(i) ? "..." :
                gamepad ? options.button_name(options.pad[i]) : options.key_name(options.keyboard[i]), true, false, int(i));
        add(A::FinishBindings, "完成");break;
    case Page::Touch:
        title = "Touch";
        add(A::Touch, "触控操作",toggle(options[S::Touch]));add(A::Movement, "移动方式",modes[options[S::Mode]]);
        add(A::Fire, "按住开火",toggle(options[S::Hold]));add(A::Slow, "点按切换低速",toggle(options[S::Toggle]));
        add(A::DoubleTap, "双击使用符卡",toggle(options[S::DoubleTap]));add(A::Gain, "灵敏度",std::to_string(options[S::Gain])+"%");
        add(A::Layout, "自定义按键位置");add(A::SaveOptions, "保存");break;
    case Page::Storage: title = "Save Data";add(A::ExportSaves, "导出存档与录像");add(A::ImportSaves, "导入存档与录像");break;
    }
}

void MenuController::render_title() {
    auto& q = host.render_queue;
    present_menu_objects(w.scene.title,w.scene.assets,24,host.math,host);
    q.set_blend(2,255);
    q.draw_rota_graph_f(160,320,1,0,w.menu.title_graph,1,0);
    q.set_blend(0,255);
    for (int i=0;i<int(rows.size());++i)
        label(q,465-i*26,200+i*30,rows[i].key,i == cursor ? 0xffcf00 : 0x808080,28,true,w.menu.font);
}

void MenuController::render_name() {
    auto& q = host.render_queue;
    const auto& spec = session.data().run;
    label(q,45,121,"No. " + padded(slot),0xff8080,21);
    label(q,128,121,name + std::string(8-name.size(),'-'),0xff8080,21);
    label(q,320,121,pilot(spec),0xff8080,21);
    label(q,432,121,ranks[spec.difficulty],0xff8080,21);
    for (int i=0;i<int(letters.size());++i)
        label(q,53+i%13*28,240+i/13*28,letters.substr(i,1),i==cursor?0xffffff:0x808080,21);
    label(q,288,408,"BS",cursor==84?0xffffff:0x808080,21);
    label(q,357,408,"OK",cursor==85?0xffffff:0x808080,21);
}

void MenuController::draw() {
    auto& q = host.render_queue;
    q.begin_frame();
    if (!busy()) {
        present_menu_strips(w.scene.title,w.resources,host);
        present_menu_particles(w.scene.title,w.resources,24,host);
    } else {
        q.draw_box(0,0,640,480,0x07051c);
    }
    if (page == Page::Title) render_title();
    else {
        q.set_blend(2,255);
        label(q,10,10,title,0xc1415c,30,false,w.scene.assets.help_fonts[0]);
        q.set_blend(0,255);
        if (page == Page::Difficulty) {
            q.set_blend(2,255);
            q.draw_rota_graph_f(413,240,.46,0,w.menu.card_graphs[cursor],1,0);
            q.set_blend(0,255);
        } else if (page == Page::Player || page == Page::Weapon) {
            const unsigned character = page == Page::Player ? unsigned(cursor) : practice.character;
            const auto graph = character ? w.scene.selection.other_character_graphs[character-1] : w.menu.title_graph;
            q.set_blend(2,255);
            q.draw_rota_graph_f(456,286,.92,0,graph,1,0);
            q.set_blend(0,255);
            using menu_character_practice_detail::character_text;
            const auto entry = page == Page::Player ? 3u : unsigned(cursor);
            label(q,42,328,character_text(character,entry,0),0x80ffff,22,true);
            for (unsigned line=1;line<=2;++line) {
                const auto detail = entry == 3 ? character_text(character,entry+line,0) : character_text(character,entry,line);
                label(q,42,350+line*22,detail,0xffffdf,16,true);
            }
        }
        if (page == Page::Name) render_name();
        else {
            const bool list = page == Page::Local || page == Page::Imported || page == Page::Slots;
            const bool train = page == Page::Training;
            const int count = int(rows.size()), spacing = list ? 28 : count > 9 ? 32 : count > 7 ? 38 : 40;
            const int first = list ? cursor / pageRows * pageRows : 0;
            const bool choosing = page == Page::Player || page == Page::Weapon;
            const int top = list ? 68 : page == Page::Details ? 144 : choosing ? 141 : train ? 84 : 252-count*spacing/2;
            if (page == Page::Details) {
                const auto& info = selected.info;
                label(q,98,73,player_name(info),0xffcf00,24,true);
                if (info.format != ReplayFormat::Invalid)
                    label(q,262,73,pilot(info.run)+"    "+ranks[info.run.difficulty],0x80ffff,22);
            }
            if (train) label(q,356,30,pilot(practice)+"    "+ranks[practice.difficulty],0x80ffff,19);
            const bool confirm = page == Page::Confirm || page == Page::SavePrompt || page == Page::Overwrite;
            if (confirm) {
                auto prompt = page == Page::SavePrompt ? "是否保存录像？" : page == Page::Overwrite ? "覆盖当前槽位？" : confirm_text;
                const auto x = page == Page::Confirm ? 116 : page == Page::SavePrompt ? 240 : 228;
                label(q,x,157,prompt,0x80ffff,23);
            }
            if (busy()) {
                auto n = session.progress();
                auto desc = session.preparing() ? "正在准备练习" : "正在定位关卡";
                label(q,120,125,desc,0xffffca,22);
                q.draw_box(120,180,520,185,0x303450);
                q.draw_box(120,180,120+int(n)*4,185,0x69ebff);
            }
            for (int i=first;i<std::min(first+pageRows,count);++i) {
                const auto& row=rows[i];
                const bool focus=i==cursor;
                int y=top+(i-first)*spacing;
                const bool wide = list || train;
                const auto ink = !row.enabled ? 0x656576 : focus ? 0xffcf00 : 0xc2bcd3;
                if (confirm) {
                    label(q, row.action == Action::Confirm ? 202 : 411, 253, row.key, ink, 26);
                    continue;
                }
                const bool detail = page == Page::Details && !row.value.empty();
                label(q,list?46:train||detail?76:choosing||page==Page::Difficulty?52:132,y,row.key,ink,list?19:count>9?21:24,list);
                if (!row.value.empty()) {
                    const int x = list ? 267 : train ? 228 : detail ? 300 : 375;
                    const int width = 614-x;
                    int units = 0;
                    for (unsigned char b : row.value) if (row.gbk || (b&192)!=128) units += (!row.gbk && b>127) ? 2 : 1;
                    int size = std::min(wide?19:22,width*10/std::max(1,units*6));
                    label(q,x,y,row.value,!row.enabled ? 0x606075 : focus ? 0x80ffff : 0x9696b8,size,row.gbk);
                }
            }
        }
    }
    if (!status.empty()) label(q,48,page == Page::Title ? 28 : 438,status,0xffdf92,16);
    q.set_default_font_size(16);
    auto invoke = [&](const MenuSceneRequest& r){return host.invoke(r);};
    draw_menu_scene_footer(2,page == Page::Title ? 2 : 463,false,true,invoke);
    draw_menu_scene_footer(534,2,true,true,invoke);
    q.header.high_refresh = host.high_refresh;
    q.header.fps_shown = 1;
    q.end_frame();
    ++host.frames;
    game.memory().reconcile();
}
}
