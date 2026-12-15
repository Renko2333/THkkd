#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6BossFinalConstants.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/math/FiniteSqrt.hpp"
namespace kaikeidou {
inline std::uint64_t stage6_boss_final_absolute(std::uint64_t value){return ((value>>52)&2047u)==2047u&&(value&0xfffffffffffffull)?value:value&0x7fffffffffffffffull;}
inline binary_float::Number stage6_boss_final_sqrt(std::uint64_t value,unsigned precision){return finite_square_root(value,precision);}
inline std::uint32_t stage6_boss_final_convert(binary_float::Number value){return stage5_boss_final_color_integer(value,true);}
namespace stage6_boss_final_detail {
using stage5_boss_final_detail::signed_word;using stage5_boss_final_detail::remainder;using stage5_boss_final_detail::compare;
struct Arithmetic:options_motion_detail::Arithmetic{binary_float::Number c(std::uint32_t address)const{return q(constant(address));}};
}
inline std::uint64_t stage6_boss_final_approach(std::uint64_t value,std::uint64_t target,std::uint64_t divisor,unsigned precision){
 if(!(divisor&0x7fffffffffffffffull)){const options_motion_detail::Arithmetic m{precision};const auto delta=m.sub(m.q(target),m.q(value));return delta.mantissa?((std::uint64_t(delta.negative)^(divisor>>63))<<63)|0x7ff0000000000000ull:0xfff8000000000000ull;}
 return ease_option_value(value,target,divisor,precision);
}
}
