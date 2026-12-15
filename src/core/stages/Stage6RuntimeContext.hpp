#pragma once
#include "simulation/Float3.hpp"
#include "simulation/EndingState.hpp"
#include "core/shared/EffectPool.hpp"
#include <cstdint>
namespace kaikeidou {
struct Stage6RuntimeContext {
    OrbitalPoints vectors; // B3E350，12个float3。
    Effect effect_prefix; // A73550，特效分配失败后原-1槽。
    EndingState ending; // A7E658，9个dword及4个96字节文本缓冲。
};
}
