#include "runtime/host/GameHost.hpp"
#include "runtime/menu/Menu.hpp"
#include "runtime/training/Training.hpp"
#include "runtime/storage/UserData.hpp"
#include <chrono>
#include <filesystem>

namespace kaikeidou {
namespace {
namespace fs = std::filesystem;
std::string slotPath(int n) {
    return "replay/thkkd" + std::string(n<10?"0":"") + std::to_string(n) + ".rpy";
}
}

std::string MenuController::from_root(const std::string& path) const {
    return (fs::u8path(root) / fs::u8path(path)).u8string();
}

void MenuController::scan() {
    local.assign(13,{});
    imported.clear();
    pending.clear();
    for (const auto& path : thkkd::UserData(root).replays()) {
        auto info = describe_replay(from_root(path));
        if (info.format == ReplayFormat::Legacy) pending.push_back(path);
        if (path.size()==18 && path.find("replay/thkkd")==0 && path[12]>='0' && path[12]<='1' &&
            path[13]>='0' && path[13]<='9') {
            const int id=(path[12]-'0')*10+path[13]-'0';
            if (id<13 && path==slotPath(id)) { local[id]={path,info};continue; }
        }
        imported.push_back({path,info});
    }
}

void MenuController::open_film(int item) {
    selected = (page==Page::Imported?imported:local).at(item);
    push(Page::Details);
    if (selected.info.format == ReplayFormat::OldTouch) status="旧版触控录像仅支持导出";
    if (selected.info.format == ReplayFormat::Invalid) status="无法识别录像格式";
}

void MenuController::save_slot() {
    std::array<char,8> nick{};
    if (name.empty()) name="PLAYER";
    std::copy(name.begin(),name.end(),nick.begin());
    status=session.write(from_root(slotPath(slot)),nick);
    if (status.empty()) {
        session.leave();
        home(w.menu.main_selected);
    }
}

void MenuController::begin_training() {
    practice.mode = GameMode::Training;
    if (save_training(root,practice)) host.saved(root + "/training.ini");
    if (!session.record(practice)) {
        status=session.error();
        session.leave();
    } else if (session.preparing()) push(Page::Busy);
}

void MenuController::completed(std::string message, std::string replay) {
    reset_input();
    if (!message.empty()) {status=std::move(message);return;}
    if (replay.empty()) return;
    if (!thkkd::UserData::is_replay(replay)) {status="录像路径无效";return;}
    home(5);
    scan();
    auto slot = std::find_if(local.begin(),local.end(),[&](const Film& f){return f.path==replay;});
    if (slot != local.end()) {
        push(Page::Replay);
        push(Page::Local,int(slot-local.begin()));
        open_film(cursor);
        return;
    }
    push(Page::Replay,1);
    auto it=std::find_if(imported.begin(),imported.end(),[&](const Film& f){return f.path==replay;});
    if (it==imported.end()) {status="找不到导入的录像";return;}
    push(Page::Imported,int(it-imported.begin()));
    open_film(cursor);
    if (selected.info.format==ReplayFormat::Legacy) convert({replay},false);
}

void MenuController::restored(std::vector<std::string> paths) {
    home(5);
    push(Page::Replay);
    scan();
    if (paths.empty()) status = "导入完成";
    else convert(std::move(paths),false);
}

void MenuController::convert(std::vector<std::string> paths, bool preserve) {
    if (preserve) {
        for (const auto& path : paths) {
            status = preserve_original(from_root(path));
            if (!status.empty()) return;
        }
        host.saved(root + "/replay-originals");
    }
    pending=std::move(paths);
    converting=0;
    push(Page::Busy);
    if (!next_conversion()) finish_job(session.error());
}

bool MenuController::next_conversion() {
    return session.play(from_root(pending[converting]),0,true);
}

void MenuController::finish_job(std::string message) {
    session.leave();
    return_and_initialize_menu_title(w.menu,w.scene.title,w.resources,w.music,w.lifecycle.scene,
                                     w.savedata,24,game.gameplay_context().title_return,false);
    game.memory().reconcile();
    if (!trail.empty()) {
        const auto dest=trail.back();trail.pop_back();
        set_page(dest.page,dest.cursor);
    } else home(5);
    scan();
    if (page==Page::Details) selected.info=describe_replay(from_root(selected.path));
    status=std::move(message);
    reset_input();
}

int MenuController::advance(unsigned micros) {
    using Clock=std::chrono::steady_clock;
    const auto end=Clock::now()+std::chrono::microseconds(micros);
    if (session.preparing()) {
        host.skip_pixels=true;
        do {
            if (!session.prepare_section()) {finish_job(session.error());return 0;}
            if (!session.preparing()) {
                const auto dest=trail.back();
                trail.pop_back();
                set_page(dest.page,dest.cursor);
                return 0;
            }
        } while (Clock::now()<end);
        host.skip_pixels=false;
        return 0;
    }
    if (!session.converting()) return 0;
    auto& input=host.direct_motion.buf;
    input.keys.fill(0);
    input.pad_state=0;
    host.skip_pixels=true;
    while (!session.complete() && Clock::now()<end) {
        const auto cursorBefore=w.replay.cursor;
        auto result=game.step();
        if (result.kind!=OuterSceneOutcomeKind::completed || w.replay.cursor!=cursorBefore+1 ||
            !session.after_frame(false)) {
            finish_job("录像未能完整推进，原文件已保留");
            return 0;
        }
    }
    host.skip_pixels=false;
    if (session.complete()) {
        auto error=session.write(from_root(pending[converting]),session.data().name);
        if (!error.empty()) finish_job(error);
        else if (++converting==pending.size()) finish_job("转换完成");
        else if (!next_conversion()) finish_job(session.error());
    }
    return 0;
}
}
