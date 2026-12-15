#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "GameState.hpp"
#include "core/math/GameMath.hpp"
#include "core/runtime/GameplayHostContext.hpp"
namespace kaikeidou {
class GamePlatformServices : public MenuScenePlatform,
                             public SaveIO,
                             public StageBackgroundServices,
                             public MusicPresentationServices {
protected:
    using U = std::uint32_t;
    using Q = std::uint64_t;
    GameState& world_;
    MenuScenePlatformResult api(U n, std::vector<U> a = {}, std::vector<std::string_view> t = {}) {
        return invoke(MenuSceneRequest{static_cast<MenuSceneApi>(n), std::move(a), std::move(t), {}});
    }
    static std::int32_t signed32(U v) { return static_cast<std::int32_t>(v); }

public:
    GameStartEntryMemory* memory = nullptr;
    RecoveredGameMath math;
    explicit GamePlatformServices(GameState& w) : world_(w) {}
    virtual MenuScenePlatformResult invoke(const MenuSceneRequest&) override = 0;
    SaveIO& savedata_io() override { return *this; }
    std::int32_t delete_graph(U h, U f) override { return signed32(api(0x403e20, {h, f}).eax); }
    U load_graph(std::string_view p, U f) override { return api(0x43c090, {f}, {p}).eax; }
    U platform_random(U n) override { return api(0x466760, {n}).eax; }
    std::int32_t movie_seek(U h, U p) override { return signed32(api(0x406770, {h, p}).eax); }
    std::int32_t movie_play(U h, U m, U f) override { return signed32(api(0x406690, {h, m, f}).eax); }
    std::int32_t movie_pause(U h, U f) override { return signed32(api(0x406700, {h, f}).eax); }
    std::int32_t set_viewport_matrix(const std::array<U, 16>& m) override {
        return signed32(api(0x40a9a0, std::vector<U>(m.begin(), m.end())).eax);
    }
    std::int32_t set_create_sound_data_type(U n) override { return signed32(api(0x43e0d0, {n}).eax); }
    std::int32_t stop_sound(U h) override { return signed32(api(0x440240, {h}).eax); }
    std::int32_t delete_sound(U h, U f) override { return signed32(api(0x43e010, {h, f}).eax); }
    std::int32_t load_sound(std::string_view p, U n, U h) override {
        return signed32(api(0x4434d0, {n, h}, {p}).eax);
    }
    std::int32_t set_volume(U v, U h) override { return signed32(api(0x43fd40, {v, h}).eax); }
    std::int32_t play_sound(U h, U m, U f) override { return signed32(api(0x4425f0, {h, m, f}).eax); }
    U physical_input_count(U binding) const override { return world_.scene.logical_input[binding]; }
    int input_count(U binding) const {
        if (!world_.replay.mode) return signed32(physical_input_count(binding));
        const auto bit = binding == 11 ? 7u : binding;
        return (world_.fire.replay_buttons >> bit) & 1u;
    }
    U text_width(U font, std::string_view text) { return api(0x437c20, {font}, {text}).eax; }
};
}
