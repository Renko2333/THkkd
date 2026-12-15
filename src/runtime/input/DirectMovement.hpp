#pragma once
#include "core/frontend/ReplayGameplayInput.hpp"
#include "runtime/input/DirectInput.hpp"
#include <cmath>
namespace kaikeidou {
bool apply_direct_movement(DirectMotionState& motion, std::uint64_t& x,std::uint64_t& y,std::uint64_t old_x,std::uint64_t old_y,
    std::uint64_t speed,std::uint32_t state,std::uint32_t cursor,bool replay);
void sync_direct_speeds(DirectMotionState& motion, std::uint64_t fast_bits,std::uint64_t slow_bits);
namespace movement_detail {
inline double real_quad(std::uint64_t bits){double out;std::memcpy(&out,&bits,8);return out;}
struct DirectionFlags{bool left=false,right=false,down=false;};
inline DirectionFlags direction_from_delta(double dx,double dy)noexcept{
    const double ax=std::abs(dx),ay=std::abs(dy);
    if(std::hypot(ax,ay)<=0.05)return {};
    constexpr double kTan22_5=0.41421356237309505;
    DirectionFlags out;
    if(ax>ay*kTan22_5){out.left=dx<0.0;out.right=dx>0.0;}
    out.down=dy>ax*kTan22_5;
    return out;
}
}
template<class Memory>ReplayGameplayInputOutcome move_player(DirectMotionState& motion, Memory& memory,PlayerShotFireInput& physical,bool replay_variant,unsigned precision){
    const auto& input = motion.buf;
    if (!input.touch_enabled && !input.replay_has_motion)
        return update_replay_gameplay_movement(memory,physical,replay_variant,precision);
    if (input.touch_enabled) sync_direct_speeds(motion,memory.quad(0xa8ce18),memory.quad(0xa8ce28));
    const auto old_x=memory.quad(0xa8cdf8),old_y=memory.quad(0xa8ce00);
    auto outcome=update_replay_gameplay_movement(memory,physical,replay_variant,precision);
    auto x=memory.quad(0xa8cdf8),y=memory.quad(0xa8ce00);
    const bool blocked=outcome.dead_return;
    const auto slow=outcome.input.slow&&!(outcome.input.slow>>31);
    const bool replay_playback=memory.word(0xb4310c)!=0;
    if(apply_direct_movement(motion,x,y,old_x,old_y,memory.quad(slow?0xa8ce28:0xa8ce18),blocked?1:0,
        memory.word(0xb43110),replay_playback)){
        memory.quad(0xa8cdf8,x);memory.quad(0xa8ce00,y);
        const auto dir=movement_detail::direction_from_delta(
            movement_detail::real_quad(x)-movement_detail::real_quad(old_x),
            movement_detail::real_quad(y)-movement_detail::real_quad(old_y));
        if (replay_playback) {
            auto buttons = memory.word(0xb43108);
            if (!(buttons & 6u)) buttons |= dir.left ? 2u : dir.right ? 4u : 0u;
            if (!(buttons & 8u) && dir.down) buttons |= 1u;
            memory.word(0xb43108,buttons);
        } else {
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
        }
        memory.reconcile();
    }
    return outcome;
}
}
