// 对话读取的共享状态和平台调用边界；句柄表保留原排列。
#pragma once
#include <cstdint>
namespace kaikeidou {
struct DialogueServices {
    virtual ~DialogueServices()=default;
    virtual std::int32_t allocate_boss(std::uint32_t kind)=0;
    virtual void music(std::uint32_t track,std::uint32_t mode)=0;

};
}
