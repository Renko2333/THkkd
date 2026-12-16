#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
enum class OceanLayer : std::uint32_t { Approach, FadeIn, OceanA, FadeToB, OceanB, FadeToA };

struct BackgroundState {
    using Scalar = std::uint64_t;
    using Tint = std::array<Scalar, 3>;
    struct Vortex {
        Scalar &angle, &turnPhase, &radiusPhase, &pulsePhase, &radius;
    };
    struct Camera {
        Scalar &followX, &x, &followY, &y, &altitude;
    };
    struct Wave {
        Scalar &angle, &offset;
    };
    struct Orbit {
        Scalar &x, &y, &angle;
    };

    std::array<std::uint32_t, 4> timeline{};
    std::array<Scalar, 5> path{};
    Position center;
    Tint pilotTint{}, spellTint{};

    Vortex vortex() { return {path[0], path[1], path[2], path[3], path[4]}; }
    Camera camera() { return {path[0], path[1], path[2], path[3], path[4]}; }
    Wave wave() { return {path[1], path[2]}; }
    Wave canalWave() { return {center.x, center.y}; }
    Orbit orbit() { return {path[2], path[3], path[4]}; }
    Position orbitOffset() const { return {path[2], path[3]}; }
    Scalar& scrollY(unsigned layer) { return path[layer]; }
    Scalar scrollY(unsigned layer) const { return path[layer]; }
    Scalar& oceanAngle() { return path[0]; }
    Scalar oceanAngle() const { return path[0]; }
    Scalar& depth() { return path[0]; }
    Scalar depth() const { return path[0]; }
    Scalar waveOffset() const { return path[2]; }
    Scalar canalWaveOffset() const { return center.y; }
    Scalar& radiusPhase() { return center.x; }
    Scalar& orbitPhase() { return center.y; }

    OceanLayer oceanLayer() const { return static_cast<OceanLayer>(timeline[0]); }
    std::uint32_t oceanTicks() const { return timeline[1]; }
    void beginOcean() { timeline[0] = unsigned(OceanLayer::Approach); }
    void fadeOcean(OceanLayer layer) {
        timeline[0] = unsigned(layer);
        timeline[1] = 255;
    }
    void holdOcean(OceanLayer layer) {
        timeline[0] = unsigned(layer);
        timeline[1] = 1920;
    }
    bool oceanElapsed() { return --timeline[1] == 0; }
    std::uint32_t& scrollX(unsigned layer) { return timeline[layer]; }
    std::uint32_t scrollX(unsigned layer) const { return timeline[layer]; }
    std::uint32_t& colorTicks() { return timeline[2]; }
    std::uint32_t& palette() { return timeline[3]; }
    std::uint32_t palette() const { return timeline[3]; }
};
}
