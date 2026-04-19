#ifndef AD_VK_COMMAND_BUFFER_H
#define AD_VK_COMMAND_BUFFER_H

#include "AdVKCommon.h"

namespace ve
{
    class AdVKDevice;

    class AdVKCommandPool{
        //后续根据需要添加命令池相关的成员函数和成员变量
        public:
        AdVKCommandPool(AdVKDevice *device,uint32_t queueFamilyIndex);
        ~AdVKCommandPool();
        VkCommandPool GetHandle() const { return mHandle; }
        std::vector<VkCommandBuffer> AllocateCommandBuffers(uint32_t count) const ;
        VkCommandBuffer AllocateCommandBuffer() const ;
         static   void BeginCommandBuffer(VkCommandBuffer commandBuffer);
         static   void EndCommandBuffer(VkCommandBuffer commandBuffer);
        private:
        AdVKDevice *mDevice;
        VkCommandPool mHandle;//句柄不用指针
        std::vector<VkCommandBuffer> mCommandBuffers;//命令缓冲区对象列表
    };


} // namespace ve

#endif // AD_VK_COMMAND_BUFFER_H
