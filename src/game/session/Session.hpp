#pragma once
#include "game/replay/Replay.hpp"
#include "core/frontend/SaveData.hpp"
#include "core/player/OptionsPool.hpp"

namespace kaikeidou {
struct GameState;
class GameHost;
class CombinedGameHost;

class GameSession {
public:
    GameSession(GameState&, GameHost&, CombinedGameHost&);
    bool record(const RunSpec&);
    bool play(const std::string& path, unsigned index);
    void leave();
    bool after_frame(bool was_paused);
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
    bool snapshot();
    bool fail(const char*);
    GameState& world_;
    GameHost& host_;
    CombinedGameHost& game_;
    ReplayData tape_;
    ReplayData indexed_;
    SaveData previous_{};
    std::uint32_t previous_seed_ = 0;
    ObjectRecord<240> initial_player_{};
    OptionsPool initial_options_{};
    unsigned captured_ = 0;
    unsigned selected_ = 0, last_stage_ = 0;
    InputSource input_ = InputSource::Live;
    bool active_ = false, seeking_ = false, preparing_ = false, speeding_ = false;
    std::string error_;
};
}
