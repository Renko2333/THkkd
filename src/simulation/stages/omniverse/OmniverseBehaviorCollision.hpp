#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/CircleCollision.hpp"
namespace kaikeidou {
inline bool omniverse_behavior_overlap(std::uint64_t ax,std::uint64_t ay,std::uint64_t bx,std::uint64_t by,std::uint64_t ar,std::uint64_t br,unsigned precision){
 for(auto value:{ax,ay,bx,by})if((value&fp::exponentMask)==fp::infinity)return false;
 return circles_overlap(ax,ay,bx,by,ar,br,precision);
}
}
