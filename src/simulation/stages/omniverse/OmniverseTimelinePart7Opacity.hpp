#pragma once
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part7_opacity(){
 const auto distance_extended=[&](std::uint64_t x,std::uint64_t y,Projectile& b){const auto dx=m.store(m.sub(m.load(x),m.load(b.position.x))),dy=m.store(m.sub(m.load(y),m.load(b.position.y)));return extended::sqrt(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision);};
 const auto distance=[&](std::uint64_t x,std::uint64_t y,Projectile& b){return m.store(distance_extended(x,y,b));};
 const auto decrease=[](Projectile& b,std::uint32_t amount){b.opacity = b.opacity-amount;};
 for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(s.player.position.x,s.player.position.y,b);if(ge(m.constant(96.0),m.load(dist))){const auto amount=192u-extended::convert(m.load(dist));decrease(b,amount);}}
 if(s.options_context.weapon==0){
  if(input.down(BattleKey::Shoot)){const bool slow=input.down(BattleKey::Focus);for(unsigned opt=0;opt<3;++opt){const auto x=m.store(m.sub(m.load(s.options.options[opt].position.x),m.constant(32.0))),y=m.store(m.sub(m.load(s.options.options[opt].position.y),m.constant(16.0)));
   for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);
    if(!slow){if(ge(m.constant(50.0),m.load(dist)))decrease(b,255);else if(ge(m.constant(255.0),m.load(dist))){const auto amount=255u-extended::convert(m.mul(m.div(m.sub(m.load(dist),m.constant(50.0)),m.constant(175.0)),m.constant(255.0)));decrease(b,amount);}}
    else if(ge(m.constant(250.0),m.load(dist))){const auto amount=i<2000?250u-extended::convert(m.load(dist)):90u-extended::convert(m.mul(m.div(m.load(dist),m.constant(25.0)),m.constant(9.0)));decrease(b,amount);}
   }
  }}
  for(unsigned shot=0;shot<80;++shot){const auto& source=s.shots.weapon[shot];if(source.active!=1)continue;const auto x=source.position.x,y=source.position.y;for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);if(ge(m.constant(100.0),m.load(dist))){const auto amount=20u-extended::convert(m.div(m.load(dist),m.constant(5.0)));decrease(b,amount);if(le(m.sub(m.load(source.position.y),m.load(s.player.position.y)),m.constant(60.0)))decrease(b,15);}}}
 }else if(s.options_context.weapon==1){
  if(input.down(BattleKey::Shoot)){const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(enemy().position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(enemy().position.y)));(void)m.store(extended::sqrt(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision));
   for(unsigned opt=0;opt<4;++opt){for(std::uint32_t i=2000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto radial=distance_extended(s.player.position.x,s.player.position.y,b);const auto delta=extended::absolute(m.store(m.sub(m.load(s.options.options[opt].offset.y),radial)));
    if(ge(m.constant(15.0),m.load(delta)))decrease(b,255);else if(ge(m.constant(30.0),m.load(delta))){const auto amount=255u-extended::convert(m.mul(m.div(m.sub(m.load(delta),m.constant(15.0)),m.constant(15.0)),m.constant(255.0)));decrease(b,amount);}
   }}
  }
 }else{
  for(unsigned shot=0;shot<16;++shot){const auto& source=s.shots.weapon[shot];if(source.active!=1)continue;const auto x=source.position.x,y=source.position.y;
   for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);
    if(i<2000){if(ge(m.mul(m.load(source.scale),m.constant(60.0)),m.load(dist))){const auto amount=extended::convert(m.mul(m.sub(m.mul(m.load(source.scale),m.constant(60.0)),m.load(dist)),m.constant(0.3)));decrease(b,amount);}}
    else if(ge(m.mul(m.load(source.scale),m.constant(50.0)),m.load(dist)))decrease(b,255);
    else if(ge(m.mul(m.load(source.scale),m.constant(100.0)),m.load(dist))){const auto numerator=m.sub(m.load(dist),m.mul(m.load(source.scale),m.constant(50.0)));const auto amount=255u-extended::convert(m.mul(m.div(numerator,m.mul(m.load(source.scale),m.constant(50.0))),m.constant(255.0)));decrease(b,amount);}
   }
  }
 }
 for(unsigned effect_index=0;effect_index<50;++effect_index){auto& f=effect_view(effect_index);if(f.active!=1)continue;const auto x=m.store(m.sub(m.load(f.position.x),m.constant(32.0))),y=m.store(m.sub(m.load(f.position.y),m.constant(16.0)));for(std::uint32_t i=2000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);if(ge(m.integer(f.age*6u),m.load(dist)))decrease(b,255);}}
}
}
