#include "runtime/replay/Replay.hpp"
#include "runtime/host/GameRunner.hpp"
#include "runtime/host/GameHost.hpp"
#include <filesystem>
#include <fstream>

namespace kaikeidou {

struct GameRunner::Impl {
    std::unique_ptr<GameState> world;
    std::unique_ptr<GameHost> platform;
    std::unique_ptr<CombinedGameHost> game;
};

GameRunner::GameRunner() : impl_(std::make_unique<Impl>()) {}
GameRunner::~GameRunner() { stop(); }

int GameRunner::start(const std::string& save_root, IPlatformBackend* backend) {
    stop();
    save_root_ = save_root;
    error_.clear();

    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(save_root) / "replay", ec);

    impl_->world = std::make_unique<GameState>();
    impl_->world->prepare_frame(true);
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
    if (result.kind != ApplicationStartupKind::entered_outer) {
        error_ = "Application startup did not reach menu";
        stop();
        return -1;
    }
    return 0;
}

void GameRunner::stop() {
    impl_->game.reset();
    impl_->platform.reset();
    impl_->world.reset();
    shared_render_queue().clear_graphs();
    shared_render_queue().begin_frame();
    shared_render_queue().end_frame();
    shared_direct_motion() = {};
}

int GameRunner::step() {
    if (!impl_->game) {
        error_ = "Game is not running";
        return -1;
    }
    auto result = impl_->game->step();
    if (result.kind == OuterSceneOutcomeKind::exit_requested) return 1;
    if (result.kind != OuterSceneOutcomeKind::completed) {
        error_ = "Unsupported game boundary at " + std::to_string(result.source);
        return -1;
    }
    return 0;
}

int GameRunner::restart_stage() {
    if (!impl_->game) return 0;
    auto& memory = impl_->game->memory();
    if (memory.word(0xa8ce58) != 100 || memory.word(0xa78e2c) != 1) return 0;
    memory.word(0xa87f50, 2);
    memory.word(0xa87f48, 2);
    memory.word(0xa87f4c, 0);
    memory.reconcile();
    return 1;
}

int GameRunner::open_replay(const std::string& rel_replay_path) {
    if (!impl_->game || !impl_->platform) {
        error_ = "Game is not running";
        return -1;
    }
    if (impl_->game->memory().word(0xa8ce58) == 0) {
        auto result = impl_->game->step();
        if (result.kind != OuterSceneOutcomeKind::completed) {
            error_ = "Replay bootstrap failed";
            return -1;
        }
    }
    unsigned recorded_mode;
    if (!replay_mode((std::filesystem::path(save_root_) / rel_replay_path).string(), recorded_mode)) {
        error_ = "录像格式或校验无效";
        return -1;
    }
    impl_->platform->replay_override = rel_replay_path;
    auto& memory = impl_->game->memory();
    memory.word(0xa7e618, recorded_mode == 2 ? 1 : 0);
    memory.word(0xb4310c, 1);
    memory.word(0xb43940, 0);
    memory.word(0xa8ce58, 99);
    memory.reconcile();
    auto result = impl_->game->step();
    impl_->platform->replay_override.clear();
    if (result.kind != OuterSceneOutcomeKind::completed) {
        error_ = "Replay initialization failed";
        return -1;
    }
    return 0;
}

DirectMotionState& GameRunner::motion() { return shared_direct_motion(); }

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
    return shared_direct_motion().buf;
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
