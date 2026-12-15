// HUD只新增白闪24字节；其他图形/玩家/成绩/cookie均读取共同地址视图。
#pragma once
#include "core/runtime/GameStartEntryMemory.hpp"
namespace kaikeidou {
struct GameplayHudTailContext {ObjectRecord<24> flash;};
template<class Memory>void bind_gameplay_hud_tail(Memory&m,GameplayHudTailContext&c){m.bind(0xa77540,c.flash.data);}
}
