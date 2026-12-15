#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/math/FiniteSqrt.hpp"
namespace kaikeidou {
inline binary_float::Number ex_midboss_sqrt(std::uint64_t square,unsigned precision){return finite_square_root(square,precision);}
namespace ex_midboss_detail {
using stage5_boss_final_detail::compare;
using stage5_boss_final_detail::signed_word;
using stage5_boss_final_detail::remainder;
struct Arithmetic:options_motion_detail::Arithmetic{
    binary_float::Number c(double value)const{return q(crt_sse2::bits(value));}
};
}
}
