#pragma once
#include "simulation/background/Scenery.hpp"
#include <string_view>

namespace kaikeidou {
constexpr std::string_view sourcePath(Scenery image) {
    switch (image) {
    case Scenery::Title: return "dat/img/back/back000.jpg";
    case Scenery::Light: return "dat/img/back/back001.png";
    case Scenery::Bubble: return "dat/img/back/back002.png";
    case Scenery::ScrollBase: return "dat/img/back/back110.jpg";
    case Scenery::ScrollFirst: return "dat/img/back/back111.png";
    case Scenery::ScrollSecond: return "dat/img/back/back112.png";
    case Scenery::Ocean: return "dat/img/back/back210.jpg";
    case Scenery::OceanRing: return "dat/img/back/back211.png";
    case Scenery::StageThree: return "dat/img/back/back310.jpg";
    case Scenery::Whirlpool: return "dat/img/back/back311.png";
    case Scenery::Descent: return "dat/img/back/back400.jpg";
    case Scenery::WaveLeft: return "dat/img/back/back410.jpg";
    case Scenery::WaveRight: return "dat/img/back/back411.jpg";
    case Scenery::FloorLeft: return "dat/img/back/back500.jpg";
    case Scenery::FloorCenter: return "dat/img/back/back501.jpg";
    case Scenery::FloorRight: return "dat/img/back/back502.jpg";
    case Scenery::FloorEdge: return "dat/img/back/back503.jpg";
    case Scenery::Vortex: return "dat/img/back/back510.jpg";
    case Scenery::Foam: return "dat/img/back/back520.bmp";
    case Scenery::CanalCenter: return "dat/img/back/back600.png";
    case Scenery::CanalSide: return "dat/img/back/back601.png";
    case Scenery::Credits: return "dat/img/back/back610.jpg";
    case Scenery::Extra: return "dat/img/back/back700.png";
    case Scenery::ExtraPlane: return "dat/img/back/back701.bmp";
    case Scenery::Reimu: return "dat/img/back/back710.png";
    case Scenery::Sanae: return "dat/img/back/back711.png";
    case Scenery::Marisa: return "dat/img/back/back712.png";
    case Scenery::Count: break;
    }
    return {};
}
constexpr std::string_view sourcePath(VideoClip image) {
    switch (image) {
    case VideoClip::StageOne: return "dat/img/back/back100.wmv";
    case VideoClip::Approach: return "dat/img/back/back200.wmv";
    case VideoClip::Ocean: return "dat/img/back/back201.wmv";
    case VideoClip::StageThree: return "dat/img/back/back300.wmv";
    }
    return {};
}
}
