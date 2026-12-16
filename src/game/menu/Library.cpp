#include "storage/Preferences.hpp"
#include "storage/ReplayStore.hpp"
#include "game/session/GameHost.hpp"
#include "game/menu/Menu.hpp"
#include "game/training/Training.hpp"
#include "storage/UserData.hpp"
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
    for (const auto& path : thkkd::UserData(root).replays()) {
        auto info = replay::describe(from_root(path));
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
    if (selected.info.format == ReplayFormat::Invalid) status="无法识别录像格式";
}

void MenuController::save_slot() {
    std::array<char,8> nick{};
    if (name.empty()) name="PLAYER";
    std::copy(name.begin(),name.end(),nick.begin());
    status=session.write(from_root(slotPath(slot)),nick);
    if (status.empty()) {
        session.leave();
        home(w.menu.selection);
    }
}

void MenuController::begin_training() {
    practice.mode = GameMode::Training;
    if (preferences::saveTraining(root, practice)) host.saved(root + "/" + preferences::trainingFile);
    if (!session.record(practice)) {
        status=session.error();
        session.leave();
        host.returnToTitle();
    }
}

void MenuController::completed(std::string message, std::string replay) {
    reset_input();
    if (!message.empty()) {status=std::move(message);return;}
    if (replay.empty()) return;
    if (!thkkd::UserData::is_replay(replay)) {status="录像路径无效";return;}
    home(replay_index);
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
}

void MenuController::wait_for_stage() {
    push(Page::Busy);
}

void MenuController::finish_job(std::string message) {
    session.leave();
    host.returnToTitle();
    if (!trail.empty()) {
        const auto dest=trail.back();trail.pop_back();
        set_page(dest.page,dest.cursor);
    } else home(replay_index);
    scan();
    if (page==Page::Details) selected.info=replay::describe(from_root(selected.path));
    status=std::move(message);
    reset_input();
}

int MenuController::advance(unsigned micros) {
    using Clock=std::chrono::steady_clock;
    const auto end=Clock::now()+std::chrono::microseconds(micros);
    auto& input = session.input();
    input.clear();
    host.skip_pixels = true;
    do {
        if (!session.seek_frame()) {
            finish_job(session.error());
            return 0;
        }
        if (!session.seeking()) {
            const auto dest = trail.back();
            trail.pop_back();
            set_page(dest.page, dest.cursor);
            reset_input();
            return 0;
        }
    } while (Clock::now() < end);
    host.skip_pixels = false;
    return 0;
}
}
