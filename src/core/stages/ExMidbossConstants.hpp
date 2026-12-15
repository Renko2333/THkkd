#pragma once
#include "core/shared/ThrowGuard.hpp"
#include <array>
#include <cstdint>
#include <stdexcept>
namespace kaikeidou { namespace ex_midboss_detail {

inline const char* spell_name(std::uint32_t a){switch(a){
case 0x6c5f8c:return "\xc2\xfa\xb3\xb1\xa1\xb8\xd1\xce\xd3\xaf\xd6\xe9\xa1\xb9";
case 0x6c5f9c:return "\xc2\xe4\xb3\xb1\xa1\xb8\xd1\xce\xb8\xc9\xd6\xe9\xa1\xb9";
case 0x6c5fac:return "\xc9\xf1\xc3\xd8\xa1\xb8\xb3\xf6\xd1\xce\xb5\xc4\xc9\xf1\xc3\xd8\xca\xaf\xbe\xca\xa1\xb9";
default:THKKD_THROW((std::out_of_range("EX midboss spell name")));}}
}}
