#ifndef ADUUID_H
#define ADUUID_H
#include"AdEngine.h"
namespace ve
{
    
    
    class AdUUID{
        public:
       
        AdUUID();
        AdUUID(uint32_t uuid);
        AdUUID(const AdUUID&) = default; // 默认复制构造函数
        operator uint32_t() const { return static_cast<uint32_t>(mUUID); } // 隐式转换为 uint32_t，方便使用
        uint64_t mUUID;
    };

}

//教会 C++ 标准库如何计算 AdUUID 的哈希值
namespace std
{
    template <>
//     //// ❌ 这是定义通用模板
// template<typename T>
// struct hash {
//     // 对所有类型都适用
// };

// // ✓ 这是特化一个模板
// template <>
// struct hash<int> {
//     // 只对 int 这个特定类型生效
// };
    struct hash<ve::AdUUID>
    {
        size_t operator()(const ve::AdUUID &uuid) const
        {
            return hash<uint64_t>()(uuid.mUUID); // hash<uint64_t> 是 C++ 标准库里的一个"哈希计算器类"，这个 () 是创建一个它的临时对象，使用 uint64_t 的哈希函数来计算 AdUUID 的哈希值
        }
    };
}
#endif