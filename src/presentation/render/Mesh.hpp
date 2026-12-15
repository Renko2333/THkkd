#pragma once
#include "presentation/render/RenderQueue.hpp"
#include "simulation/background/Mesh.hpp"

namespace kaikeidou {
inline void drawBackgroundMeshes(const BackgroundMeshPool& pool, RenderQueue& queue) {
    queue.set_area(32,16,416,464);
    for (unsigned i=0;i<pool.count;++i) {
        const auto& mesh=pool.meshes[i];
        for (unsigned j=0;j<mesh.rowCount;++j) {
            const auto& vertices=mesh.rows[j].vertices;
            queue.draw_polygon_3d(reinterpret_cast<const std::uint8_t*>(vertices.data()),2,mesh.texture,1);
        }
    }
    queue.set_area(0,0,640,480);
}
}
