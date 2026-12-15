// 恢复613344..61335E的绘制侧计时写入；逻辑侧660860另有一次递减。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ObjectRecord.hpp"
namespace kaikeidou {
inline void update_stage_clear_presentation(PlayerState& player) {
    if(player.clearTicks!=0)player.clearTicks = player.clearTicks-1u;
}
}
