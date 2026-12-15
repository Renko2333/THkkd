#pragma once
#include "runtime/host/PlatformBackend.hpp"
#include "runtime/menu/Settings.hpp"
#include "runtime/input/DirectInput.hpp"
#include "runtime/render/RenderQueue.hpp"
#include <cstdint>
#include <memory>
#include <string>

namespace kaikeidou {

struct GameState;

class GameRunner {
public:
    GameRunner();
    ~GameRunner();

    int start(const std::string& save_root, IPlatformBackend* backend);
    void stop();
    int step();
    int advance(unsigned micros);
    bool advancing() const;
    bool can_import() const;
    bool fast_forward() const;
    void interrupt_transport();
    void map_input(unsigned& buttons);
    RuntimeSettings& settings();
    DisplayOptions& display();
    unsigned settings_revision() const;
    HostAction take_action(std::string& path);
    void restored(std::vector<std::string> legacy);
    void complete_action(std::string message, std::string replay = {});
    enum Scene : unsigned { Gameplay = 1, Dialogue = 2, Replay = 4, Paused = 8 };
    unsigned input_scene() const noexcept;
    void route_input(unsigned buttons, bool release_confirm, unsigned scene);
    void reset_input() noexcept;
    int open_replay(const std::string& rel_replay_path, unsigned stageIndex = 0);

    bool is_running() const noexcept;
    const GameState& world() const noexcept;
    void set_high_refresh(bool enabled);
    void set_always_hitbox(bool enabled);
    bool always_hitbox() const noexcept;
    bool high_refresh() const noexcept;

    const RenderFrameHeader& render_header() const noexcept;
    const RenderQueue& render_queue() const noexcept;
    DirectInputBuffer& direct_input() noexcept;
    void set_graph_meta(std::uint32_t handle, std::uint32_t tex_id,
                        float w, float h, float u0, float v0, float du, float dv,
                        bool has_alpha, bool is_video);
    void remove_graph_meta(std::uint32_t handle);
    void clear_graphs();

    const std::string& last_error() const noexcept { return error_; }

private:
    void restart_stage();
    struct Impl;
    std::unique_ptr<Impl> impl_;
    std::string save_root_;
    std::string error_;
    bool confirm_held_ = false, dialogue_advance_ = false, restart_held_ = false;
    bool high_refresh_ = false;
    bool fast_ = false;
    bool always_hitbox_ = false;
};

} // namespace kaikeidou
