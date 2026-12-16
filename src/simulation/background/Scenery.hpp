#pragma once
#include <cstdint>
namespace kaikeidou {
enum class Scenery : std::uint32_t {
    Title,
    Light,
    Bubble,
    ScrollBase,
    ScrollFirst,
    ScrollSecond,
    Ocean,
    OceanRing,
    StageThree,
    Whirlpool,
    Descent,
    WaveLeft,
    WaveRight,
    FloorLeft,
    FloorCenter,
    FloorRight,
    FloorEdge,
    Vortex,
    Foam,
    CanalCenter,
    CanalSide,
    Credits,
    Extra,
    ExtraPlane,
    Reimu,
    Sanae,
    Marisa,
    Count
};
enum class VideoClip { StageOne, Approach, Ocean, StageThree };
}
