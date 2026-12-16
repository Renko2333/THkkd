#pragma once
#include "simulation/Float3.hpp"
#include "simulation/Position.hpp"
#include <type_traits>
namespace kaikeidou::checkpoint::detail {
template <class Stream> struct Fields {
    Stream stream;
    template <class T> constexpr void one(T& value) {
        using V = std::remove_const_t<T>;
        if constexpr (std::is_enum_v<V>) {
            auto number = static_cast<std::underlying_type_t<V>>(value);
            stream.number(number);
            if constexpr (!std::is_const_v<T>) value = static_cast<V>(number);
        } else if constexpr (std::is_integral_v<V>)
            stream.number(value);
        else if constexpr (std::is_same_v<V, Position>)
            (*this)(value.x, value.y);
        else if constexpr (std::is_same_v<V, Float3>)
            (*this)(value.x, value.y, value.z);
        else
            for (auto& item : value)
                one(item);
    }
    template <class... T> constexpr void operator()(T&... values) { (one(values), ...); }
};

}
