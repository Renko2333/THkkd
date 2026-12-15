#include "game/session/Runtime.hpp"
#include "core/runtime/OuterSceneBindings.hpp"
#include "game/replay/Checkpoint.hpp"
#include "core/stages/StageTitlePresentation.hpp"

namespace kaikeidou {

GameSession::Runtime::Runtime(const std::string& root, IPlatformBackend* backend, RenderQueue& queue,
                              DirectMotionState& input)
    : host(world, root, backend, queue, input), memory(world.random),
      view(world.references(), world.ex_vectors, world.fire.fire_lock, world.fire.replay_buttons,
           playback, world.savedata.bindings, world.scene.logical_input),
      gameplay(world.references(), view, memory, world.frame, world.scene, world.collision,
               host, host.math, 24, presentation) {
    world.prepare_frame(true);
    world.replay.allocations.push_back({0x2000000u, std::vector<std::uint8_t>(maxReplaySteps)});
    auto refs = world.references();
    bind_game_start_entry(memory, refs, world.gaps, world.replay, true);
    auto extra = outer_scene_extensions(refs, world.scene, world.collision, world.ending, world.assets,
                                        world.frame, true);
    for (auto& binding : extra) memory.bind_bytes(binding.address, binding.data, binding.size);
    bind_gameplay_hud_tail(memory, world.hud);
    memory.bind(0xb3e3e0, world.ex_vectors.data);
    host.memory = &memory;
    gameplay.move_player = [this] {
        move_player(host.direct_motion, memory, gameplay.physical, true, 24);
    };
    for (auto region : memory.regions()) memory.clear(region[0], region[1]);
    initialize_menu_replay_shared_cold(memory);
    world.music.current_track = ~0u;
    memory.reconcile();
    memory.seal();
}

GameSession::GameSession(const std::string& root, IPlatformBackend* backend, RenderQueue& queue, DirectMotionState& input)
    : runtime_(std::make_unique<Runtime>(root, backend, queue, input)),
      world_(runtime_->world), host_(runtime_->host) {}

GameSession::~GameSession() = default;

void GameSession::synchronize() {
    runtime_->memory.reconcile();
}

void GameSession::open_title(bool offer_save) {
    synchronize();
    return_and_initialize_menu_title(world_.menu, world_.scene.title, world_.resources, world_.music,
                                     world_.lifecycle.scene, world_.savedata, 24,
                                     runtime_->gameplay.title_return, offer_save);
    synchronize();
}

SessionState GameSession::state() const noexcept {
    if (!active_) return SessionState::Finished;
    switch (world_.lifecycle.scene) {
    case 0: return SessionState::Playing;
    case 1: return SessionState::Paused;
    case 2: case 3: case 5: return SessionState::Defeated;
    default: return SessionState::Cleared;
    }
}

bool GameSession::fail(const char* error) {
    error_ = error;
    return false;
}

void GameSession::reset_progress() {
    auto& m = runtime_->memory;
    m.word(0xb43110, 0);
    m.word(0xb43108, 0);
    m.word(0xb43c00, 0);
    m.word(0xb43c04, 0);
    m.word(0xa87f50, 0);
    m.word(0xa87f48, 0);
    m.word(0xa87f4c, 0);
    m.word(0xa78e2c, 0);
    m.clear(0xa71e08, 256 * 4);
    m.clear(0xa72208, 16 * 4);
    restart_requested_ = false;
    host_.direct_motion.reset_recording();
    host_.direct_motion.seek_motion(0);
    host_.reset_motion();
}

bool GameSession::init(unsigned stage) {
    auto& m = runtime_->memory;
    const auto& s = tape_.run;
    if (!active_) {
        active_ = true;
        host_.isolated = playing() || s.mode == GameMode::Training;
        runtime_->playback = playing();
        host_.music.start_session(training());
        if (host_.isolated) {
            previous_ = world_.savedata;
            previous_seed_ = host_.platform_seed;
            host_.platform_seed = GameHost::initial_seed;
        }
        world_.dialogue.word_a78e30 = 0;
        world_.meshes = {};
        world_.runtime.vectors = {};
        world_.runtime.effect_prefix = {};
        world_.ex_vectors = {};
        world_.hud.flash = {};
        m.reconcile();
    }
    reset_progress();
    const bool practice = s.mode == GameMode::Practice || (s.mode == GameMode::Training && stage != 7);
    if (host_.isolated) m.word(0xa7ebf8, s.matchless);
    m.word(0xa7e610, s.difficulty);
    m.word(0xa74c0c, s.character);
    m.word(0xa7e614, s.weapon);
    m.word(0xb3e2ec, stage);
    m.word(0xa87f30, stage == 7 ? s.challenge : stage);
    m.word(0xa7e618, practice);
    m.word(0xb43100, world_.replay.allocations.front().address);
    m.word(0xb4310c, playing());
    m.word(0xb43a08, playing() ? tape_.count : 0);
    m.word(0xb43a00, 0);
    m.word(0xb43a04, practice);
    m.word(0xb41215, 0);
    m.word(0xb43255, 0);
    m.word(0xa8ce58, 99);
    host_.reset_media();
    auto refs = world_.references();
    game_start_entry_detail::initialize(refs, m, 1, true, 24, host_.math, host_);
    m.word(0xa8ce58, 100);
    m.reconcile();
    last_stage_ = stage;
    return true;
}

void GameSession::allocate_checkpoints() {
    auto& points = tape_.checkpoints;
    points.resize(tape_.run.mode == GameMode::Story ? 6 : 1);
    for (auto& point : points) point.state.resize(checkpoint::stateBytes);
    captured_ = 0;
}

bool GameSession::snapshot() {
    if (captured_ == tape_.checkpoints.size()) return fail("录像关卡数量无效");
    auto& p = tape_.checkpoints[captured_];
    if (!checkpoint::capture(runtime_->memory, p)) return fail("无法记录关卡起点");
    ++captured_;
    p.platformSeed = host_.platform_seed;
    p.position = host_.position();
    last_stage_ = p.stage;
    return true;
}

bool GameSession::record(const RunSpec& run) {
    leave();
    error_.clear();
    tape_.run = run;
    tape_.format = ReplayFormat::Structured;
    allocate_checkpoints();
    if (!init(run.stage)) return false;
    if (run.mode == GameMode::Training) return start_section();
    return snapshot();
}

bool GameSession::play(const std::string& path, unsigned index) {
    leave();
    error_.clear();
    if (!load_replay(path, tape_, int(index))) return fail("录像格式或校验无效");
    input_ = InputSource::Replay;
    selected_ = index;
    auto& storage = world_.replay.allocations.front().bytes;
    std::copy(tape_.inputs.begin(), tape_.inputs.end(), storage.begin());
    host_.direct_motion.replay_entries = std::move(tape_.motion);
    if (tape_.format == ReplayFormat::Structured) return restore_start(false);

    const auto& start = tape_.run;
    const auto& prior = indexed_.run;
    if (start.mode == prior.mode && start.stage == prior.stage && start.challenge == prior.challenge &&
        start.difficulty == prior.difficulty && start.character == prior.character && start.weapon == prior.weapon &&
        tape_.lastStage == indexed_.lastStage && tape_.inputs == indexed_.inputs) {
        tape_.checkpoints = std::move(indexed_.checkpoints);
        captured_ = unsigned(tape_.checkpoints.size());
        tape_.checkpoints.resize(tape_.lastStage - start.stage + 1);
    } else {
        tape_.checkpoints.resize(tape_.lastStage - start.stage + 1);
        if (!init(start.stage) || !snapshot()) return false;
        if (!index) return true;
    }
    if (index < captured_) return restore_start(false);
    seeking_ = true;
    speed(true);
    if (captured_ > 1 || !active_) {
        selected_ = captured_ - 1;
        if (!restore_start(false)) return false;
        selected_ = index;
    }
    return true;
}

bool GameSession::seek_frame() {
    const auto cursor = world_.replay.cursor;
    if (complete() || !step() ||
        world_.replay.cursor != cursor + 1) return fail("录像未到达所选关卡");
    if (captured_ > selected_) {
        seeking_ = false;
        speed(false);
    }
    return true;
}

bool GameSession::restore_start(bool restart) {
    const auto& p = tape_.checkpoints[selected_];
    if (restart && world_.lifecycle.stage == p.stage) {
        reset_progress();
        last_stage_ = p.stage;
    } else if (!init(p.stage)) return false;
    auto& m = runtime_->memory;
    host_.music.restore(p.music, p.position.music != 0);
    checkpoint::restore(m, p);
    if (p.stage == 1 && world_.resources.integers[0] >= 2) host_.delete_graph(world_.resources.handles[2],0);
    if (world_.title.active && p.stage < stage_title_paths.size()) {
        auto path = stage_title_paths[p.stage];
        if (p.stage == 2 && world_.title.age) path = stage_title_animation_paths[((world_.title.age - 1) / 6) % 6];
        world_.title.graph_handle = host_.load_graph(path, 0);
    }
    host_.direct_motion.seek_motion(p.cursor);
    host_.platform_seed = p.platformSeed;
    host_.position(p.position);
    if (training()) host_.sync_video();
    else host_.sync_media();
    m.reconcile();
    return true;
}

void GameSession::leave() {
    speed(false);
    if (active_) {
        auto& m = runtime_->memory;
        if (host_.isolated) {
            world_.savedata = previous_;
            host_.platform_seed = previous_seed_;
            m.reconcile();
        }
        m.word(0xb4310c, 0);
        m.word(0xb43a08, 0);
        m.word(0xb43a00, 0);
        m.word(0xb43c00, 0);
        m.word(0xb41215, 0);
        m.word(0xa7e618, 0);
        m.word(0xa78e2c, 0);
        m.word(0xa87f48, 0);
        m.word(0xa87f4c, 0);
        host_.isolated = false;
        host_.direct_motion.replay_entries.clear();
        host_.direct_motion.reset_recording();
        host_.direct_motion.seek_motion(0);
    }
    runtime_->playback = false;
    host_.music.start_session(false);
    input_ = InputSource::Live;
    active_ = seeking_ = preparing_ = false;
    if (tape_.format == ReplayFormat::EightWay && captured_) {
        tape_.checkpoints.resize(captured_);
        indexed_ = std::move(tape_);
    }
    selected_ = captured_ = 0;
    tape_ = {};
}

void GameSession::speed(bool enabled) {
    if (enabled == speeding_) return;
    speeding_ = host_.silent = enabled;
    if (!enabled) {
        host_.skip_pixels = false;
        host_.reset_motion();
    }
    host_.sync_media(!seeking_ && !preparing_);
}

bool GameSession::after_frame() {
    if (world_.lifecycle.stage != last_stage_) {
        last_stage_ = world_.lifecycle.stage;
        if (!world_.scene.title.save_disabled && last_stage_ < 6 &&
            (!playing() || (tape_.format == ReplayFormat::EightWay && last_stage_ == captured_ &&
                            captured_ < tape_.checkpoints.size())) && !snapshot()) return false;
    }
    if (!playing() && world_.replay.cursor >= maxReplaySteps - 1)
        return fail("已达到单次录像的输入上限");
    return true;
}

bool GameSession::complete() const {
    return world_.replay.cursor + 1 >= tape_.count;
}

unsigned GameSession::progress() const {
    if (preparing_) {
        const auto& s = tape_.run;
        const auto& life = world_.lifecycle;
        const unsigned stages = s.stage == 5 && s.section == 3 ? 2 : s.section;
        const unsigned sections = life.part == 3 && s.stage == 5 ? 2 : life.part;
        const unsigned progress = sections * 10 + (life.part == s.section ? life.subphase : 0);
        return std::min(99u, progress * 100u / (stages * 10 + s.attack));
    }
    return tape_.count ? std::min(100u, (world_.replay.cursor + 1) * 100u / tape_.count) : 0;
}

std::string GameSession::write(const std::string& path, const std::array<char,8>& name) {
    auto& input = world_.replay.allocations.front().bytes;
    tape_.inputs.assign(input.begin(), input.begin() + world_.replay.cursor);
    tape_.inputs.push_back(0);
    tape_.motion = std::move(host_.direct_motion.recorded_entries);
    tape_.count = unsigned(tape_.inputs.size());
    tape_.checkpoints.resize(captured_);
    tape_.name = name;
    auto result = save_replay(path, tape_);
    if (!result.empty()) host_.direct_motion.recorded_entries = std::move(tape_.motion);
    if (result.empty()) host_.saved(path);
    return result;
}
}
