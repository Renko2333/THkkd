// 182/184插值中的零除结果在本模块保留，有限计算仍使用公共精度运算。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
struct InterpolationValue{
    binary_float::Number finite{};std::uint64_t special=0;
    bool nan()const{return special&&(special&fp::fractionMask)!=0;}
    bool negative()const{return special?(special>>63)!=0:finite.negative;}
    static InterpolationValue bits(std::uint64_t v,const PreciseMath& m){if((v&fp::exponentMask)==fp::infinity)return {{},(v&fp::fractionMask)?v|fp::quietNaNBit:v};return {m.load(v),0};}
    std::uint64_t store(const PreciseMath& m)const{return special?special:m.store(finite);}
};
inline InterpolationValue interpolation_add(InterpolationValue a,InterpolationValue b,const PreciseMath& m){if(a.nan())return a;if(b.nan())return b;if(a.special&&b.special)return a.negative()==b.negative()?a:InterpolationValue{{},fp::indefinite};if(a.special)return a;if(b.special)return b;return {m.add(a.finite,b.finite),0};}
inline InterpolationValue interpolation_sub(InterpolationValue a,InterpolationValue b,const PreciseMath& m){if(a.nan())return a;if(b.nan())return b;if(b.special)b.special^=fp::signMask;else b.finite.negative=!b.finite.negative;return interpolation_add(a,b,m);}
inline InterpolationValue interpolation_mul(InterpolationValue a,InterpolationValue b,const PreciseMath& m){if(a.nan())return a;if(b.nan())return b;if(a.special||b.special){if((!a.special&&!a.finite.mantissa)||(!b.special&&!b.finite.mantissa))return {{},fp::indefinite};return {{},a.negative()!=b.negative()?fp::negativeInfinity:fp::infinity};}return {m.mul(a.finite,b.finite),0};}
inline void interpolate(ProjectilePools& pool,Projectile& child,std::uint32_t denominator,const PreciseMath& m){
    const auto age=child.age;InterpolationValue ratio;
    if(!denominator)ratio.special=!age?fp::indefinite:signedWord(age)<0?fp::negativeInfinity:fp::infinity;
    else ratio=InterpolationValue::bits(m.store(m.div(m.integer(age),m.integer(denominator))),m);
    ProjectileLinks links(pool);
    for(auto axis:{&Position::x,&Position::y}){const auto& first=links[child.counters[0]];const auto& second=links[child.counters[1]];const auto delta=interpolation_sub(InterpolationValue::bits(second.position.*axis,m),InterpolationValue::bits(first.position.*axis,m),m);const auto product=interpolation_mul(delta,ratio,m);child.position.*axis = interpolation_add(product,InterpolationValue::bits(first.position.*axis,m),m).store(m);}
}
inline bool interpolation_outside(std::uint64_t value,double low,double high,const PreciseMath& m){if((value&fp::exponentMask)==fp::infinity)return(value&fp::fractionMask)==0;return compare(m.constant(low),m.load(value))>0||compare(m.constant(high),m.load(value))<0;}
}}
