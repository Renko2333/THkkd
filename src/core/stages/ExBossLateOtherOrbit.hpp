#pragma once
#include "core/stages/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::normal123(){if(signed_word(p.game_frame)>=331)b().angle = m.store(m.add(m.mul(m.q(real(0)),m.q(real(4))),m.q(b().angle)));}
inline void Engine::normal124(){if(signed_word(p.game_frame)<331)return;b().angle = m.store(m.add(m.mul(m.q(real(1)),m.q(real(4))),m.q(b().angle)));auto value=math.cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.q(real(10))),m.c(0x6d1a60)));value=math.sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.q(real(10))),m.c(0x6d1af0)));b().values[0] = m.store(m.add(m.mul(m.q(real(3)),m.q(real(4))),m.q(b().values[0])));}
inline void Engine::normal125(){if(signed_word(p.game_frame)<331)return;auto value=m.q(real(1));value.negative=!value.negative;b().angle = m.store(m.add(m.mul(m.mul(value,m.c(0x6d1b98)),m.q(real(4))),m.q(b().angle)));}
inline void Engine::normal126(){if(signed_word(p.game_frame)>=331)b().angle = m.store(m.add(m.mul(m.mul(m.q(real(1)),m.c(0x6d1b98)),m.q(real(4))),m.q(b().angle)));}
inline void Engine::normal127(){b().position.x = m.store(m.add(m.mul(m.q(b().values[0]),m.c(0x6d1b90)),m.q(at(b().counters[0]).position.x)));b().position.y = m.store(m.sub(m.q(at(b().counters[0]).position.y),m.mul(m.q(b().values[0]),m.c(0x6d1b88))));}
inline void Engine::normal192(){b().position.y = m.store(m.add(m.q(b().position.y),m.q(real(10))));if(compare(m.c(0x6d1a68),m.q(b().position.y))<0)b().state = 0;}
inline void Engine::normal193(){b().position.y = m.store(m.add(m.q(b().position.y),m.q(real(10))));if(p.integers[1]==1){const auto first=m.add(m.sub(m.q(at(b().counters[0]).position.x),m.q(real(8))),m.q(real(2)));const auto second=m.sub(m.q(at(b().counters[1]).position.x),m.q(real(9)));b().position.x = m.store(m.add(first,second));}else b().position.x = constant(0x6d1a70);if(compare(m.c(0x6d1a68),m.q(b().position.y))<0)b().state = 0;}
}}
