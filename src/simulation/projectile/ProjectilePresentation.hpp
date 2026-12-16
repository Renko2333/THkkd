// 原61D450调度及三状态绘制函数的持久状态切片；绘图边界按无状态处理。
#pragma once
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/Random.hpp"
namespace kaikeidou {
namespace projectile_presentation_detail {
inline void present(Projectile& bullet,Random& random,RandomPrecision precision,bool sse_conversion){
    if(bullet.kind==22){
        bullet.animationTicks = bullet.animationTicks+1u;
        if(bullet.animationTicks==10){
            bullet.animationFrame = bullet.animationFrame+1u;
            if(bullet.animationFrame==4)bullet.animationFrame = 0;
            const auto next=random.integer_bits(5,precision,sse_conversion);
            bullet.animationTicks = next;
        }
    }else if(bullet.state==1&&bullet.kind==37)bullet.opacity = 255;
}
}
inline void update_projectile_presentation(ProjectilePools& pools,Random& random,RandomPrecision precision,bool sse_conversion=true){
    for(std::size_t group=0;group<3;++group){
        const auto begin=group*1000,end=begin+1000;
        for(auto i=begin;i<end;++i){auto& b=pools.bullets[i];if(b.state==1&&b.blend==0)projectile_presentation_detail::present(b,random,precision,sse_conversion);}
        for(auto i=begin;i<end;++i){auto& b=pools.bullets[i];if(b.state==1&&b.blend==2&&b.opacity==255)projectile_presentation_detail::present(b,random,precision,sse_conversion);}
        for(auto i=begin;i<end;++i){auto& b=pools.bullets[i];const auto state=b.state;
            if(state==2||state==3||(state==1&&b.blend!=0&&(b.blend!=2||b.opacity!=255)))
                projectile_presentation_detail::present(b,random,precision,sse_conversion);
        }
    }
}
}
