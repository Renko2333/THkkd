#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::transport(){
    if(b().counters[0]==1){b().opacity = b().opacity-25u;if(b().age==10){b().counters[0] = 2;b().position.x = crt_sse2::bits(9000.0);b().position.y = crt_sse2::bits(9000.0);b().opacity = 0;}}
    else if(b().counters[0]==2){const auto parent=b().counters[1];if(at(parent).counters[0]==2&&at(parent).age==b().counters[2]){b().counters[0] = 3;b().position.x = m.store(m.add(m.q(at(parent).position.x),m.q(b().values[0])));b().position.y = m.store(m.add(m.q(at(parent).position.y),m.q(b().values[1])));b().age = 0;}}
    else if(b().counters[0]==3){b().opacity = b().opacity+25u;if(b().age==10){b().counters[0] = 0;b().contactDisabled = 0;b().clearProtected = 0;b().blend = 0;b().opacity = 255;}}
}
inline void Engine::normal167(){if(b().counters[0]!=0){transport();return;}b().position.x = m.store(m.add(m.q(b().position.x),m.q(b().velocity.x)));b().position.y = m.store(m.add(m.q(b().position.y),m.q(b().velocity.y)));if(compare(m.c(456.0),m.q(b().position.y))<0)b().state = 0;}
inline void Engine::normal169(){if(b().counters[0]!=0){transport();return;}b().position.x = m.store(m.add(m.q(b().position.x),m.q(b().velocity.x)));b().position.y = m.store(m.add(m.q(b().position.y),m.q(b().velocity.y)));
 if(compare(m.i(0),m.q(b().velocity.y))<=0){if(compare(m.c(464.0),m.q(b().position.y))<0)b().state = 0;}else if(compare(m.c(-16.0),m.q(b().position.y))>0)b().state = 0;
 if(compare(m.i(0),m.q(b().velocity.x))<=0){if(compare(m.c(400.0),m.q(b().position.x))<0)b().state = 0;}else if(compare(m.c(-16.0),m.q(b().position.x))>0)b().state = 0;
}
inline void Engine::normal168(){
 if(b().counters[0]==0){if(age()<30)return;const auto radius=m.q(m.store(m.div(m.mul(m.i(60u-b().age),m.q(b().values[0])),m.c(30.0))));
  for(std::uint32_t i=0;i<3000;++i){auto& c=at(i);if(c.state!=1||c.kind==29||c.counters[0]!=0)continue;const auto dx=m.store(m.sub(m.q(b().position.x),m.q(c.position.x))),dy=m.store(m.sub(m.q(b().position.y),m.q(c.position.y)));if(compare(m.mul(radius,radius),m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))))<0)continue;
   c.counters[0] = 1;c.counters[1] = index;c.counters[2] = b().age;c.values[0] = m.store(m.sub(m.q(c.position.x),m.q(b().position.x)));c.values[1] = m.store(m.sub(m.q(c.position.y),m.q(b().position.y)));c.contactDisabled = 1;c.clearProtected = 1;c.age = 0;c.blend = 1;
  }if(b().age==59){b().counters[0] = 1;b().age = 0;}
 }else if(b().counters[0]==2){if(b().age==59)b().state = 0;}
 else if(b().age==39){b().counters[0] = 2;b().age = 0;if(b().counters[1]==0)b().state = 0;else if(b().counters[1]==1)b().position.x = real(0);else if(b().counters[1]==2){b().position.x = real(0);b().position.y = real(1);}}
}
}}
