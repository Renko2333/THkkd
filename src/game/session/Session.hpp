#pragma once
#include "game/session/GameHost.hpp"
#include "game/input/DirectInput.hpp"
#include "game/training/Archive.hpp"
#include "game/replay/Replay.hpp"

namespace kaikeidou {

class GameSession {
public:
    GameSession(const std::string& root, IPlatformBackend&, RenderQueue&, DirectInputBuffer&);
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;
    const GameState& world() const { return world_; }
    GameState& world() { return world_; }
    DirectInputBuffer& input() { return input_; }
    GameHost& host() { return host_; }
    bool step();
    void request_retry();
    bool can_retry() const;
    bool record(const RunSpec&);
    bool play(const std::string& path, unsigned index);
    void leave();
    void speed(bool enabled);
    std::string write(const std::string& path, const std::array<char, 8>& name);
    bool active() const { return active_; }
    bool training() const { return active_ && !playing() && tape_.run.mode == GameMode::Training; }
    SessionState state() const noexcept;
    bool can_save() const { return active_ && !playing() && captured_ && world_.replay.cursor; }
    bool playing() const { return world_.replay.playing(); }
    bool seeking() const { return seeking_; }
    bool seek_frame();
    bool speeding() const { return speeding_; }
    bool complete() const;
    const ReplayData& data() const { return tape_; }
    unsigned progress() const;
    const std::string& error() const { return error_; }

private:
    bool restore_start(bool restart);
    void allocate_checkpoints();
    void reset_progress();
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
    bool update_pause();
    void draw_pause();
    void showTrainingRetry();
    void enter_pause(bool finished);
    void count_attempt();
    bool retry();
    bool continue_game();
    bool restart_requested_ = false;
    ReplayData tape_;
    GameState world_;
    GameHost host_;
    DirectInputBuffer& input_;
    std::size_t nextMotion_ = 0;
    ReplayData indexed_;
    Progress previous_{};
    std::uint32_t previous_seed_ = 0;
    training::Archive entries_;
    unsigned captured_ = 0;
    unsigned selected_ = 0, last_stage_ = 0;
    bool active_ = false, seeking_ = false, speeding_ = false;
    std::string error_;
};
}
