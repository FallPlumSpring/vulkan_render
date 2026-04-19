#include "render/AdRender.h"
#include "AdApplication.h"
namespace ve
{
    AdRender::AdRender()
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

        mImageAvailableSemaphores.resize(RENDER_NUM_BUFFER);
        mSubmitSemaphores.resize(RENDER_NUM_BUFFER);
        mFrameFences.resize(RENDER_NUM_BUFFER);

        VkSemaphoreCreateInfo semaphoreInfo{

            .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0};

        VkFenceCreateInfo fenceInfo{
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            .pNext = nullptr,
            .flags = VK_FENCE_CREATE_SIGNALED_BIT // 创建时就设置为已触发状态，避免第一次等待时死锁
        };

        for (size_t i = 0; i < RENDER_NUM_BUFFER; i++)
        {

            CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &mImageAvailableSemaphores[i]));
            CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &mSubmitSemaphores[i]));
            CALL_VK(vkCreateFence(device->GetHandle(), &fenceInfo, nullptr, &mFrameFences[i]));
        }
    }
    AdRender::~AdRender()
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        for (size_t i = 0; i < RENDER_NUM_BUFFER; i++)
        {
            vkDeviceWaitIdle(device->GetHandle()); // 确保 GPU 不再使用这些同步对象
            VK_D(Semaphore, device->GetHandle(), mImageAvailableSemaphores[i]);
            VK_D(Semaphore, device->GetHandle(), mSubmitSemaphores[i]);
            VK_D(Fence, device->GetHandle(), mFrameFences[i]);
        }
    }
    void AdRender::Render() {} // 默认空实现，当前框架直接实例化该类型

    bool AdRender::Begin(int32_t *outImageIndex)
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

        bool bShouldUpdateTarget = false;                                                                    // 是否需要更新渲染目标，默认为 false
                                                                                                             // cpu-GPU同步，确保上一帧渲染完成才继续执行下一帧的渲染工作,cpu等待gpu，gpu完成后cpu继续工作+
        CALL_VK(vkWaitForFences(device->GetHandle(), 1, &mFrameFences[mCurrentFrame], VK_TRUE, UINT64_MAX)); // 等待当前帧的fence触发，确保GPU完成前一帧的渲染工作
        CALL_VK(vkResetFences(device->GetHandle(), 1, &mFrameFences[mCurrentFrame]));                        // 重置fence为未触发状态，为下一帧的同步做准备
                                                                                                             // 切换到下一帧的索引，循环使用同步对象

        VkResult result = swapchain->AcquireImage(outImageIndex, mImageAvailableSemaphores[mCurrentFrame]);
        CALL_VK(result);

        if (result == VK_ERROR_OUT_OF_DATE_KHR) // 交换链过时了，通常是窗口被调整大小了，这时候需要重新创建交换链和相关资源
        {
            CALL_VK(vkDeviceWaitIdle(device->GetHandle())); // 确保 GPU 不再使用交换链相关资源
            VkExtent2D orginExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            bool bSuc = swapchain->Recreate();
            VkExtent2D newExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            if (bSuc && (orginExtent.width != newExtent.width || orginExtent.height != newExtent.height))
            {
                bShouldUpdateTarget = true; // 如果交换链成功重建，并且尺寸发生了变化，设置需要更新渲染目标的标志
            }
            result = swapchain->AcquireImage(outImageIndex, mImageAvailableSemaphores[mCurrentFrame]); // 重新获取交换链图片索引
            if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
            {
                LOG_E("Failed to acquire swapchain image after recreation: {0}", VkResultToCString(result));
            }
        }
        return bShouldUpdateTarget; // swapchain更新了target也需要更新
    }

    bool AdRender::End(int32_t imageIndex, const std::vector<VkCommandBuffer> &commandBuffers)
    {
        // 3

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        bool bShouldUpdateTarget = false;                                                                                                                                    // 是否需要更新渲染目标，默认为 false
        device->GetFirstGraphicQueue()->Submit(commandBuffers, {mImageAvailableSemaphores[mCurrentFrame]}, {mSubmitSemaphores[mCurrentFrame]}, mFrameFences[mCurrentFrame]); // 直接提交当前交换链图片对应的命令缓冲
                                                                                                                                                                             // graphicQueue->WaitIdle(); // 等待 GPU 执行完当前提交的命令，确保渲染完成后再进行下一步操作。后续可以优化成使用信号量同步，而不是每帧都等待空闲。
                                                                                                                                                                             // 9。present
        VkResult result = swapchain->present(imageIndex, {mSubmitSemaphores[mCurrentFrame]});                                                                                // 提交当前交换链图片对应的信号量，确保显示之前渲染完成

        if (result == VK_SUBOPTIMAL_KHR)
        {
            // 交换链不再完全匹配窗口表面，但仍然可以使用。这可能发生在窗口被调整大小但未最小化时。你可以选择继续使用当前交换链，或者重新创建交换链以适应新的窗口大小。
            // 这里我们选择重新创建交换链，以确保最佳的呈现效果。
            CALL_VK(vkDeviceWaitIdle(device->GetHandle())); // 确保 GPU 不再使用交换链相关资源
            VkExtent2D orginExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            bool bSuc = swapchain->Recreate();
            VkExtent2D newExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            if (bSuc && (orginExtent.width != newExtent.width || orginExtent.height != newExtent.height))
            {
                bShouldUpdateTarget = true; // 如果交换链成功重建，并且尺寸发生了变化，设置需要更新渲染目标的标志
            }
        }

        CALL_VK(vkDeviceWaitIdle(device->GetHandle()));
        mCurrentFrame = (mCurrentFrame + 1) % RENDER_NUM_BUFFER;
        return bShouldUpdateTarget;
    }

}
