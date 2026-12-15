#include "runtime/replay/Replay.hpp"
#include "runtime/host/GameRunner.hpp"
#include "runtime/host/GameHost.hpp"
#include <filesystem>
#include "runtime/menu/Menu.hpp"
#include "runtime/storage/UserData.hpp"
#include <chrono>

namespace kaikeidou {
namespace {
constexpr unsigned logical[]{1,2,3,0,5,4,11,13,6};
}

struct GameRunner::Impl {
    std::unique_ptr<GameState> world;
    std::unique_ptr<GameHost> platform;
    std::unique_ptr<CombinedGameHost> game;
    std::unique_ptr<ReplaySession> session;
    std::unique_ptr<MenuController> menu;
};

GameRunner::GameRunner() : impl_(std::make_unique<Impl>()) {}
GameRunner::~GameRunner() { stop(); }

int GameRunner::start(const std::string& save_root, IPlatformBackend* backend) {
    stop();
    reset_input();
    save_root_ = save_root;
    error_.clear();

    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::u8path(save_root) / "replay", ec);

    impl_->world = std::make_unique<GameState>();
    impl_->world->prepare_frame(true);
    impl_->world->replay.allocations.push_back({0x2000000u, std::vector<std::uint8_t>(maxReplaySteps)});
    impl_->platform = std::make_unique<GameHost>(*impl_->world, save_root_, backend);
    impl_->platform->high_refresh = high_refresh_;
    impl_->platform->always_hitbox = always_hitbox_;
    shared_render_queue().header.high_refresh = high_refresh_ ? 1u : 0u;

    impl_->game = std::make_unique<CombinedGameHost>(
        impl_->world->combined_refs(),
        impl_->platform->combined_platform(),
        true, 24, impl_->platform->math);
    impl_->platform->memory = &impl_->game->memory();
    impl_->world->initialize(*impl_->game, true);

    auto result = impl_->game->begin_application();
    for (auto handle : result.open_config_handles) impl_->platform->close_config(handle);
    if (result.kind != ApplicationStartupKind::entered_outer) {
        error_ = "Application startup did not reach menu";
        stop();
        return -1;
    }
    impl_->session = std::make_unique<ReplaySession>(*impl_->world, *impl_->platform, *impl_->game);
    impl_->menu = std::make_unique<MenuController>(*impl_->world, *impl_->platform, *impl_->game, *impl_->session, save_root_);
    set_high_refresh(settings()[Setting::Smooth] != 0);
    set_always_hitbox(settings()[Setting::Hitbox] != 0);
    return 0;
}

void GameRunner::stop() {
    impl_->menu.reset();
    impl_->session.reset();
    impl_->game.reset();
    impl_->platform.reset();
    impl_->world.reset();
    shared_render_queue().clear_graphs();
    shared_render_queue().begin_frame();
    shared_render_queue().end_frame();
    direct_motion_state = {};
}

int GameRunner::step() {
    if (!impl_->game) {
        error_ = "Game is not running";
        return -1;
    }
    auto& w = *impl_->world;
    auto& run = *impl_->session;
    auto scene = w.menu.outer_scene;
    if (scene == 10 || scene == 16 || impl_->menu->busy()) return impl_->menu->frame();
    if (scene == 99) {
        RunSpec spec;
        spec.difficulty = w.menu.difficulty;
        spec.character = w.resources.character;
        spec.weapon = w.scene.selection.weapon;
        spec.stage = w.resources.stage;
        spec.challenge = spec.stage == 7 ? w.scene.selection.practice_selected : 0;
        spec.mode = spec.stage == 7 ? RunMode::Omniverse : spec.stage == 6 ? RunMode::Extra :
                    w.menu.game_mode ? RunMode::Practice : RunMode::Story;
        spec.matchless = spec.mode == RunMode::Practice && w.savedata.options[0];
        reset_input();
        if (!run.record(spec)) { error_ = run.error(); return -1; }
        return 0;
    }
    const bool paused = scene == 100 && w.lifecycle.scene != 0;
    auto step_menu = [&]() {
        auto& keys = direct_input().keys;
        const auto escape = keys[1], cancel = keys[45];
        if (escape || (direct_input().pad_state & (1u << logical[7]))) keys[45] = 1;
        keys[1] = 0;
        auto result = impl_->game->step();
        keys[1] = escape;
        keys[45] = cancel;
        return result;
    };
    auto result = scene >= 11 && scene <= 17 ? step_menu() : impl_->game->step();
    if (result.kind == OuterSceneOutcomeKind::exit_requested) return 1;
    if (result.kind != OuterSceneOutcomeKind::completed) {
        error_ = "Unsupported game boundary at " + std::to_string(result.source);
        return -1;
    }
    if (!scene) {
        for (unsigned i = 0; i < std::size(logical); ++i) impl_->game->memory().word(0xa733dc + 4 * i, logical[i]);
        impl_->menu->reset_input();
    }
    if (scene == 100 && (paused || !run.playing()) && !run.after_frame(paused)) { error_ = run.error(); return -1; }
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
    auto& host = *impl_->platform;
    auto& run = *impl_->session;
    using Clock = std::chrono::steady_clock;
    const auto end = Clock::now() + std::chrono::microseconds(micros);
    run.speed(true);
    host.skip_pixels = true;
    int result = 0;
    do {
        result = step();
        if (result || impl_->world->lifecycle.scene || run.complete() ||
            impl_->world->menu.outer_scene != 100) {
            interrupt_transport();
            break;
        }
    } while (Clock::now() < end);
    host.skip_pixels = false;
    return result;
}

bool GameRunner::can_import() const {
    return impl_->menu && !advancing() && !impl_->session->active() &&
        (impl_->world->menu.outer_scene == 10 || !impl_->world->menu.outer_scene);
}

bool GameRunner::advancing() const { return impl_->menu && impl_->menu->busy(); }
bool GameRunner::fast_forward() const { return fast_; }
void GameRunner::interrupt_transport() {
    fast_ = false;
    if (impl_->session && !advancing()) impl_->session->speed(false);
}
RuntimeSettings& GameRunner::settings() { return impl_->menu->options; }
DisplayOptions& GameRunner::display() { return impl_->menu->display; }
unsigned GameRunner::settings_revision() const { return impl_->menu ? impl_->menu->revision : 0; }

HostAction GameRunner::take_action(std::string& path) {
    if (!impl_->menu) return HostAction::None;
    auto action = impl_->menu->action;
    impl_->menu->action = HostAction::None;
    if (action != HostAction::None) path = impl_->menu->file;
    return action;
}

void GameRunner::complete_action(std::string message, std::string replay) {
    if (!impl_->menu) return;
    if (!impl_->world->menu.outer_scene && step() != 0) return;
    impl_->menu->completed(std::move(message), std::move(replay));
}

void GameRunner::restored(std::vector<std::string> legacy) {
    if (!impl_->menu || (!impl_->world->menu.outer_scene && step() != 0)) return;
    impl_->menu->restored(std::move(legacy));
}

void GameRunner::restart_stage() {
    if (!impl_->game) return;
    auto& memory = impl_->game->memory();
    if (memory.word(0xa8ce58) != 100 || memory.word(0xa78e2c) != 1) return;
    direct_motion_state.reset_recording();
    memory.word(0xa87f50, 2);
    memory.word(0xa87f48, 2);
    memory.word(0xa87f4c, 0);
    memory.reconcile();
}

unsigned GameRunner::input_scene() const noexcept {
    if (!impl_->world || advancing()) return 0;
    const auto& w = *impl_->world;
    if (w.menu.outer_scene != 100) return 0;
    const unsigned live = w.lifecycle.scene == 0 ? (w.fire.fire_lock ? Dialogue : Gameplay) : 0u;
    return live | (w.replay.mode ? Replay : 0u);
}

void GameRunner::map_input(unsigned& buttons) {
    if (!impl_->menu) return;
    if (impl_->world->menu.outer_scene == 100 && !advancing()) {
        if (!impl_->world->lifecycle.scene) impl_->menu->mapping.apply(direct_input().keys, buttons);
        else {
            auto& keys = direct_input().keys;
            keys[19] = keys[settings().keyboard[9]];
            if (buttons & (1u << settings().pad[9])) keys[19] = 1;
        }
    } else impl_->menu->pad(buttons);
}

void GameRunner::reset_input() noexcept {
    confirm_held_ = dialogue_advance_ = restart_held_ = false;
    interrupt_transport();
    if (impl_->menu) impl_->menu->reset_input();
}

void GameRunner::route_input(unsigned buttons, bool release_confirm, unsigned scene) {
    auto& input = direct_input();
    auto& keys = input.keys;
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
    } else dialogue_advance_ = false;
    confirm_held_ = confirm;
    if (release_confirm) buttons &= ~1u;
    input.pad_state = 0;
    if (!buttons) return;
    static constexpr std::uint8_t binding[] = {4, 5, 6, 7, 2, 3, 0, 1, 8};
    for (unsigned i = 0; buttons; ++i, buttons >>= 1) {
        if (buttons & 1u) input.pad_state |= 1u << logical[binding[i]];
    }
}

int GameRunner::open_replay(const std::string& path, unsigned stageIndex) {
    if (!impl_->game || !thkkd::UserData::is_replay(path)) {
        error_ = "录像路径无效";
        return -1;
    }
    if (!impl_->world->menu.outer_scene && step() != 0) return -1;
    reset_input();
    if (!impl_->session->play((std::filesystem::u8path(save_root_) / std::filesystem::u8path(path)).u8string(),
                             stageIndex, false)) {
        error_ = impl_->session->error();
        return -1;
    }
    return 0;
}


bool GameRunner::is_running() const noexcept { return impl_->game != nullptr; }

std::uint32_t GameRunner::read_word(std::uint32_t address) const {
    if (!impl_->game) return 0u;
    std::uint8_t b[4]{};
    if (!impl_->game->memory().read_into(address, b, 4)) return 0u;
    return std::uint32_t(b[0]) | (std::uint32_t(b[1]) << 8) |
           (std::uint32_t(b[2]) << 16) | (std::uint32_t(b[3]) << 24);
}

void GameRunner::set_high_refresh(bool enabled) {
    high_refresh_ = enabled;
    shared_render_queue().header.high_refresh = enabled ? 1u : 0u;
    if (impl_->platform) impl_->platform->high_refresh = enabled;
}

void GameRunner::set_always_hitbox(bool enabled) {
    always_hitbox_ = enabled;
    if (impl_->platform) impl_->platform->always_hitbox = enabled;
}

bool GameRunner::always_hitbox() const noexcept { return always_hitbox_; }
bool GameRunner::high_refresh() const noexcept { return high_refresh_; }

const RenderFrameHeader& GameRunner::render_header() const noexcept {
    return shared_render_queue().header;
}

const RenderQueue& GameRunner::render_queue() const noexcept {
    return shared_render_queue();
}

DirectInputBuffer& GameRunner::direct_input() noexcept {
    return direct_motion_state.buf;
}

void GameRunner::set_graph_meta(std::uint32_t handle, std::uint32_t tex_id,
                                float w, float h, float u0, float v0, float du, float dv,
                                bool has_alpha, bool is_video) {
    shared_render_queue().set_graph_meta(handle, tex_id, w, h, u0, v0, du, dv,
                                         has_alpha ? 1u : 0u, is_video ? 1u : 0u);
}

void GameRunner::remove_graph_meta(std::uint32_t handle) {
    shared_render_queue().remove_graph_meta(handle);
}

void GameRunner::clear_graphs() {
    shared_render_queue().clear_graphs();
}

} // namespace kaikeidou
