#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy142(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(lt(m.load(b.position.x),m.constant(10.0))||gt(m.load(b.position.x),m.constant(374.0)))b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(-1.0)));if(lt(m.load(b.position.y),m.constant(10.0))||gt(m.load(b.position.y),m.constant(438.0)))b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(-1.0)));
 switch(frame()){case 500:b.kind = 103;break;case 1000:b.kind = 102;break;case 1500:b.kind = 104;break;case 2000:b.kind = 100;break;case 2500:b.kind = 105;break;default:break;}
 std::uint32_t kind,limit,blend=0;std::array<std::uint32_t,3> color{};
 switch(b.kind){
 case 103:if(signedRemainder(b.age,110)>12||signedRemainder(b.age,3)!=0)return;kind=4;limit=120;color={{0,255,255}};break;
 case 102:if(signedRemainder(b.age,130)>24||signedRemainder(b.age,3)!=0)return;kind=4;limit=120;color={{0,255,0}};break;
 case 104:if(signedRemainder(b.age,80)!=0)return;kind=0;limit=180;color={{255,255,0}};break;
 case 100:if(signedRemainder(b.age,120)!=0&&signedRemainder(b.age,120)!=6)return;kind=1;limit=180;color={{255,0,0}};break;
 case 105:if(signedRemainder(b.age,150)!=0)return;kind=2;limit=16;blend=2;color={{255,0,255}};break;
 default:return;
 }
 const auto slot=allocate(kind,0,color,blend,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = b.position.y;child.behavior = ProjectileBehavior::TimedShard;child.counters[0] = limit;
}
}
