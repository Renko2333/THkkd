#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct MeshVertex {
    std::uint32_t x = 0, y = 0, z = 0;
    std::uint8_t blue = 0, green = 0, red = 0, alpha = 0;
    std::uint32_t u = 0, v = 0;
};
struct MeshRow {
    std::uint32_t centerX = 0, centerY = 0, depth = 0;
    std::array<MeshVertex, 6> vertices{};
};
enum class MeshPlane : std::uint32_t { Billboard, Wall, Floor };
struct BackgroundMesh {
    MeshPlane plane = MeshPlane::Billboard;
    std::uint32_t texture = 0, textureSize = 0;
    std::uint32_t left = 0, right = 0, top = 0, bottom = 0;
    std::uint32_t halfWidth = 0, halfHeight = 0, spacing = 0;
    std::uint32_t farPlane = 0, nearPlane = 0, farFade = 0, nearFade = 0, rowCount = 0;
    std::array<MeshRow, 11> rows{};
};
struct BackgroundMeshPool {
    std::array<BackgroundMesh, 10> meshes{};
    std::uint32_t count = 0;
};
static_assert(sizeof(MeshVertex) == 24 && sizeof(MeshRow) == 156 && sizeof(BackgroundMesh) == 1776);
}
