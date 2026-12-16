#include "game/replay/Replay.hpp"
#include "game/input/Bindings.hpp"
#include "game/session/GameRunner.hpp"
#include "game/session/GameHost.hpp"
#include <filesystem>
#include "game/menu/Menu.hpp"
#include "storage/UserData.hpp"
#include <chrono>

namespace kaikeidou {

struct GameRunner::Impl {
    RenderQueue queue;
    DirectMotionState input;
    std::unique_ptr<GameSession> session;
    std::unique_ptr<MenuController> menu;
};

GameRunner::GameRunner() : impl_(std::make_unique<Impl>()) {
}
GameRunner::~GameRunner() {
    stop();
}

int GameRunner::start(const std::string& save_root, IPlatformBackend& backend) {
    stop();
    reset_input();
    save_root_ = save_root;
    error_.clear();

    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::u8path(save_root) / "replay", ec);

    impl_->session = std::make_unique<GameSession>(save_root_, backend, impl_->queue, impl_->input);
    impl_->menu = std::make_unique<MenuController>(*impl_->session, save_root_);
    if (!impl_->session->host().loadProgress())
        impl_->menu->completed("进度文件读取失败，请导入有效存档。现有文件已保留。", {});
    set_high_refresh(settings()[Setting::Smooth] != 0);
    set_always_hitbox(settings()[Setting::Hitbox] != 0);
    return 0;
}

void GameRunner::stop() {
    impl_->menu.reset();
    impl_->session.reset();
    impl_->queue.clear_graphs();
    impl_->queue.begin_frame();
    impl_->queue.end_frame();
    impl_->input = {};
}

int GameRunner::step() {
    if (!impl_->session) {
        error_ = "Game is not running";
        return -1;
    }
    auto& run = *impl_->session;
    auto& w = run.world();
    if (!w.menu.outer_scene) {
        run.host().load_assets();
        run.open_title(false);
        impl_->menu->reset_input();
    }
    if (w.menu.outer_scene == 10 || w.menu.outer_scene == 16 || impl_->menu->busy()) return impl_->menu->frame();
    if (!run.step()) {
        error_ = run.error();
        return -1;
    }
    if (w.menu.outer_scene == 10 || w.menu.outer_scene == 16) {
        interrupt_transport();
        impl_->menu->returned(w.menu.outer_scene == 16);
        reset_input();
    }
    return 0;
}

int GameRunner::advance(unsigned micros) {
    if (impl_->menu->busy()) return impl_->menu->advance(micros);
    if (!fast_ || !impl_->session->playing()) return 0;
    auto& host = impl_->session->host();
    auto& run = *impl_->session;
    using Clock = std::chrono::steady_clock;
    const auto end = Clock::now() + std::chrono::microseconds(micros);
    run.speed(true);
    host.skip_pixels = true;
    int result = 0;
    do {
        result = step();
        if (result || impl_->session->world().stage.scene || run.complete() ||
            impl_->session->world().menu.outer_scene != 100) {
            interrupt_transport();
            break;
        }
    } while (Clock::now() < end);
    host.skip_pixels = false;
    return result;
}

bool GameRunner::can_import() const {
    return impl_->menu && !advancing() && !impl_->session->active() &&
           (impl_->session->world().menu.outer_scene == 10 || !impl_->session->world().menu.outer_scene);
}

bool GameRunner::advancing() const {
    return impl_->menu && impl_->menu->busy();
}
bool GameRunner::fast_forward() const {
    return fast_;
}
void GameRunner::interrupt_transport() {
    fast_ = false;
    if (impl_->session && !advancing()) impl_->session->speed(false);
}
RuntimeSettings& GameRunner::settings() {
    return impl_->menu->options;
}
DisplayOptions& GameRunner::display() {
    return impl_->menu->display;
}
unsigned GameRunner::settings_revision() const {
    return impl_->menu ? impl_->menu->revision : 0;
}

HostAction GameRunner::take_action(std::string& path) {
    if (!impl_->menu) return HostAction::None;
    auto action = impl_->menu->action;
    impl_->menu->action = HostAction::None;
    if (action == HostAction::ExportSaves || action == HostAction::ImportSaves) {
        const auto saved = impl_->session->host().flushProgress();
        if (!saved && action == HostAction::ExportSaves) {
            impl_->menu->completed("无法读取最新存档", {});
            return HostAction::None;
        }
    }
    if (action != HostAction::None) path = impl_->menu->file;
    return action;
}

void GameRunner::complete_action(std::string message, std::string replay) {
    if (!impl_->menu) return;
    if (!impl_->session->world().menu.outer_scene && step() != 0) return;
    impl_->menu->completed(std::move(message), std::move(replay));
}

void GameRunner::restart_stage() {
    if (impl_->session) impl_->session->request_retry();
}

unsigned GameRunner::input_scene() const noexcept {
    if (!impl_->session || advancing()) return 0;
    const auto& w = impl_->session->world();
    if (w.menu.outer_scene != 100) return 0;
    const unsigned live = w.stage.scene == 0            ? (w.dialogue.fields.line ? Dialogue : Gameplay)
                          : impl_->session->can_retry() ? Paused
                                                        : 0u;
    return live | (w.replay.mode ? Replay : 0u);
}

void GameRunner::map_input(unsigned& buttons) {
    impl_->menu->map_input(direct_input().keys, buttons);
}

void GameRunner::reset_input() noexcept {
    confirm_held_ = dialogue_advance_ = restart_held_ = false;
    interrupt_transport();
    if (impl_->menu) impl_->menu->reset_input();
}

void GameRunner::route_input(unsigned buttons, bool release_confirm, unsigned scene) {
    auto& input = direct_input();
    auto& keys = input.keys;
    if (scene & Paused) {
        keys[45] = 0;
        buttons &= ~2u;
        if (buttons & 512u) keys[19] = 1;
    }
    if (scene & Replay) {
        fast_ = (scene & (Gameplay | Dialogue)) && (keys[29] || (buttons & 256u)) && !keys[1] && !(buttons & 8u);
        if (!fast_ && impl_->session->speeding() && !advancing()) impl_->session->speed(false);
        if (scene & (Gameplay | Dialogue)) {
            auto pause = keys[1];
            keys.fill(0);
            keys[1] = pause;
            buttons &= 8u;
        }
    }
    buttons &= 511u;
    if (keys[19] && !restart_held_) restart_stage();
    restart_held_ = keys[19] != 0;
    const bool confirm = keys[44] || (!release_confirm && (buttons & 1u));
    if ((scene & Dialogue) && !(scene & Replay)) {
        const bool skip = keys[29] || (buttons & (1u << 8));
        keys[29] = 0;
        dialogue_advance_ = (confirm && !confirm_held_) || (skip && !dialogue_advance_);
        buttons &= ~(1u << 8);
        if (dialogue_advance_) buttons |= 1u << 8;
    } else
        dialogue_advance_ = false;
    confirm_held_ = confirm;
    if (release_confirm) buttons &= ~1u;
    input.pad_state = 0;
    if (!buttons) return;
    static constexpr std::uint8_t binding[] = {4, 5, 6, 7, 2, 3, 0, 1, 8};
    for (unsigned i = 0; buttons; ++i, buttons >>= 1) {
        if (buttons & 1u) input.pad_state |= 1u << logicalBindings[binding[i]];
    }
}

int GameRunner::open_replay(const std::string& path, unsigned stageIndex) {
    if (!impl_->session || !thkkd::UserData::is_replay(path)) {
        error_ = "录像路径无效";
        return -1;
    }
    if (!impl_->session->world().menu.outer_scene && step() != 0) return -1;
    reset_input();
    if (!impl_->session->play((std::filesystem::u8path(save_root_) / std::filesystem::u8path(path)).u8string(),
                              stageIndex)) {
        error_ = impl_->session->error();
        return -1;
    }
    if (impl_->session->seeking()) impl_->menu->wait_for_stage();
    return 0;
}

bool GameRunner::is_running() const noexcept {
    return impl_->session != nullptr;
}

const GameState& GameRunner::world() const noexcept {
    return impl_->session->world();
}

void GameRunner::set_high_refresh(bool enabled) {
    high_refresh_ = enabled;
    impl_->queue.header.high_refresh = enabled ? 1u : 0u;
    if (impl_->session) impl_->session->host().high_refresh = enabled;
}

void GameRunner::set_always_hitbox(bool enabled) {
    always_hitbox_ = enabled;
    if (impl_->session) impl_->session->host().always_hitbox = enabled;
}

bool GameRunner::always_hitbox() const noexcept {
    return always_hitbox_;
}
bool GameRunner::high_refresh() const noexcept {
    return high_refresh_;
}

const RenderFrameHeader& GameRunner::render_header() const noexcept {
    return impl_->queue.header;
}

const RenderQueue& GameRunner::render_queue() const noexcept {
    return impl_->queue;
}

DirectInputBuffer& GameRunner::direct_input() noexcept {
    return impl_->input.buf;
}

void GameRunner::set_graph_meta(std::uint32_t handle, std::uint32_t tex_id, float w, float h, float u0, float v0,
                                float du, float dv, bool has_alpha, bool is_video) {
    impl_->queue.set_graph_meta(handle, tex_id, w, h, u0, v0, du, dv, has_alpha ? 1u : 0u, is_video ? 1u : 0u);
}

void GameRunner::remove_graph_meta(std::uint32_t handle) {
    impl_->queue.remove_graph_meta(handle);
}

void GameRunner::clear_graphs() {
    impl_->queue.clear_graphs();
}

} // namespace kaikeidou
