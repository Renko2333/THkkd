// 二面首段的度转弧度边界；原5E3400返回后先落binary64。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/math/FiniteDivide.hpp"
namespace kaikeidou {
inline std::uint64_t stage2_first_degrees(std::uint64_t angle,unsigned precision){
    using namespace binary_float;return to_binary64(divide(multiply(binary64(angle),binary64(crt_sse2::bits(angle::pi)),precision),binary64(crt_sse2::bits(180.0)),precision));
}
}
