#include "ECS/AdUUID.h"
#include <random>
namespace ve{

static std::random_device s_rd; // 用于生成随机数种子
static std::mt19937_64 s_gen(s_rd()); // 使用64位的梅森旋转算法生成器，种子来自随机设备
static std::uniform_int_distribution<uint32_t> s_uniformDistribution(1,UINT32_MAX);//
AdUUID::AdUUID() : mUUID(s_uniformDistribution(s_gen)) // 默认构造函数，生成一个随机的UUID
{}
AdUUID::AdUUID(uint32_t uuid) : mUUID(uuid) // 构造函数，接受一个uint32_t类型的UUID
{}

}