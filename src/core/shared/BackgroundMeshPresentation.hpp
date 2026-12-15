#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/math/BinaryFloat32.hpp"
#include "core/math/FiniteDivide.hpp"
namespace kaikeidou {
namespace background_mesh_presentation_detail {
inline std::int64_t signed_word(std::uint32_t v) {
    return v >> 31 ? std::int64_t(v) - 0x100000000ll : std::int64_t(v);
}
inline bool greater(binary_float::Number a, binary_float::Number b) {
    if (!a.mantissa && !b.mantissa) return false;
    if (a.negative != b.negative) return !a.negative;
    const auto order = a.mantissa == 0            ? -1
                       : b.mantissa == 0          ? 1
                       : a.exponent != b.exponent ? (a.exponent > b.exponent ? 1 : -1)
                       : a.mantissa != b.mantissa ? (a.mantissa > b.mantissa ? 1 : -1)
                                                  : 0;
    return a.negative ? order < 0 : order > 0;
}
inline void update(BackgroundMeshPool& pool, unsigned precision) {
    using namespace binary_float;
    const auto sub = [&](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, precision);
    };
    const auto mul = [&](Number a, Number b) { return multiply(a, b, precision); };
    const auto sum = [&](Number a, Number b) { return add(a, b, precision); };
    constexpr std::array<std::array<std::uint32_t, 2>, 6> axes{{{{0xbf800000u, 0x3f800000u}},
                                                                {{0x3f800000u, 0x3f800000u}},
                                                                {{0xbf800000u, 0xbf800000u}},
                                                                {{0x3f800000u, 0xbf800000u}},
                                                                {{0xbf800000u, 0xbf800000u}},
                                                                {{0x3f800000u, 0x3f800000u}}}};
    const auto half = binary64(0x3fe0000000000000ull), two = binary64(0x4000000000000000ull),
               three = binary64(0x4008000000000000ull), full = binary64(0x406fe00000000000ull);
    for (std::uint32_t index = 0; signed_word(index) < signed_word(pool.count); ++index) {
        auto& mesh = pool.meshes.at(index);
        const auto q = [](std::uint32_t value) { return finite_binary32(value); };
        if (signed_word(mesh.rowCount) > 11)
            THKKD_THROW((std::out_of_range("Background mesh rows exceed recovered initializer domain")));
        for (std::uint32_t row = 0; signed_word(row) < signed_word(mesh.rowCount); ++row) {
            auto& strip = mesh.rows[row];
            strip.depth = to_binary32(sub(q(strip.depth), three));
            for (unsigned vertex = 0; vertex < 6; ++vertex) {
                auto& point = strip.vertices[vertex];
                const auto x = finite_binary32(axes[vertex][0]), y = finite_binary32(axes[vertex][1]);
                switch (mesh.orientation) {
                case 0:
                    point.x = to_binary32(sum(mul(q(mesh.halfWidth), x), q(strip.centerX)));
                    point.y = to_binary32(sum(mul(q(mesh.halfHeight), y), q(strip.centerY)));
                    point.z = to_binary32(q(strip.depth));
                    break;
                case 1:
                    point.x = to_binary32(q(strip.centerX));
                    point.y = to_binary32(sum(mul(q(mesh.halfHeight), y), q(strip.centerY)));
                    point.z = to_binary32(sum(mul(divide(q(mesh.spacing), two, precision), x), q(strip.depth)));
                    break;
                case 2:
                    point.x = to_binary32(sum(mul(q(mesh.halfWidth), x), q(strip.centerX)));
                    point.y = to_binary32(q(strip.centerY));
                    point.z = to_binary32(sum(mul(divide(q(mesh.spacing), two, precision), y), q(strip.depth)));
                    break;
                default: break;
                }
            }
        }
        if (!greater(sub(q(mesh.farPlane), q(mesh.farFade)), {}) ||
            !greater(sub(q(mesh.nearFade), q(mesh.nearPlane)), {}))
            continue;
        for (std::uint32_t row = 0; signed_word(row) < signed_word(mesh.rowCount); ++row) {
            auto& strip = mesh.rows[row];
            if (greater(sub(q(mesh.nearPlane), mul(q(mesh.spacing), half)), q(strip.depth))) {
                const auto delta =
                    to_binary32(sub(sub(q(mesh.nearPlane), mul(q(mesh.spacing), half)), q(strip.depth)));
                strip.depth =
                    to_binary32(sub(sum(mul(q(mesh.spacing), half), q(mesh.farPlane)), finite_binary32(delta)));
            } else if (greater(q(strip.depth), sum(mul(q(mesh.spacing), half), q(mesh.farPlane)))) {
                const auto delta =
                    to_binary32(sub(q(strip.depth), sum(mul(q(mesh.spacing), half), q(mesh.farPlane))));
                strip.depth =
                    to_binary32(sum(sub(q(mesh.nearPlane), mul(q(mesh.spacing), half)), finite_binary32(delta)));
            }
            // 原顺序使用回绕前已生成的顶点深度计算alpha，中心回绕后本帧不重建顶点。
            for (unsigned vertex = 0; vertex < 6; ++vertex) {
                auto& point = strip.vertices[vertex];
                const auto z = finite_binary32(to_binary32(q(point.z)));
                if (!greater(z, q(mesh.nearPlane)))
                    point.alpha = 0;
                else if (greater(z, q(mesh.nearPlane)) && greater(q(mesh.nearFade), z)) {
                    const auto gradient = divide(full, sub(q(mesh.nearFade), q(mesh.nearPlane)), precision);
                    point.alpha = static_cast<std::uint8_t>(truncate(mul(gradient, sub(z, q(mesh.nearPlane)))));
                } else if (!greater(q(mesh.nearFade), z) && !greater(z, q(mesh.farFade)))
                    point.alpha = 255;
                else if (greater(z, q(mesh.farFade)) && greater(q(mesh.farPlane), z)) {
                    const auto gradient = divide(full, sub(q(mesh.farPlane), q(mesh.farFade)), precision);
                    point.alpha = static_cast<std::uint8_t>(truncate(mul(gradient, sub(q(mesh.farPlane), z))));
                } else if (!greater(q(mesh.farPlane), z))
                    point.alpha = 0;
            }
        }
    }
}
inline void sort(BackgroundMeshPool& pool) {
    for (std::uint32_t index = 0; signed_word(index) < signed_word(pool.count); ++index) {
        auto& mesh = pool.meshes.at(index);
        if (signed_word(mesh.rowCount) > 11)
            THKKD_THROW((std::out_of_range("Background mesh rows exceed recovered initializer domain")));
        for (std::uint32_t i = 0; signed_word(i) < signed_word(mesh.rowCount); ++i)
            for (std::uint32_t j = i + 1; signed_word(j) < signed_word(mesh.rowCount); ++j)
                if (greater(binary_float::finite_binary32(mesh.rows[j].depth),
                            binary_float::finite_binary32(mesh.rows[i].depth)))
                    std::swap(mesh.rows[i], mesh.rows[j]);
    }
}
}
inline bool background_mesh_presentation_enabled(std::uint32_t enabled, std::uint32_t stage, std::uint32_t part,
                                                 std::uint32_t subphase, std::uint32_t boss_state) {
    using background_mesh_presentation_detail::signed_word;
    return enabled != 0 && boss_state != 2 &&
           (stage == 4 || stage == 5 || (stage == 6 && (signed_word(part) > 1 || signed_word(subphase) > 3)));
}
inline void advanceBackgroundMeshes(BackgroundMeshPool& pool,std::uint32_t scene,unsigned precision) {
    if (scene) return;
    background_mesh_presentation_detail::update(pool,precision);
    background_mesh_presentation_detail::sort(pool);
}
}
