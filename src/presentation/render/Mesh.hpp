#pragma once
#include "presentation/render/RenderQueue.hpp"
#include "simulation/background/Mesh.hpp"
#include <cstring>

namespace kaikeidou {
inline void drawBackgroundMeshes(const BackgroundMeshPool& pool, RenderQueue& queue) {
    const auto value = [](std::uint32_t bits) {
        float result;
        std::memcpy(&result, &bits, sizeof(result));
        return result;
    };
    queue.set_area(32, 16, 416, 464);
    const auto& m = queue.viewport;
    const auto alpha = queue.mode == 0 ? 255u : static_cast<std::uint32_t>(queue.alpha);
    const auto red = static_cast<std::uint32_t>(queue.bright_r);
    const auto green = static_cast<std::uint32_t>(queue.bright_g);
    const auto blue = static_cast<std::uint32_t>(queue.bright_b);
    for (unsigned i = 0; i < pool.count; ++i) {
        const auto& mesh = pool.meshes[i];
        const auto* image = queue.lookup_graph(mesh.texture);
        if (!image) continue;
        const auto opaque = queue.compute_transparent(*image, 1) ? 0u : 1u;
        const auto project = [&](const MeshVertex& point) {
            const auto w = value(point.z) + 415.69219970703125f;
            const auto nx = (value(point.x) - 320.0f) * 1.299038052558899f / w;
            const auto ny = (value(point.y) - 240.0f) * 1.7320507764816284f / w;
            const auto nz = (w * 1.00204f - 41.654f) / w;
            const auto sx = nx * m[0] + ny * m[4] + nz * m[8] + m[12];
            const auto sy = nx * m[1] + ny * m[5] + nz * m[9] + m[13];
            const auto r = (red * point.red + 127u) / 255u;
            const auto g = (green * point.green + 127u) / 255u;
            const auto b = (blue * point.blue + 127u) / 255u;
            const auto a = (alpha * point.alpha + 127u) / 255u;
            return FreeVertex{sx,
                              sy,
                              w,
                              nz,
                              image->u0 + value(point.u) * image->du,
                              image->v0 + value(point.v) * image->dv,
                              r | (g << 8) | (b << 16) | (a << 24),
                              opaque,
                              queue.motion_dx,
                              queue.motion_dy};
        };
        for (unsigned j = 0; j < mesh.rowCount; ++j) {
            const auto& vertices = mesh.rows[j].vertices;
            for (unsigned k = 0; k < vertices.size(); k += 3) {
                const auto a = project(vertices[k]);
                const auto b = project(vertices[k + 1]);
                const auto c = project(vertices[k + 2]);
                queue.push_free_tri(image->tex_id, a, b, c);
            }
        }
    }
    queue.set_area(0, 0, 640, 480);
}
}
