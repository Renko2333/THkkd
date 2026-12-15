// EX首道中服务保持原调用顺序；输入绑定数组依次对应A733DC/E0/E4/E8/F4。
#pragma once
#include "core/stages/Stage1Timeline.hpp"
#include "simulation/BattleInput.hpp"
namespace kaikeidou {
struct ExFirstServices:StageServices {
 virtual void kill_enemy(std::uint32_t index)=0;
};
}
