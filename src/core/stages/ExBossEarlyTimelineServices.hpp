#pragma once
#include "core/entities/BossStageContext.hpp"
#include "simulation/BattleInput.hpp"
namespace kaikeidou {
struct ExBossEarlyTimelineServices:BossStageServices{
    virtual void dialog(std::uint32_t mode)=0;
    virtual void draw_pixel(std::uint32_t x_bits,std::uint32_t y_bits,std::uint32_t color)=0;
};
}
