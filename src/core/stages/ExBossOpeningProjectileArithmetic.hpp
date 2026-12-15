// 本批复用公共精度算术与原5E4BB0缓动。
#pragma once
#include "core/entities/ProjectilePool.hpp"
#include "core/stages/ExBossOpeningProjectileConstants.hpp"
#include "core/player/OptionsMotion.hpp"
namespace kaikeidou {
namespace ex_boss_opening_projectile_detail {
inline std::int64_t signed_word(std::uint32_t n){return n>>31?std::int64_t(n)-0x100000000ll:n;}
struct Arithmetic {
 unsigned precision;using Number=binary_float::Number;
 Number q(std::uint64_t n)const{return binary_float::binary64(n);}
 Number add(Number a,Number b)const{return binary_float::add(a,b,precision);}
 Number sub(Number a,Number b)const{b.negative=!b.negative;return add(a,b);}
 Number mul(Number a,Number b)const{return binary_float::multiply(a,b,precision);}
 std::uint64_t store(Number n)const{return binary_float::to_binary64(n);}
};
}
}
