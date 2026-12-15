#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/ExtendedMath.hpp"
#include "core/stages/OmniverseBehaviorContext.hpp"
#include "core/stages/OmniverseBehaviorEmitter.hpp"
#include "core/stages/Stage6BossTimelineColoredEffect.hpp"
#include "core/shared/CircleCollision.hpp"
namespace kaikeidou::omniverse_behavior_detail {
using namespace extended;
struct Engine {
 EnemyPool& enemies;ProjectilePools& pool;OmniverseBehaviorContext& s;Random& random;RandomPrecision precision;GameMath& math;OmniverseBehaviorServices& services;std::uint32_t index,behavior;ExtendedMath m;
 ProjectileLinks links{pool};
 Enemy& enemy(std::uint32_t i){ return stageEnemy(enemies,s.boss,i); }
 Projectile& bullet(std::uint32_t i){ return links[i]; }
 Effect& effect(std::uint32_t i){return i==0xffffffffu?s.effect_prefix:s.effects.effects[i];}
 StageState& p(){return s.parameters;}std::uint32_t frame(){return p().frame;}
 Number sine(std::uint64_t angle){return extended::sine(math,angle);}Number cosine(std::uint64_t angle){return extended::cosine(math,angle);}
 Number atan2(std::uint64_t y,std::uint64_t x){return extended::atan2(math,y,x);}
 Number rnd(double amount){return random.real_number(crt_sse2::bits(amount),precision);}std::uint32_t random_integer(std::uint32_t max){return random.integer_bits(max,precision,true);}
 std::int32_t allocate(std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend=0,std::uint32_t delayed=0){return allocate_projectile(pool,{kind,group,color,blend,255,delayed,41});}
 void emit(const ProjectileEmission& emission){omniverse_behavior_emit(pool,emission,s.player,p(),random,precision,math);}
 void ease(std::uint64_t& value,std::uint64_t target,std::uint64_t divisor) {
     value = m.store(m.add(m.div(m.sub(m.load(target),m.load(value)),m.load(divisor)),m.load(value)));
 }
 void move(Projectile& b, std::uint64_t vx, std::uint64_t vy) {
     b.position.x=m.store(m.add(m.load(vx),m.load(b.position.x)));
     b.position.y=m.store(m.add(m.load(vy),m.load(b.position.y)));
 }
 void moveScaled(Projectile& b) {
     b.position.x=m.store(m.add(m.mul(m.load(b.velocity.x),m.load(b.speed)),m.load(b.position.x)));
     b.position.y=m.store(m.add(m.mul(m.load(b.velocity.y),m.load(b.speed)),m.load(b.position.y)));
 }
 void clip(Projectile& b,double left,double right,double top,double bottom) {
     if(gt(m.load(b.position.y),m.constant(bottom))||lt(m.load(b.position.y),m.constant(top))||gt(m.load(b.position.x),m.constant(right))||lt(m.load(b.position.x),m.constant(left))) b.state=0;
 }
 void bubble();
 void simple_enemy();void enemy139();void enemy141();void enemy142();void enemy143();void enemy144();void enemy146_150();
 void simple_projectile();void projectile194();void projectile195();void projectile197();void projectile199_201();void projectile207();void projectile209();void projectile212();void projectile213();void projectile214();void projectile216();void projectile219();void projectile224();void projectile225();
 void ring_initial();void ring_waves();void ring_fade();void ring_groups(std::uint32_t phase);void ring_final();
 void finish_ring_child(Projectile& child){auto value=cosine(child.values[2]);child.position.x = m.store(m.add(m.mul(value,m.load(child.values[3])),m.load(child.values[0])));value=sine(child.values[2]);child.position.y = m.store(m.add(m.mul(value,m.load(child.values[3])),m.load(child.values[1])));child.behavior = 222;child.animationFrame = 0;}
 void ring_effect(std::uint32_t channel,std::uint64_t x,std::uint64_t y){const auto color=services.color(channel,channel,channel);allocate_effect(s.effects,pool.sound_triggers,{10,color,x,y});}
};
}
