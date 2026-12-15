#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/math/BinaryFloat32.hpp"
#include "core/math/FiniteDivide.hpp"
namespace kaikeidou {
inline void initialize_background_mesh(BackgroundMeshPool& pool, const std::array<std::uint32_t, 16>& args,
                                       unsigned precision) {
    using namespace binary_float;
    const auto signed_word = [](std::uint32_t v) {
        return v >> 31 ? std::int64_t(v) - 0x100000000ll : std::int64_t(v);
    };
    if (signed_word(pool.count) >= 10) return;
    const auto index = pool.count;
    pool.count += 1;
    auto& r = pool.meshes.at(index);
    r.texture = args[0];
    r.textureSize = args[1];
    r.left = args[2];
    r.top = args[3];
    r.right = args[4];
    r.bottom = args[5];
    const auto q = [](std::uint32_t v) { return finite_binary32(v); };
    const auto sub = [&](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, precision);
    };
    r.halfWidth = to_binary32(q(args[6]));
    r.halfHeight = to_binary32(q(args[7]));
    r.orientation = args[8];
    r.farPlane = to_binary32(q(args[9]));
    r.farFade = to_binary32(q(args[10]));
    r.nearFade = to_binary32(q(args[11]));
    r.nearPlane = to_binary32(q(args[12]));
    r.rowCount = 11;
    if (r.orientation == 0) r.rowCount = args[15];
    if (signed_word(r.rowCount - 1u) <= 0) return;
    r.spacing = to_binary32(divide(sub(q(r.farPlane), q(r.nearPlane)), integer(r.rowCount - 1u), precision));
    const auto u = to_binary32(divide(integer(r.left), integer(r.textureSize), precision));
    const auto du = to_binary32(divide(integer(r.right - r.left), integer(r.textureSize), precision));
    const auto v = to_binary32(divide(integer(r.top), integer(r.textureSize), precision));
    const auto dv = to_binary32(divide(integer(r.bottom - r.top), integer(r.textureSize), precision));
    if (signed_word(r.rowCount) > 11)
        THKKD_THROW((std::out_of_range("Background mesh strips exceed recovered object storage")));
    constexpr std::array<std::array<std::uint32_t, 2>, 6> uv{{{{0, 0}},
                                                              {{0x3f800000, 0}},
                                                              {{0, 0x3f800000}},
                                                              {{0x3f800000, 0x3f800000}},
                                                              {{0, 0x3f800000}},
                                                              {{0x3f800000, 0}}}};
    for (std::uint32_t row = 0; signed_word(row) < signed_word(r.rowCount); ++row) {
        auto& strip = r.rows[row];
        strip.centerX = to_binary32(q(args[13]));
        strip.centerY = to_binary32(q(args[14]));
        const auto base = sub(q(r.nearPlane), q(r.spacing));
        const auto shifted = multiply(integer(row), q(r.spacing), precision);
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
