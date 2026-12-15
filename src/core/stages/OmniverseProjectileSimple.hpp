#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::bubble() {
    auto& bubble=pool.secondary[index];
    if(!bubble.phase || bubble.phase==1){
        if(bubble.phase==1) bubble.position.y=m.store(m.sub(m.q(bubble.position.y),m.c(0.1)));
        ease(bubble.radius,bubble.targetRadius,crt_sse2::bits(20.0));
    }else if(bubble.phase==0xffffffffu){
        ease(bubble.radius,0,crt_sse2::bits(20.0));
        if(ge(m.q(0x3ff0000000000000ull),m.q(bubble.radius))) bubble.active=0;
    }
}
inline void Engine::simple_projectile(){
 auto& b=pool.bullets[index];
 if(behavior==196){auto value=sine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.c(192.0)),m.c(192.0)));b.position.y = m.store(m.add(m.mul(m.i(b.counters[0]),m.q(s.boss.extra_reals[1])),m.q(b.position.y)));b.values[0] = m.store(m.add(m.mul(m.i(b.counters[0]),m.q(s.boss.extra_reals[0])),m.q(b.values[0])));if(gt(m.q(b.position.y),m.c(480.0))||lt(m.q(b.position.y),m.c(-32.0)))b.state = 0;else if(compare(m.q(b.values[1]),m.q(0))!=0&&ge(m.i(b.age),m.q(b.values[1])))b.state = 0;return;}
 if(behavior==198){move(b,b.velocity.x,b.velocity.y);if(lt(m.q(b.position.y),m.q(0))||gt(m.q(b.position.y),m.c(448.0))){b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(-1.0)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));b.angle = m.store(atan2(b.velocity.y,b.velocity.x));}if(lt(m.q(b.position.x),m.c(-24.0))||gt(m.q(b.position.x),m.c(408.0)))b.state = 0;return;}
 if(behavior==202){if(b.age==b.counters[0])remove_projectile(pool,index,100);return;}
 if(behavior>=203&&behavior<=206){const bool horizontal=behavior==203||behavior==205;auto& position=horizontal?b.position.x:b.position.y;position = m.store(m.add(m.q(position),m.q(horizontal?b.velocity.x:b.velocity.y)));if(behavior==203||behavior==206){if(lt(m.q(position),m.c(-8.0)))b.state = 0;}else if(gt(m.q(position),m.c(behavior==204?456.0:392.0)))b.state = 0;b.contactDisabled = p().integers[0]!=behavior-203u;return;}
 if(behavior==210){b.values[7] = b.position.x;b.values[8] = b.position.y;b.values[9] = b.angle;b.position.x = bullet(b.counters[0]).values[7];b.position.y = bullet(b.counters[0]).values[8];b.angle = bullet(b.counters[0]).values[9];return;}
 if(behavior==211){moveScaled(b);ease(b.speed,b.values[1],b.values[0]);clip(b,-32.0,416.0,-32.0,480.0);return;}
 if(behavior==215){move(b,b.values[0],b.values[1]);b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(b.values[2])));b.values[2] = m.store(m.mul(m.q(b.values[2]),m.q(b.values[3])));if(gt(m.q(b.position.y),m.q(p().reals[0]))&&gt(m.q(b.values[4]),m.q(b.values[1]))){b.values[0] = m.store(m.mul(m.sub(m.c(0.98),m.q(p().reals[1])),m.q(b.values[0])));b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0.95)));}if(lt(m.q(b.position.x),m.c(-8.0))||gt(m.q(b.position.x),m.c(392.0))||lt(m.q(b.position.y),m.c(-8.0)))b.state = 0;return;}
 if(behavior==217){if(signed_word(b.age)<0)return;moveScaled(b);if(signed_word(b.age)<=59)b.speed = m.store(m.mul(m.q(b.speed),m.c(0.95)));else if(signed_word(b.age)<=109)b.speed = m.store(m.add(m.add(m.mul(m.c(0.02),m.q(b.values[0])),m.c(0.08)),m.q(b.speed)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==218){const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(s.player.position.y),m.q(b.position.y)));const auto angle=m.store(atan2(dy,dx));auto value=cosine(angle);b.position.x = m.store(m.add(m.mul(value,m.c(0.5)),m.q(b.position.x)));value=sine(angle);b.position.y = m.store(m.add(m.mul(value,m.c(0.5)),m.q(b.position.y)));return;}
 if(behavior==220){moveScaled(b);b.speed = m.store(m.add(m.q(b.speed),m.c(0.03)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==221){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.x)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.y)));if(signed_word(b.age)<=19)b.values[0] = m.store(m.add(m.mul(m.i(b.counters[0]),m.q(b.values[1])),m.q(b.values[0])));else if(signed_word(b.age)<=49){b.speed = m.store(m.mul(m.q(b.speed),m.c(0.985)));b.values[0] = m.store(m.add(m.mul(m.i(b.counters[0]),m.c(0.05)),m.q(b.values[0])));}else if(signed_word(b.age)<=69){b.speed = m.store(m.add(m.q(b.speed),m.q(b.values[2])));b.values[0] = m.store(m.add(m.mul(m.i(b.counters[0]),m.c(0.02)),m.q(b.values[0])));}else b.speed = m.store(m.add(m.mul(m.q(b.values[2]),m.c(1.2)),m.q(b.speed)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==222||behavior==223){auto value=cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[3])),m.q(b.values[0])));value=sine(b.values[2]);auto dy=m.mul(value,m.q(b.values[3]));if(behavior==223)dy=m.mul(dy,m.c(0.9));b.position.y = m.store(m.add(dy,m.q(b.values[1])));if(behavior==222){b.values[2] = m.store(m.add(m.q(b.values[2]),m.q(b.values[4])));b.values[3] = m.store(m.sub(m.q(b.values[3]),m.q(b.values[5])));if(ge(m.c(2.0),m.q(b.values[3])))b.state = 0;}else{b.values[2] = m.store(m.add(m.mul(m.i(b.counters[0]),m.c(0.004)),m.q(b.values[2])));b.values[3] = m.store(m.add(m.q(b.values[3]),m.c(0.7)));if(le(m.c(420.0),m.q(b.values[3])))b.state = 0;}return;}
 if(behavior==226){move(b,b.velocity.x,b.velocity.y);b.angle = m.store(m.add(m.q(b.angle),m.q(b.values[0])));clip(b,-64.0,448.0,-64.0,512.0);return;}
 THKKD_THROW((std::out_of_range("Omniverse simple projectile behavior")));
}
}
