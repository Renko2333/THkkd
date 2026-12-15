#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>
namespace kaikeidou {
struct EntityPrevCoord {
    double x = 0.0, y = 0.0;
    std::uint32_t id = 0;
    std::uint32_t kind = 0;
    std::uint8_t valid = 0;
};

struct MotionTracker {
    bool has_prev_frame = false;
    std::uint32_t prev_scene = 0;
    std::uint32_t prev_stage = 0;
    EntityPrevCoord player{};
    std::array<EntityPrevCoord, 3000> bullets{};
    std::array<EntityPrevCoord, 80> enemies{};
    std::array<EntityPrevCoord, 100> items{};

    static std::pair<float, float> step_coord(EntityPrevCoord& prev, double x, double y, std::uint32_t id,
                                              std::uint32_t kind, bool continuous) noexcept {
        float dx = 0.0f, dy = 0.0f;
        if (continuous && prev.valid && prev.id == id && prev.kind == kind) {
            const double diff_x = x - prev.x;
            const double diff_y = y - prev.y;
            if (std::isfinite(diff_x) && std::isfinite(diff_y) && std::abs(diff_x) < 48.0 &&
                std::abs(diff_y) < 48.0) {
                dx = static_cast<float>(diff_x);
                dy = static_cast<float>(diff_y);
            }
        }
        prev.x = x;
        prev.y = y;
        prev.id = id;
        prev.kind = kind;
        prev.valid = 1;
        return {dx, dy};
    }

    void reset() noexcept {
        has_prev_frame = false;
        player = {};
        bullets.fill({});
        enemies.fill({});
        items.fill({});
    }
};
}
