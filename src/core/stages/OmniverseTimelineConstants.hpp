#pragma once
#include "core/shared/ThrowGuard.hpp"
#include <array>
#include <cstdint>
#include <stdexcept>
namespace kaikeidou::omniverse_timeline_detail {

inline constexpr std::array<std::uint8_t,17> name_6c5b28{{161,184,210,254,201,241,188,210,181,196,188,217,195,194,161,185,0}};
inline constexpr std::array<std::uint8_t,14> name_6c5b40{{161,184,68,78,65,181,196,196,184,197,174,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5b54{{161,184,200,203,192,224,195,240,205,246,180,243,186,233,203,174,161,185,0}};
inline constexpr std::array<std::uint8_t,21> name_6c5b68{{161,184,180,180,212,236,181,216,199,242,181,196,194,189,186,163,191,213,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5b80{{161,184,201,171,188,180,202,199,191,213,215,223,194,237,181,198,161,185,0}};
inline constexpr std::array<std::uint8_t,17> name_6c5b94{{161,184,66,105,114,116,104,100,97,121,32,69,118,101,161,185,0}};
inline constexpr std::array<std::uint8_t,17> name_6c5bac{{161,184,214,199,187,219,202,247,181,196,198,244,202,190,161,185,0}};
inline constexpr std::array<std::uint8_t,15> name_6c5bc0{{161,184,200,203,201,223,192,242,192,242,203,191,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5bd0{{161,184,201,250,209,206,181,196,176,215,201,171,214,174,208,199,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5be4{{161,184,203,192,201,250,211,208,195,252,183,180,197,209,213,223,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5c00{{161,184,181,216,214,174,209,206,163,172,202,192,214,174,185,226,161,185,0}};
inline constexpr std::array<std::uint8_t,23> name_b410e6{{161,184,201,250,179,246,203,192,205,246,181,196,186,218,201,171,214,174,208,199,161,185,0}};
inline constexpr std::array<std::uint8_t,19> name_6c5c2c{{161,184,203,192,201,250,211,208,195,252,183,180,197,209,213,223,161,185,0}};
inline constexpr std::array<std::uint8_t,13> name_6c5c44{{161,184,184,252,182,224,181,196,185,226,161,185,0}};
template<class Target> inline void copy_name(Target& target,std::uint32_t address){switch(address){
case 0x6c5b28:stage6_boss_timeline_detail::copy_name(target,name_6c5b28,0);return;
case 0x6c5b40:stage6_boss_timeline_detail::copy_name(target,name_6c5b40,0);return;
case 0x6c5b54:stage6_boss_timeline_detail::copy_name(target,name_6c5b54,0);return;
case 0x6c5b68:stage6_boss_timeline_detail::copy_name(target,name_6c5b68,0);return;
case 0x6c5b80:stage6_boss_timeline_detail::copy_name(target,name_6c5b80,0);return;
case 0x6c5b94:stage6_boss_timeline_detail::copy_name(target,name_6c5b94,0);return;
case 0x6c5bac:stage6_boss_timeline_detail::copy_name(target,name_6c5bac,0);return;
case 0x6c5bc0:stage6_boss_timeline_detail::copy_name(target,name_6c5bc0,0);return;
case 0x6c5bd0:stage6_boss_timeline_detail::copy_name(target,name_6c5bd0,0);return;
case 0x6c5be4:stage6_boss_timeline_detail::copy_name(target,name_6c5be4,0);return;
case 0x6c5c00:stage6_boss_timeline_detail::copy_name(target,name_6c5c00,0);return;
case 0xb410e6:stage6_boss_timeline_detail::copy_name(target,name_b410e6,2);return;
case 0x6c5c2c:stage6_boss_timeline_detail::copy_name(target,name_6c5c2c,0);return;
case 0x6c5c44:stage6_boss_timeline_detail::copy_name(target,name_6c5c44,0);return;
default:THKKD_THROW((std::out_of_range("Omniverse spell name")));}}
}
