#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void geometry_events(Engine& e){switch(e.frame()){
case 160:
e.enemy_at(1).parameters.counters[0] = 0x1u;
e.enemy_at(1).parameters.counters[1] = 0x0u;
e.enemy_at(1).parameters.values[0] = 0x0ull;
e.enemy_at(1).parameters.values[1] = 0x0ull;
e.enemy_at(1).parameters.values[2] = fp::bits(384.0);
e.enemy_at(1).parameters.values[3] = 0x0ull;
e.enemy_at(1).parameters.values[4] = fp::bits(1.3);
break;
case 260:
e.enemy_at(2).parameters.counters[0] = 0x1u;
e.enemy_at(2).parameters.counters[1] = 0x1u;
e.enemy_at(2).parameters.values[0] = 0x0ull;
e.enemy_at(2).parameters.values[1] = 0x0ull;
e.enemy_at(2).parameters.values[2] = fp::bits(448.0);
e.enemy_at(2).parameters.values[3] = fp::bits(1.2);
e.enemy_at(2).parameters.values[4] = 0x0ull;
break;
case 360:
e.enemy_at(3).parameters.counters[0] = 0x1u;
e.enemy_at(3).parameters.counters[1] = 0x0u;
e.enemy_at(3).parameters.values[0] = 0x0ull;
e.enemy_at(3).parameters.values[1] = 0x0ull;
e.enemy_at(3).parameters.values[2] = fp::bits(384.0);
e.enemy_at(3).parameters.values[3] = 0x0ull;
e.enemy_at(3).parameters.values[4] = fp::bits(1.0);
break;
case 460:
e.enemy_at(4).parameters.counters[0] = 0x1u;
e.enemy_at(4).parameters.counters[1] = 0x1u;
e.enemy_at(4).parameters.values[0] = fp::bits(384.0);
e.enemy_at(4).parameters.values[1] = 0x0ull;
e.enemy_at(4).parameters.values[2] = fp::bits(448.0);
e.enemy_at(4).parameters.values[3] = fp::bits(-0.8);
e.enemy_at(4).parameters.values[4] = 0x0ull;
break;
case 560:
e.enemy_at(5).parameters.counters[0] = 0x1u;
e.enemy_at(5).parameters.counters[1] = 0x0u;
e.enemy_at(5).parameters.values[0] = 0x0ull;
e.enemy_at(5).parameters.values[1] = fp::bits(448.0);
e.enemy_at(5).parameters.values[2] = fp::bits(384.0);
e.enemy_at(5).parameters.values[3] = 0x0ull;
e.enemy_at(5).parameters.values[4] = fp::bits(-0.43);
break;
case 660:
e.enemy_at(6).parameters.counters[0] = 0x1u;
e.enemy_at(6).parameters.counters[1] = 0x1u;
e.enemy_at(6).parameters.values[0] = fp::bits(384.0);
e.enemy_at(6).parameters.values[1] = 0x0ull;
e.enemy_at(6).parameters.values[2] = fp::bits(448.0);
e.enemy_at(6).parameters.values[3] = fp::bits(-0.33);
e.enemy_at(6).parameters.values[4] = 0x0ull;
break;
case 750:
e.enemy_at(7).parameters.counters[0] = 0x1u;
e.enemy_at(7).parameters.counters[1] = 0x0u;
e.enemy_at(7).parameters.values[0] = 0x0ull;
e.enemy_at(7).parameters.values[1] = 0x0ull;
e.enemy_at(7).parameters.values[2] = fp::bits(384.0);
e.enemy_at(7).parameters.values[3] = 0x0ull;
e.enemy_at(7).parameters.values[4] = fp::bits(1.3);
break;
case 840:
e.enemy_at(8).parameters.counters[0] = 0x1u;
e.enemy_at(8).parameters.counters[1] = 0x1u;
e.enemy_at(8).parameters.values[0] = 0x0ull;
e.enemy_at(8).parameters.values[1] = 0x0ull;
e.enemy_at(8).parameters.values[2] = fp::bits(448.0);
e.enemy_at(8).parameters.values[3] = fp::bits(1.1);
e.enemy_at(8).parameters.values[4] = 0x0ull;
break;
case 930:
e.enemy_at(9).parameters.counters[0] = 0x1u;
e.enemy_at(9).parameters.counters[1] = 0x0u;
e.enemy_at(9).parameters.values[0] = 0x0ull;
e.enemy_at(9).parameters.values[1] = 0x0ull;
e.enemy_at(9).parameters.values[2] = fp::bits(384.0);
e.enemy_at(9).parameters.values[3] = 0x0ull;
e.enemy_at(9).parameters.values[4] = fp::bits(1.6);
break;
case 1020:
e.enemy_at(10).parameters.counters[0] = 0x1u;
e.enemy_at(10).parameters.counters[1] = 0x0u;
e.enemy_at(10).parameters.values[0] = 0x0ull;
e.enemy_at(10).parameters.values[1] = 0x0ull;
e.enemy_at(10).parameters.values[2] = fp::bits(384.0);
e.enemy_at(10).parameters.values[3] = 0x0ull;
e.enemy_at(10).parameters.values[4] = fp::bits(1.0);
break;
case 1150:
e.enemy_at(11).parameters.counters[0] = 0x1u;
e.enemy_at(11).parameters.counters[1] = 0x1u;
e.enemy_at(11).parameters.values[0] = fp::bits(384.0);
e.enemy_at(11).parameters.values[1] = 0x0ull;
e.enemy_at(11).parameters.values[2] = fp::bits(448.0);
e.enemy_at(11).parameters.values[3] = fp::bits(-0.48);
e.enemy_at(11).parameters.values[4] = 0x0ull;
break;
case 1170:
e.enemy_at(12).parameters.counters[0] = 0x1u;
e.enemy_at(12).parameters.counters[1] = 0x1u;
e.enemy_at(12).parameters.values[0] = 0x0ull;
e.enemy_at(12).parameters.values[1] = 0x0ull;
e.enemy_at(12).parameters.values[2] = fp::bits(448.0);
e.enemy_at(12).parameters.values[3] = fp::bits(1.2);
e.enemy_at(12).parameters.values[4] = 0x0ull;
break;
case 1600:
e.enemy_at(13).parameters.counters[0] = 0x1u;
e.enemy_at(13).parameters.counters[1] = 0x2u;
e.enemy_at(13).parameters.values[0] = fp::bits(302.0);
e.enemy_at(13).parameters.values[1] = fp::bits(-96.0);
e.enemy_at(13).parameters.values[2] = fp::bits(96.0);
e.enemy_at(13).parameters.values[3] = 0x0ull;
e.enemy_at(13).parameters.values[4] = fp::bits(0.87);
e.enemy_at(14).parameters.counters[0] = 0x1u;
e.enemy_at(14).parameters.counters[1] = 0x2u;
e.enemy_at(14).parameters.values[0] = fp::bits(62.0);
e.enemy_at(14).parameters.values[1] = fp::bits(578.0);
e.enemy_at(14).parameters.values[2] = fp::bits(130.0);
e.enemy_at(14).parameters.values[3] = 0x0ull;
e.enemy_at(14).parameters.values[4] = fp::bits(-0.95);
break;
case 1630:
e.enemy_at(15).parameters.counters[0] = 0x1u;
e.enemy_at(15).parameters.counters[1] = 0x1u;
e.enemy_at(15).parameters.values[0] = 0x0ull;
e.enemy_at(15).parameters.values[1] = 0x0ull;
e.enemy_at(15).parameters.values[2] = fp::bits(448.0);
e.enemy_at(15).parameters.values[3] = fp::bits(1.85);
e.enemy_at(15).parameters.values[4] = 0x0ull;
break;
case 1700:
e.enemy_at(1).parameters.counters[0] = 0x1u;
e.enemy_at(1).parameters.counters[1] = 0x0u;
e.enemy_at(1).parameters.values[0] = 0x0ull;
e.enemy_at(1).parameters.values[1] = 0x0ull;
e.enemy_at(1).parameters.values[2] = fp::bits(384.0);
e.enemy_at(1).parameters.values[3] = 0x0ull;
e.enemy_at(1).parameters.values[4] = fp::bits(2.0);
break;
case 1770:
e.enemy_at(2).parameters.counters[0] = 0x1u;
e.enemy_at(2).parameters.counters[1] = 0x1u;
e.enemy_at(2).parameters.values[0] = 0x0ull;
e.enemy_at(2).parameters.values[1] = 0x0ull;
e.enemy_at(2).parameters.values[2] = fp::bits(448.0);
e.enemy_at(2).parameters.values[3] = fp::bits(2.1);
e.enemy_at(2).parameters.values[4] = 0x0ull;
break;
case 1850:
e.enemy_at(3).parameters.counters[0] = 0x1u;
e.enemy_at(3).parameters.counters[1] = 0x0u;
e.enemy_at(3).parameters.values[0] = 0x0ull;
e.enemy_at(3).parameters.values[1] = 0x0ull;
e.enemy_at(3).parameters.values[2] = fp::bits(384.0);
e.enemy_at(3).parameters.values[3] = 0x0ull;
e.enemy_at(3).parameters.values[4] = fp::bits(1.4);
break;
default:break;}}
}
