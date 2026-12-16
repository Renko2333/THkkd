#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::normal123(){if(signedWord(p.frame)>=331)b().angle = m.store(m.add(m.mul(m.load(real(0)),m.load(real(4))),m.load(b().angle)));}
inline void Engine::normal124(){if(signedWord(p.frame)<331)return;b().angle = m.store(m.add(m.mul(m.load(real(1)),m.load(real(4))),m.load(b().angle)));auto value=trig::cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.load(real(10))),m.constant(192.0)));value=trig::sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.load(real(10))),m.constant(224.0)));b().values[0] = m.store(m.add(m.mul(m.load(real(3)),m.load(real(4))),m.load(b().values[0])));}
inline void Engine::normal125(){if(signedWord(p.frame)<331)return;auto value=m.load(real(1));value.negative=!value.negative;b().angle = m.store(m.add(m.mul(m.mul(value,m.constant(0.636)),m.load(real(4))),m.load(b().angle)));}
inline void Engine::normal126(){if(signedWord(p.frame)>=331)b().angle = m.store(m.add(m.mul(m.mul(m.load(real(1)),m.constant(0.636)),m.load(real(4))),m.load(b().angle)));}
inline void Engine::normal127(){b().position.x = m.store(m.add(m.mul(m.load(b().values[0]),m.constant(25.0)),m.load(at(b().counters[0]).position.x)));b().position.y = m.store(m.sub(m.load(at(b().counters[0]).position.y),m.mul(m.load(b().values[0]),m.constant(12.0))));}
inline void Engine::normal192(){b().position.y = m.store(m.add(m.load(b().position.y),m.load(real(10))));if(compare(m.constant(464.0),m.load(b().position.y))<0)b().state = 0;}
inline void Engine::normal193(){b().position.y = m.store(m.add(m.load(b().position.y),m.load(real(10))));if(p.integers[1]==1){const auto first=m.add(m.sub(m.load(at(b().counters[0]).position.x),m.load(real(8))),m.load(real(2)));const auto second=m.sub(m.load(at(b().counters[1]).position.x),m.load(real(9)));b().position.x = m.store(m.add(first,second));}else b().position.x = crt_sse2::bits(-999999.0);if(compare(m.constant(464.0),m.load(b().position.y))<0)b().state = 0;}
}}
