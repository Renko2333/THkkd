#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6Float3RotationMath.hpp"
#include "simulation/Float3.hpp"
namespace kaikeidou {
inline void stage6_rotate_float3(std::uint32_t axis, Float3& point, std::uint64_t angle, unsigned precision) {
    using namespace binary_float;
    if (axis > 2 || (precision != 24 && precision != 53 && precision != 64))
        THKKD_THROW((std::out_of_range("Stage6 float3 axis or precision outside verified domain")));
    const auto coefficients = stage6_float3_rotation_detail::sincos32(angle);
    const auto sine = finite_binary32(coefficients[0]), cosine = finite_binary32(coefficients[1]);
    const auto sub = [&](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, precision);
    };
    if (axis == 0) {

        const auto cz = multiply(cosine, finite_binary32(point.z), precision);
        const auto sy = multiply(sine, finite_binary32(point.y), precision);
        const auto temporary = to_binary32(sub(cz, sy));
        const auto cy = multiply(cosine, finite_binary32(point.y), precision);
        const auto sz = multiply(sine, finite_binary32(point.z), precision);
        point.y = to_binary32(add(cy, sz, precision));
        point.z = temporary;
    } else if (axis == 1) {

        const auto cx = multiply(cosine, finite_binary32(point.x), precision);
        const auto sz = multiply(sine, finite_binary32(point.z), precision);
        const auto temporary = to_binary32(sub(cx, sz));
        const auto cz = multiply(cosine, finite_binary32(point.z), precision);
        const auto sx = multiply(sine, finite_binary32(point.x), precision);
        point.z = to_binary32(add(cz, sx, precision));
        point.x = temporary;
    } else {

        const auto cx = multiply(cosine, finite_binary32(point.x), precision);
        const auto sy = multiply(sine, finite_binary32(point.y), precision);
        const auto temporary = to_binary32(sub(cx, sy));
        const auto cy = multiply(cosine, finite_binary32(point.y), precision);
        const auto sx = multiply(sine, finite_binary32(point.x), precision);
        point.y = to_binary32(add(cy, sx, precision));
        point.x = temporary;
    }
}
}
