#pragma once
#include "core/frontend/ReplayGameplayInput.hpp"
#include <cmath>
namespace kaikeidou {
bool apply_direct_movement(std::uint64_t& x,std::uint64_t& y,std::uint64_t old_x,std::uint64_t old_y,
    std::uint64_t speed,std::uint32_t state,std::uint32_t frame,std::uint32_t cursor,bool replay);
void sync_direct_speeds(std::uint64_t fast_bits,std::uint64_t slow_bits);
namespace movement_detail {
inline double real_quad(std::uint64_t bits){double out;std::memcpy(&out,&bits,8);return out;}
struct DirectionFlags{bool left=false,right=false,up=false,down=false;};
inline DirectionFlags direction_from_delta(double dx,double dy)noexcept{
    const double ax=std::abs(dx),ay=std::abs(dy);
    if(std::hypot(ax,ay)<=0.05)return {};
    constexpr double kTan22_5=0.41421356237309505;
    DirectionFlags out;
    if(ax>ay*kTan22_5){out.left=dx<0.0;out.right=dx>0.0;}
    if(ay>ax*kTan22_5){out.up=dy<0.0;out.down=dy>0.0;}
    return out;
}
}
template<class Memory>ReplayGameplayInputOutcome direct_update_replay_gameplay_movement(Memory& memory,PlayerShotFireInput& physical,bool replay_variant,unsigned precision){
    sync_direct_speeds(memory.quad(0xa8ce18),memory.quad(0xa8ce28));
    const auto old_x=memory.quad(0xa8cdf8),old_y=memory.quad(0xa8ce00);
    auto outcome=update_replay_gameplay_movement(memory,physical,replay_variant,precision);
    auto x=memory.quad(0xa8cdf8),y=memory.quad(0xa8ce00);
    const bool blocked=outcome.dead_return;
    const auto slow=outcome.input.slow&&!(outcome.input.slow>>31);
    const bool replay_playback=memory.word(0xb4310c)!=0;
    if(apply_direct_movement(x,y,old_x,old_y,memory.quad(slow?0xa8ce28:0xa8ce18),blocked?1:0,
        memory.word(0xb3e2e8),memory.word(0xb43110),replay_playback)){
        memory.quad(0xa8cdf8,x);memory.quad(0xa8ce00,y);
        if(!replay_playback&&!blocked){
            const auto dir=movement_detail::direction_from_delta(
                movement_detail::real_quad(x)-movement_detail::real_quad(old_x),
                movement_detail::real_quad(y)-movement_detail::real_quad(old_y));
            const auto set_dir=[&](std::uint32_t binding_addr,std::uint32_t opposite_addr,bool active){
                if(!active)return;
                const auto b=memory.word(binding_addr),opp=memory.word(opposite_addr);
                if(b<16u&&(opp>=16u||memory.word(0xa72208u+opp*4u)==0u)){
                    const auto addr=0xa72208u+b*4u;
                    if(memory.word(addr)==0u)memory.word(addr,1u);
                }
            };
            set_dir(0xa733dc,0xa733e0,dir.left);
            set_dir(0xa733e0,0xa733dc,dir.right);
            set_dir(0xa733e8,0xa733e4,dir.down);
            if(replay_variant){
                const auto bits=(dir.down?1u:0u)|(dir.left?2u:0u)|(dir.right?4u:0u)|(dir.up?8u:0u);
                if(bits!=0u&&(memory.word(0xb43108)&0x0fu)==0u){
                    memory.word(0xb43108,memory.word(0xb43108)|bits);
                }
            }
        }
        memory.reconcile();
    }
    return outcome;
}
}
