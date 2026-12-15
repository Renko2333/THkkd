#pragma once
#include "presentation/render/RenderQueue.hpp"
#include <string_view>
namespace kaikeidou {
inline void drawAttribution(RenderQueue& queue, int linkY = -1) {
    constexpr std::string_view site = "http://rgbxyz.org/th_kaikeidou/top.html";
    constexpr std::string_view label = "东方二次创作";
    queue.set_blend(1, 128);
    if (linkY >= 0) queue.draw_string(2, linkY, site.data(), site.size(), 0xffffff, 0, 0, 0, true);
    queue.draw_string(534, 2, label.data(), label.size(), 0xffffff, 0, 0, 0, true);
    queue.set_blend(0, 255);
}
}
