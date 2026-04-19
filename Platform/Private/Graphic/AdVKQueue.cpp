#include "Graphic/AdVKQueue.h"
namespace ve
{
    AdVKQueue::AdVKQueue(uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue queue,bool canPresent)
        :mQueueFamilyIndex(queueFamilyIndex),mQueueIndex(queueIndex),mHandle(queue),mCanPresent(canPresent)//赋值成员变量
    {
        LOG_T("{0}:Created queue{1} with family index {2}, queue index {3}, canPresent: {4}", __FUNCTION__, (void*)mHandle,mQueueFamilyIndex, mQueueIndex, mCanPresent);
    }

    void AdVKQueue::Submit(const std::vector<VkCommandBuffer> &commandBuffers,
                           const std::vector<VkSemaphore> &waitSemaphores,
                           const std::vector<VkSemaphore> &signalSemaphores,
                           VkFence fence)

{

        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
    VkSubmitInfo submitInfo = {

        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext = nullptr,
        .waitSemaphoreCount = static_cast<uint32_t>(waitSemaphores.size()),
        .pWaitSemaphores = waitSemaphores.data(),
        .pWaitDstStageMask = waitSemaphores.empty() ? nullptr : waitStages,
        .commandBufferCount = static_cast<uint32_t>(commandBuffers.size()),
        .pCommandBuffers = commandBuffers.data(),
        .signalSemaphoreCount = static_cast<uint32_t>(signalSemaphores.size()),
        .pSignalSemaphores = signalSemaphores.data()
    };
    CALL_VK(vkQueueSubmit(mHandle, 1, &submitInfo, fence));//不需要等待
}
}
