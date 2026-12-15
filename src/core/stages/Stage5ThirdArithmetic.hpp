// 五面后半段逐指令精度算术与有符号整数除法。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/math/FiniteDivide.hpp"
#include "core/stages/Stage3InitialMath.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/entities/EnemyPool.hpp"
namespace kaikeidou {
inline std::uint32_t stage5_third_pick_integer(const std::uint32_t& d,const std::array<std::uint32_t,6>& v){return v[d<6?d:3];}
inline std::uint64_t stage5_third_pick_real(const std::uint32_t& d,const std::array<std::uint64_t,6>& v){return v[d<6?d:3];}
namespace stage5_third_detail {
inline std::int64_t signed_word(std::uint32_t v){return v>>31?std::int64_t(v)-0x100000000ll:std::int64_t(v);}
inline std::int64_t remainder(std::uint32_t a,std::uint32_t b){if(!b)THKKD_THROW((std::domain_error("Original stage5 IDIV zero divisor")));if(a==0x80000000u&&b==0xffffffffu)THKKD_THROW((std::domain_error("Original stage5 IDIV overflow")));return signed_word(a)%signed_word(b);}

}
}
