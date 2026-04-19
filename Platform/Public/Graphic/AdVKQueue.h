#ifndef AD_VK_QUEUE_H
#define AD_VK_QUEUE_H
#include "AdVKCommon.h"
namespace ve
{
    class AdVKQueue
    {
    public:
        AdVKQueue(uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue queue,bool canPresent);
        void WaitIdle() const//等待队列空闲
        {
            // 队列空闲意味着所有提交的命令都已完成执行
            CALL_VK(vkQueueWaitIdle(mHandle));
        }
        ~AdVKQueue()=default;
        VkQueue GetHandle() const { return mHandle; }

        void Submit(const std::vector<VkCommandBuffer> &commandBuffers,
                const std::vector<VkSemaphore> &waitSemaphores,
                const std::vector<VkSemaphore> &signalSemaphores,
                VkFence fence = VK_NULL_HANDLE);
    private:
        VkDevice mDevice;
        int32_t mQueueFamilyIndex;
        uint32_t mQueueIndex;
        VkQueue  mHandle;//该队列的引用
        bool mCanPresent;
    };
}
#endif
//管理队列信息