// 六面关底局部整数选择与逐指令精度算术；共享数值库保持原字节。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/math/FiniteDivide.hpp"
#include "core/math/FiniteSqrt.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/player/OptionsMotion.hpp"
#include <cstring>
namespace kaikeidou {
inline std::uint32_t stage6_boss_timeline_pick_integer(const std::uint32_t& difficulty,const std::array<std::uint32_t,6>& values){return values[difficulty<6?difficulty:3];}
inline std::uint64_t stage6_boss_timeline_pick_real(const std::uint32_t& difficulty,const std::array<std::uint64_t,6>& values){return values[difficulty<6?difficulty:3];}
inline std::uint32_t stage6_boss_timeline_pick_character(const std::uint32_t& character,const std::array<std::uint32_t,3>& values){return values[character<3?character:0];}
namespace stage6_boss_timeline_detail {
inline std::int64_t signed_word(std::uint32_t value){return value>>31?std::int64_t(value)-0x100000000ll:std::int64_t(value);}
inline std::int64_t remainder(std::uint32_t numerator,std::uint32_t denominator){
    if(!denominator)THKKD_THROW((std::domain_error("Original stage6 boss timeline IDIV zero divisor")));
    if(numerator==0x80000000u&&denominator==0xffffffffu)THKKD_THROW((std::domain_error("Original stage6 boss timeline IDIV overflow")));
    return signed_word(numerator)%signed_word(denominator);
}
inline std::uint32_t quotient(std::uint32_t a,std::uint32_t b){(void)remainder(a,b);return static_cast<std::uint32_t>(signed_word(a)/signed_word(b));}
inline bool greater(binary_float::Number a,binary_float::Number b){if(!a.mantissa&&!b.mantissa)return false;if(a.negative!=b.negative)return !a.negative;const auto order=a.mantissa==0?-1:b.mantissa==0?1:a.exponent!=b.exponent?(a.exponent>b.exponent?1:-1):a.mantissa!=b.mantissa?(a.mantissa>b.mantissa?1:-1):0;return a.negative?order<0:order>0;}

}
inline std::uint64_t stage6_boss_timeline_absolute(std::uint64_t value){return value&0x7fffffffffffffffull;}
inline void stage6_boss_timeline_ease_real(std::uint64_t& value,std::uint64_t target,std::uint64_t divisor,unsigned precision){value=easeToward(value,target,divisor,precision);}
}
