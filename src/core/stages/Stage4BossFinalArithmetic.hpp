#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/math/FiniteSqrt.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include <stdexcept>
namespace kaikeidou {
inline std::uint64_t stage4_boss_final_approach(std::uint64_t value,std::uint64_t target,std::uint64_t divisor,unsigned precision){return ease_option_value(value,target,divisor,precision);}
inline binary_float::Number stage4_boss_final_sqrt(std::uint64_t value,unsigned precision){return finite_square_root(value,precision);}
namespace stage4_boss_final_detail {
inline std::int64_t signed_word(std::uint32_t value){return value>>31?std::int64_t(value)-0x100000000ll:value;}
inline std::int64_t remainder(std::uint32_t a,std::uint32_t b){if(!b)THKKD_THROW((std::domain_error("Stage4 final zero divisor")));if(a==0x80000000u&&b==0xffffffffu)THKKD_THROW((std::domain_error("Stage4 final quotient overflow")));return signed_word(a)%signed_word(b);}
struct Arithmetic:options_motion_detail::Arithmetic{binary_float::Number c(double a)const{return q(crt_sse2::bits(a));}};
inline int compare(binary_float::Number a,binary_float::Number b){
    if(!a.mantissa)a.negative=false;if(!b.mantissa)b.negative=false;
    if(a.negative!=b.negative)return a.negative?-1:1;
    int order=0;if(!a.mantissa||!b.mantissa)order=(a.mantissa!=0)-(b.mantissa!=0);
    else if(a.exponent!=b.exponent)order=a.exponent<b.exponent?-1:1;else if(a.mantissa!=b.mantissa)order=a.mantissa<b.mantissa?-1:1;
    return a.negative?-order:order;
}
}
}
