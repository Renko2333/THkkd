#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::transport(){
    if(b().counters[0]==1){b().opacity = b().opacity-25u;if(b().age==10){b().counters[0] = 2;b().position.x = crt_sse2::bits(9000.0);b().position.y = crt_sse2::bits(9000.0);b().opacity = 0;}}
    else if(b().counters[0]==2){const auto parent=b().counters[1];if(at(parent).counters[0]==2&&at(parent).age==b().counters[2]){b().counters[0] = 3;b().position.x = m.store(m.add(m.load(at(parent).position.x),m.load(b().values[0])));b().position.y = m.store(m.add(m.load(at(parent).position.y),m.load(b().values[1])));b().age = 0;}}
    else if(b().counters[0]==3){b().opacity = b().opacity+25u;if(b().age==10){b().counters[0] = 0;b().contactDisabled = 0;b().clearProtected = 0;b().blend = 0;b().opacity = 255;}}
}
inline void Engine::normal167(){if(b().counters[0]!=0){transport();return;}b().position.x = m.store(m.add(m.load(b().position.x),m.load(b().velocity.x)));b().position.y = m.store(m.add(m.load(b().position.y),m.load(b().velocity.y)));if(compare(m.constant(456.0),m.load(b().position.y))<0)b().state = 0;}
inline void Engine::normal169(){if(b().counters[0]!=0){transport();return;}b().position.x = m.store(m.add(m.load(b().position.x),m.load(b().velocity.x)));b().position.y = m.store(m.add(m.load(b().position.y),m.load(b().velocity.y)));
 if(compare(m.integer(0),m.load(b().velocity.y))<=0){if(compare(m.constant(464.0),m.load(b().position.y))<0)b().state = 0;}else if(compare(m.constant(-16.0),m.load(b().position.y))>0)b().state = 0;
 if(compare(m.integer(0),m.load(b().velocity.x))<=0){if(compare(m.constant(400.0),m.load(b().position.x))<0)b().state = 0;}else if(compare(m.constant(-16.0),m.load(b().position.x))>0)b().state = 0;
}
inline void Engine::normal168(){
 if(b().counters[0]==0){if(age()<30)return;const auto radius=m.load(m.store(m.div(m.mul(m.integer(60u-b().age),m.load(b().values[0])),m.constant(30.0))));
  for(std::uint32_t i=0;i<3000;++i){auto& c=at(i);if(c.state!=1||c.kind==29||c.counters[0]!=0)continue;const auto dx=m.store(m.sub(m.load(b().position.x),m.load(c.position.x))),dy=m.store(m.sub(m.load(b().position.y),m.load(c.position.y)));if(compare(m.mul(radius,radius),m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))))<0)continue;
   c.counters[0] = 1;c.counters[1] = index;c.counters[2] = b().age;c.values[0] = m.store(m.sub(m.load(c.position.x),m.load(b().position.x)));c.values[1] = m.store(m.sub(m.load(c.position.y),m.load(b().position.y)));c.contactDisabled = 1;c.clearProtected = 1;c.age = 0;c.blend = 1;
  }if(b().age==59){b().counters[0] = 1;b().age = 0;}
 }else if(b().counters[0]==2){if(b().age==59)b().state = 0;}
 else if(b().age==39){b().counters[0] = 2;b().age = 0;if(b().counters[1]==0)b().state = 0;else if(b().counters[1]==1)b().position.x = real(0);else if(b().counters[1]==2){b().position.x = real(0);b().position.y = real(1);}}
}
}}
