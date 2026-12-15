#pragma once
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part7_opacity(){
 const auto distance_extended=[&](std::uint64_t x,std::uint64_t y,Projectile& b){const auto dx=m.store(m.sub(m.q(x),m.q(b.position.x))),dy=m.store(m.sub(m.q(y),m.q(b.position.y)));return omniverse_timeline_sqrt(m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy)))),m.precision);};
 const auto distance=[&](std::uint64_t x,std::uint64_t y,Projectile& b){return m.store(distance_extended(x,y,b));};
 const auto decrease=[](Projectile& b,std::uint32_t amount){b.opacity = b.opacity-amount;};
 for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(s.player.position.x,s.player.position.y,b);if(ge(m.c(0x6d1c58),m.q(dist))){const auto amount=192u-omniverse_timeline_convert(m.q(dist));decrease(b,amount);}}
 if(s.phase.weapon==0){
  if(read(4)!=0){const bool slow=read(6)!=0;for(unsigned opt=0;opt<3;++opt){const auto x=m.store(m.sub(m.q(s.options.options[opt].position.x),m.c(0x6d1e48))),y=m.store(m.sub(m.q(s.options.options[opt].position.y),m.c(0x6d1e20)));
   for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);
    if(!slow){if(ge(m.c(0x6d1a88),m.q(dist)))decrease(b,255);else if(ge(m.c(0x6a7eb8),m.q(dist))){const auto amount=255u-omniverse_timeline_convert(m.mul(m.div(m.sub(m.q(dist),m.c(0x6d1a88)),m.c(0x6d2c18)),m.c(0x6a7eb8)));decrease(b,amount);}}
    else if(ge(m.c(0x6d1ec8),m.q(dist))){const auto amount=i<2000?250u-omniverse_timeline_convert(m.q(dist)):90u-omniverse_timeline_convert(m.mul(m.div(m.q(dist),m.c(0x6d1b90)),m.c(0x6d2658)));decrease(b,amount);}
   }
  }}
  for(unsigned shot=0;shot<80;++shot){const auto& source=s.player_shots.weapon[shot];if(source.active!=1)continue;const auto x=source.position.x,y=source.position.y;for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);if(ge(m.c(0x6b25b8),m.q(dist))){const auto amount=20u-omniverse_timeline_convert(m.div(m.q(dist),m.c(0x6d1910)));decrease(b,amount);if(le(m.sub(m.q(source.position.y),m.q(s.player.position.y)),m.c(0x6d1aa8)))decrease(b,15);}}}
 }else if(s.phase.weapon==1){
  if(read(4)!=0){const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(enemy().position.x))),dy=m.store(m.sub(m.q(s.player.position.y),m.q(enemy().position.y)));(void)m.store(omniverse_timeline_sqrt(m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy)))),m.precision));
   for(unsigned opt=0;opt<4;++opt){for(std::uint32_t i=2000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto radial=distance_extended(s.player.position.x,s.player.position.y,b);const auto delta=omniverse_timeline_absolute(m.store(m.sub(m.q(s.options.options[opt].offset.y),radial)));
    if(ge(m.c(0x6d1ba8),m.q(delta)))decrease(b,255);else if(ge(m.c(0x6b25f8),m.q(delta))){const auto amount=255u-omniverse_timeline_convert(m.mul(m.div(m.sub(m.q(delta),m.c(0x6d1ba8)),m.c(0x6d1ba8)),m.c(0x6a7eb8)));decrease(b,amount);}
   }}
  }
 }else{
  for(unsigned shot=0;shot<16;++shot){const auto& source=s.player_shots.weapon[shot];if(source.active!=1)continue;const auto x=source.position.x,y=source.position.y;
   for(std::uint32_t i=1000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);
    if(i<2000){if(ge(m.mul(m.q(source.scale),m.c(0x6d1aa8)),m.q(dist))){const auto amount=omniverse_timeline_convert(m.mul(m.sub(m.mul(m.q(source.scale),m.c(0x6d1aa8)),m.q(dist)),m.c(0x6d1920)));decrease(b,amount);}}
    else if(ge(m.mul(m.q(source.scale),m.c(0x6d1a88)),m.q(dist)))decrease(b,255);
    else if(ge(m.mul(m.q(source.scale),m.c(0x6b25b8)),m.q(dist))){const auto numerator=m.sub(m.q(dist),m.mul(m.q(source.scale),m.c(0x6d1a88)));const auto amount=255u-omniverse_timeline_convert(m.mul(m.div(numerator,m.mul(m.q(source.scale),m.c(0x6d1a88))),m.c(0x6a7eb8)));decrease(b,amount);}
   }
  }
 }
 for(unsigned effect_index=0;effect_index<50;++effect_index){auto& f=effect_view(effect_index);if(f.active!=1)continue;const auto x=m.store(m.sub(m.q(f.position.x),m.c(0x6d1e48))),y=m.store(m.sub(m.q(f.position.y),m.c(0x6d1e20)));for(std::uint32_t i=2000;i<3000;++i){auto& b=bullet(i);if(b.state!=1)continue;const auto dist=distance(x,y,b);if(ge(m.i(f.age*6u),m.q(dist)))decrease(b,255);}}
}
}
