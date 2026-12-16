#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::bubble() {
    auto& bubble=pool.secondary[index];
    if(!bubble.phase || bubble.phase==1){
        if(bubble.phase==1) bubble.position.y=m.store(m.sub(m.load(bubble.position.y),m.constant(0.1)));
        ease(bubble.radius,bubble.targetRadius,crt_sse2::bits(20.0));
    }else if(bubble.phase==0xffffffffu){
        ease(bubble.radius,0,crt_sse2::bits(20.0));
        if(ge(m.load(0x3ff0000000000000ull),m.load(bubble.radius))) bubble.active=0;
    }
}
inline void Engine::simple_projectile(){
 auto& b=pool.bullets[index];
 if(behavior==196){auto value=sine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.constant(192.0)),m.constant(192.0)));b.position.y = m.store(m.add(m.mul(m.integer(b.counters[0]),m.load(s.stage.reals[3])),m.load(b.position.y)));b.values[0] = m.store(m.add(m.mul(m.integer(b.counters[0]),m.load(s.stage.reals[2])),m.load(b.values[0])));if(gt(m.load(b.position.y),m.constant(480.0))||lt(m.load(b.position.y),m.constant(-32.0)))b.state = 0;else if(compare(m.load(b.values[1]),m.load(0))!=0&&ge(m.integer(b.age),m.load(b.values[1])))b.state = 0;return;}
 if(behavior==198){move(b,b.velocity.x,b.velocity.y);if(lt(m.load(b.position.y),m.load(0))||gt(m.load(b.position.y),m.constant(448.0))){b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(-1.0)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));b.angle = m.store(atan2(b.velocity.y,b.velocity.x));}if(lt(m.load(b.position.x),m.constant(-24.0))||gt(m.load(b.position.x),m.constant(408.0)))b.state = 0;return;}
 if(behavior==202){if(b.age==b.counters[0])remove_projectile(pool,index,100);return;}
 if(behavior>=203&&behavior<=206){const bool horizontal=behavior==203||behavior==205;auto& position=horizontal?b.position.x:b.position.y;position = m.store(m.add(m.load(position),m.load(horizontal?b.velocity.x:b.velocity.y)));if(behavior==203||behavior==206){if(lt(m.load(position),m.constant(-8.0)))b.state = 0;}else if(gt(m.load(position),m.constant(behavior==204?456.0:392.0)))b.state = 0;b.contactDisabled = p().integers[0]!=behavior-203u;return;}
 if(behavior==210){b.values[7] = b.position.x;b.values[8] = b.position.y;b.values[9] = b.angle;b.position.x = bullet(b.counters[0]).values[7];b.position.y = bullet(b.counters[0]).values[8];b.angle = bullet(b.counters[0]).values[9];return;}
 if(behavior==211){moveScaled(b);ease(b.speed,b.values[1],b.values[0]);clip(b,-32.0,416.0,-32.0,480.0);return;}
 if(behavior==215){move(b,b.values[0],b.values[1]);b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[2])));b.values[2] = m.store(m.mul(m.load(b.values[2]),m.load(b.values[3])));if(gt(m.load(b.position.y),m.load(p().reals[0]))&&gt(m.load(b.values[4]),m.load(b.values[1]))){b.values[0] = m.store(m.mul(m.sub(m.constant(0.98),m.load(p().reals[1])),m.load(b.values[0])));b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.95)));}if(lt(m.load(b.position.x),m.constant(-8.0))||gt(m.load(b.position.x),m.constant(392.0))||lt(m.load(b.position.y),m.constant(-8.0)))b.state = 0;return;}
 if(behavior==217){if(signedWord(b.age)<0)return;moveScaled(b);if(signedWord(b.age)<=59)b.speed = m.store(m.mul(m.load(b.speed),m.constant(0.95)));else if(signedWord(b.age)<=109)b.speed = m.store(m.add(m.add(m.mul(m.constant(0.02),m.load(b.values[0])),m.constant(0.08)),m.load(b.speed)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==218){const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(b.position.y)));const auto angle=m.store(atan2(dy,dx));auto value=cosine(angle);b.position.x = m.store(m.add(m.mul(value,m.constant(0.5)),m.load(b.position.x)));value=sine(angle);b.position.y = m.store(m.add(m.mul(value,m.constant(0.5)),m.load(b.position.y)));return;}
 if(behavior==220){moveScaled(b);b.speed = m.store(m.add(m.load(b.speed),m.constant(0.03)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==221){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.x)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.y)));if(signedWord(b.age)<=19)b.values[0] = m.store(m.add(m.mul(m.integer(b.counters[0]),m.load(b.values[1])),m.load(b.values[0])));else if(signedWord(b.age)<=49){b.speed = m.store(m.mul(m.load(b.speed),m.constant(0.985)));b.values[0] = m.store(m.add(m.mul(m.integer(b.counters[0]),m.constant(0.05)),m.load(b.values[0])));}else if(signedWord(b.age)<=69){b.speed = m.store(m.add(m.load(b.speed),m.load(b.values[2])));b.values[0] = m.store(m.add(m.mul(m.integer(b.counters[0]),m.constant(0.02)),m.load(b.values[0])));}else b.speed = m.store(m.add(m.mul(m.load(b.values[2]),m.constant(1.2)),m.load(b.speed)));clip(b,-20.0,404.0,-20.0,468.0);return;}
 if(behavior==222||behavior==223){auto value=cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[3])),m.load(b.values[0])));value=sine(b.values[2]);auto dy=m.mul(value,m.load(b.values[3]));if(behavior==223)dy=m.mul(dy,m.constant(0.9));b.position.y = m.store(m.add(dy,m.load(b.values[1])));if(behavior==222){b.values[2] = m.store(m.add(m.load(b.values[2]),m.load(b.values[4])));b.values[3] = m.store(m.sub(m.load(b.values[3]),m.load(b.values[5])));if(ge(m.constant(2.0),m.load(b.values[3])))b.state = 0;}else{b.values[2] = m.store(m.add(m.mul(m.integer(b.counters[0]),m.constant(0.004)),m.load(b.values[2])));b.values[3] = m.store(m.add(m.load(b.values[3]),m.constant(0.7)));if(le(m.constant(420.0),m.load(b.values[3])))b.state = 0;}return;}
 if(behavior==226){move(b,b.velocity.x,b.velocity.y);b.angle = m.store(m.add(m.load(b.angle),m.load(b.values[0])));clip(b,-64.0,448.0,-64.0,512.0);return;}
 THKKD_THROW((std::out_of_range("Omniverse simple projectile behavior")));
}
}
