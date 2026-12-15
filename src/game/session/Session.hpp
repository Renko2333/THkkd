#pragma once
#include "simulation/player/PlayerState.hpp"
#include "game/replay/Replay.hpp"
#include "core/frontend/SaveData.hpp"
#include "core/player/OptionsPool.hpp"
#include <memory>

namespace kaikeidou {
struct GameState;
class GameHost;
class IPlatformBackend;
class RenderQueue;

class GameSession {
public:
    GameSession(const std::string& root, IPlatformBackend&, RenderQueue&, DirectMotionState&);
    ~GameSession();
    GameState& world() { return world_; }
    GameHost& host() { return host_; }
    void open_title(bool offer_save);
    void synchronize();
    bool step();
    void request_retry();
    bool can_retry() const;
    bool record(const RunSpec&);
    bool play(const std::string& path, unsigned index);
    void leave();
    void speed(bool enabled);
    bool prepare_section();
    std::string write(const std::string& path, const std::array<char,8>& name);
    bool active() const { return active_; }
    bool training() const { return active_ && !playing() && tape_.run.mode == GameMode::Training; }
    SessionState state() const noexcept;
    bool can_save() const { return active_ && !playing() && captured_; }
    bool playing() const { return input_ == InputSource::Replay; }
    bool seeking() const { return seeking_; }
    bool seek_frame();
    bool preparing() const { return preparing_; }
    bool speeding() const { return speeding_; }
    bool complete() const;
    const ReplayData& data() const { return tape_; }
    unsigned progress() const;
    const std::string& error() const { return error_; }

private:
    bool restore_start(bool restart);
    void allocate_checkpoints();
    void reset_progress();
    void apply_resources();
    bool start_section();
    bool init(unsigned stage);
    void start_stage();
    bool snapshot();
    bool fail(const char*);
    bool after_frame();
    bool simulate();
    void sample_input();
    void play_effects();
    void run_ending();
    std::array<std::uint32_t,10> staff_{};
    bool update_pause();
    void draw_pause();
    void enter_pause(bool finished);
    void count_attempt();
    bool retry();
    bool continue_game();
    bool restart_requested_ = false;
    struct Runtime;
    ReplayData tape_;
    std::unique_ptr<Runtime> runtime_;
    GameState& world_;
    GameHost& host_;
    ReplayData indexed_;
    SaveData previous_{};
    std::uint32_t previous_seed_ = 0;
    PlayerState initial_player_{};
    OptionsPool initial_options_{};
    unsigned captured_ = 0;
    unsigned selected_ = 0, last_stage_ = 0;
    InputSource input_ = InputSource::Live;
    bool active_ = false, seeking_ = false, preparing_ = false, speeding_ = false;
    std::string error_;
};
}
