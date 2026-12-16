#pragma once
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/background/Mesh.hpp"
#include "core/math/BinaryFloat32.hpp"
#include "core/math/FiniteDivide.hpp"
namespace kaikeidou {
namespace mesh_detail {
inline void move(BackgroundMesh& mesh, unsigned precision) {
    using namespace binary_float;
    const auto q = [](std::uint32_t v) { return finite_binary32(v); };
    const auto sub = [precision](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, precision);
    };
    const auto mul = [precision](Number a, Number b) { return multiply(a, b, precision); };
    const auto sum = [precision](Number a, Number b) { return add(a, b, precision); };
    const auto spacing = q(mesh.spacing);
    const auto offset = divide(spacing, integer(2), precision);
    const auto half = mul(spacing, binary64(crt_sse2::bits(0.5)));
    const auto nearPlane = q(mesh.nearPlane), nearFade = q(mesh.nearFade);
    const auto farPlane = q(mesh.farPlane), farFade = q(mesh.farFade);
    const auto lower = sub(nearPlane, half), upper = sum(half, farPlane);
    const auto nearGradient = divide(integer(255), sub(nearFade, nearPlane), precision);
    const auto farGradient = divide(integer(255), sub(farPlane, farFade), precision);
    const auto opacity = [&](std::uint32_t distance) -> std::uint8_t {
        const auto z = q(to_binary32(q(distance)));
        if (!greater(z, nearPlane) || !greater(farPlane, z)) return 0;
        if (greater(nearFade, z)) return static_cast<std::uint8_t>(truncate(mul(nearGradient, sub(z, nearPlane))));
        if (greater(z, farFade)) return static_cast<std::uint8_t>(truncate(mul(farGradient, sub(farPlane, z))));
        return 255;
    };

    constexpr std::array<unsigned, 6> right{0, 1, 0, 1, 0, 1};
    constexpr std::array<unsigned, 6> top{1, 1, 0, 0, 0, 1};
    const auto sides = [&](Number radius, Number center) {
        return std::array<std::uint32_t, 2>{to_binary32(sum(mul(radius, integer(-1u)), center)),
                                            to_binary32(sum(mul(radius, integer(1)), center))};
    };
    const auto flat = [&](Number center) {
        const auto value = to_binary32(center);
        return std::array<std::uint32_t, 2>{value, value};
    };
    std::array<Number, 11> depths{};
    for (unsigned i = 0; i < mesh.rowCount; ++i) {
        auto& strip = mesh.rows[i];
        strip.depth = to_binary32(sub(q(strip.depth), integer(3)));
        const auto depth = q(strip.depth);
        const auto centerX = q(strip.centerX), centerY = q(strip.centerY);
        const auto x = mesh.plane == MeshPlane::Wall ? flat(centerX) : sides(q(mesh.halfWidth), centerX);
        const auto y = mesh.plane == MeshPlane::Floor ? flat(centerY) : sides(q(mesh.halfHeight), centerY);
        const auto z = mesh.plane == MeshPlane::Billboard ? flat(depth) : sides(offset, depth);
        if (greater(lower, depth)) {
            const auto delta = to_binary32(sub(lower, depth));
            strip.depth = to_binary32(sub(upper, q(delta)));
        } else if (greater(depth, upper)) {
            const auto delta = to_binary32(sub(depth, upper));
            strip.depth = to_binary32(sum(lower, q(delta)));
        }
        depths[i] = q(strip.depth);
        const std::array alpha{opacity(z[0]), opacity(z[1])};
        const auto& side = mesh.plane == MeshPlane::Wall ? right : top;
        for (unsigned j = 0; j < strip.vertices.size(); ++j) {
            auto& point = strip.vertices[j];
            point.x = x[right[j]];
            point.y = y[top[j]];
            point.z = z[side[j]];
            point.alpha = alpha[side[j]];
        }
    }
    for (unsigned i = 0; i < mesh.rowCount; ++i)
        for (unsigned j = i + 1; j < mesh.rowCount; ++j)
            if (greater(depths[j], depths[i])) {
                std::swap(depths[i], depths[j]);
                std::swap(mesh.rows[i], mesh.rows[j]);
            }
}
}

inline bool background_mesh_presentation_enabled(std::uint32_t enabled, std::uint32_t stage, std::uint32_t part,
                                                 std::uint32_t subphase, std::uint32_t boss_state) {
    return enabled != 0 && boss_state != 2 &&
           (stage == 4 || stage == 5 || (stage == 6 && (signedWord(part) > 1 || signedWord(subphase) > 3)));
}
inline void advanceBackgroundMeshes(BackgroundMeshPool& pool, std::uint32_t scene, unsigned precision) {
    if (scene) return;
    for (unsigned index = 0; index < pool.count; ++index)
        mesh_detail::move(pool.meshes[index], precision);
}
}
