#pragma once
#include "core/stages/ExBossLateOtherConstants.hpp"
#include "core/stages/Stage6BossTimelineArithmetic.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
using Number=binary_float::Number;
using stage6_boss_timeline_detail::signed_word;using stage6_boss_timeline_detail::remainder;using stage5_boss_final_detail::compare;
struct Arithmetic:stage6_boss_timeline_detail::Arithmetic{Number c(std::uint32_t address)const{return q(constant(address));}};
}
}
