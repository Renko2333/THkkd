#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/background/Mesh.hpp"
#include "simulation/math/BinaryFloat32.hpp"
#include "simulation/math/FiniteDivide.hpp"
namespace kaikeidou {
struct DepthRange {
    double farPlane, farFade, nearFade, nearPlane;
};

inline void addMesh(BackgroundMeshPool& pool, std::uint32_t texture, MeshPlane plane, DepthRange range, double x,
                    double y, unsigned precision) {
    using namespace binary_float;
    auto& mesh = pool.meshes[pool.count++];
    mesh.texture = texture;
    mesh.textureSize = 512;
    mesh.left = mesh.top = 0;
    mesh.right = mesh.bottom = mesh.textureSize;
    const auto q = [](std::uint32_t value) { return finite_binary32(value); };
    const auto f = [&](double value) { return to_binary32(q(to_binary32(binary64(crt_sse2::bits(value))))); };
    mesh.halfWidth = mesh.halfHeight = f(100.);
    mesh.plane = plane;
    mesh.farPlane = f(range.farPlane);
    mesh.farFade = f(range.farFade);
    mesh.nearFade = f(range.nearFade);
    mesh.nearPlane = f(range.nearPlane);
    mesh.rowCount = plane == MeshPlane::Billboard ? 8u : 11u;
    const auto sub = [&](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, precision);
    };
    mesh.spacing =
        to_binary32(divide(sub(q(mesh.farPlane), q(mesh.nearPlane)), integer(mesh.rowCount - 1u), precision));
    const auto u = to_binary32(divide(integer(mesh.left), integer(mesh.textureSize), precision));
    const auto du = to_binary32(divide(integer(mesh.right - mesh.left), integer(mesh.textureSize), precision));
    const auto v = to_binary32(divide(integer(mesh.top), integer(mesh.textureSize), precision));
    const auto dv = to_binary32(divide(integer(mesh.bottom - mesh.top), integer(mesh.textureSize), precision));
    const auto centerX = f(x);
    const auto centerY = f(y);
    const auto base = sub(q(mesh.nearPlane), q(mesh.spacing));
    constexpr std::array<std::array<std::uint32_t, 2>, 6> uv{{{{0, 0}},
                                                              {{0x3f800000, 0}},
                                                              {{0, 0x3f800000}},
                                                              {{0x3f800000, 0x3f800000}},
                                                              {{0, 0x3f800000}},
                                                              {{0x3f800000, 0}}}};
    for (std::uint32_t row = 0; row < mesh.rowCount; ++row) {
        auto& strip = mesh.rows[row];
        strip.centerX = centerX;
        strip.centerY = centerY;
        const auto shifted = multiply(integer(row), q(mesh.spacing), precision);
        strip.depth = to_binary32(add(base, shifted, precision));
        for (unsigned vertex = 0; vertex < 6; ++vertex) {
            auto& point = strip.vertices[vertex];
            point.alpha = point.blue = point.green = point.red = 255;
            point.u = to_binary32(add(multiply(q(du), q(uv[vertex][0]), precision), q(u), precision));
            point.v = to_binary32(add(multiply(q(dv), q(uv[vertex][1]), precision), q(v), precision));
        }
    }
}
}
