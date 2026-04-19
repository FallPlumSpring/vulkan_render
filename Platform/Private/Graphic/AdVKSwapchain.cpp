#include "Graphic/AdVKSwapchain.h"

namespace ve
{

    AdVKSwapchain::AdVKSwapchain(AdVKGraphicContext *context, AdVKDevice *device)
        : mContext(context), mDevice(device)
    {
        Recreate();
    }
    bool AdVKSwapchain::Recreate()
    {
        SetupSurfaceCapabilities();
        uint32_t imageCount = mDevice->GetSettings().swapchainImageCount; // 推荐的交换链图像数量是最小值加1
        if (mSurfaceInfo.capabilities.minImageCount > 0 && imageCount < mSurfaceInfo.capabilities.minImageCount)
        {
            imageCount = mSurfaceInfo.capabilities.minImageCount; // 可以多些
        }
        if (mSurfaceInfo.capabilities.maxImageCount > 0 && imageCount > mSurfaceInfo.capabilities.maxImageCount)
        {
            imageCount = mSurfaceInfo.capabilities.maxImageCount; // 不能太多
        }
        VkSharingMode imageSharingMode ;
        uint32_t queueFamilyIndexCount;
        uint32_t queueFamilyIndices[2]={0,0};
        if(mContext->IsSameGraphicPresentQueueFamily()){
           imageSharingMode=VK_SHARING_MODE_EXCLUSIVE;//独占模式，性能最好，但只能被一个队列族使用
           queueFamilyIndexCount=0;//不需要指定队列族索引
        }
        else{
            imageSharingMode=VK_SHARING_MODE_CONCURRENT;//共享模式，性能稍差，但可以被多个队列族使用
            queueFamilyIndexCount=2;//需要指定两个队列族索引
            queueFamilyIndices[0]=mContext->GetGraphicsQueueFamily().queueFamilyIndex;
            queueFamilyIndices[1]=mContext->GetPresentQueueFamily().queueFamilyIndex;
        }
        VkSwapchainKHR oldSwapchain = mHandle; // 旧的交换链，如果有的话，销毁后续会自动处理
        VkSwapchainCreateInfoKHR swapchainInfo = {
            .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
            .pNext = nullptr,
             .flags = 0,
            .surface = mContext->GetSurface(),
      
            .minImageCount = imageCount,
            .imageFormat = mSurfaceInfo.formats.format,
            .imageColorSpace = mSurfaceInfo.formats.colorSpace,
            .imageExtent = mSurfaceInfo.capabilities.currentExtent,//图片宽高
            .imageArrayLayers = 1,
            .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, // 交换链图像的用途，这里是作为渲染目标
    
            .imageSharingMode = imageSharingMode,
            .queueFamilyIndexCount = queueFamilyIndexCount,
            .pQueueFamilyIndices = queueFamilyIndices,

            .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,//不需要旋转
            .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,//不需要混合
            .presentMode = mSurfaceInfo.presentModes,
            .clipped = VK_TRUE, // 允许裁剪不可见的像素，提升性能
            .oldSwapchain = oldSwapchain // 旧的交换链，如果有的话，销毁后续会自动处理
        };

        //  mHandle = VK_NULL_HANDLE;
    VkResult ret = vkCreateSwapchainKHR(mDevice->GetHandle(), &swapchainInfo, nullptr, &mHandle);
    if(ret != VK_SUCCESS){



        return false;
    }
        VK_D(SwapchainKHR, mDevice->GetHandle(), oldSwapchain);
        uint32_t swapchainImageCount;
         CALL_VK(vkGetSwapchainImagesKHR(mDevice->GetHandle(), mHandle, &swapchainImageCount, nullptr)); // 查询交换链图像数量
        mImages.resize(swapchainImageCount);
        ret=vkGetSwapchainImagesKHR(mDevice->GetHandle(), mHandle, &imageCount, mImages.data()); // 取出交换链图像数量
        LOG_T("{0}:Vulkan swapchain{1} created successfully with {2} images", __FUNCTION__, (void *)mHandle, swapchainImageCount);
                return ret == VK_SUCCESS;

    }

   // int32_t AdVKSwapchain::AcquireImage(VkSemaphore waitSemaphore, VkFence fence )
          VkResult AdVKSwapchain::AcquireImage(int32_t *outImageIndex, VkSemaphore waitSemaphore , VkFence fence )
    {
        uint32_t imageIndex = 0;
        VkResult result = vkAcquireNextImageKHR(mDevice->GetHandle(), mHandle, UINT64_MAX, waitSemaphore, fence, &imageIndex);
        if(fence != VK_NULL_HANDLE){
            CALL_VK(vkWaitForFences(mDevice->GetHandle(), 1, &fence, VK_TRUE, UINT64_MAX)); // 等待fence触发，确保GPU完成图像获取工作
            CALL_VK(vkResetFences(mDevice->GetHandle(), 1, &fence)) ; // 重置fence为未触发状态，为下一次图像获取做准备
        }
        //  LOG_T("{0}:Acquired image {1} from swapchain{2}", __FUNCTION__, imageIndex, (void *)mHandle);

       if(result == VK_SUCCESS||result == VK_SUBOPTIMAL_KHR){

                *outImageIndex = imageIndex;
                        mCurrentImageIndex = imageIndex;
        }

        return result;
    }
    VkResult AdVKSwapchain::present(int32_t imageIndex, const std::vector<VkSemaphore> &waitSemaphores)
    {
        VkPresentInfoKHR presentInfo = {
            .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
            .pNext = nullptr,
            .waitSemaphoreCount = static_cast<uint32_t>(waitSemaphores.size()),
            .pWaitSemaphores = waitSemaphores.data(),
            .swapchainCount = 1,
            .pSwapchains = &mHandle,
            .pImageIndices = (uint32_t *)&imageIndex,
            .pResults = nullptr
        };
        VkResult result = vkQueuePresentKHR(mDevice->GetFirstPresentQueue()->GetHandle(), &presentInfo);//用哪个队列显示·那张交换链图片
        mDevice->GetFirstPresentQueue()->WaitIdle();
        return result;
    }
    void AdVKSwapchain::SetupSurfaceCapabilities() // 更新surface的性质
    {
        // 1查询surface支持的能力
        CALL_VK(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &mSurfaceInfo.capabilities));

        // 2.查询surface支持的像素格式
        uint32_t formatCount;

        CALL_VK(vkGetPhysicalDeviceSurfaceFormatsKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &formatCount, nullptr));
        if (formatCount == 0)
        {
            LOG_E("Failed to find any surface format");
            return;
        }
        VkSurfaceFormatKHR formats[formatCount];
        CALL_VK(vkGetPhysicalDeviceSurfaceFormatsKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &formatCount, formats));
        CALL_VK(vkGetPhysicalDeviceSurfaceFormatsKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &formatCount, formats));
        int32_t foundFormatIndex = -1;
        for (int i = 0; i < formatCount; i++)
        {
            if (formats[i].format == mDevice->GetSettings().surfaceFormat && formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {

                foundFormatIndex = i;
                break;
            }
        }

        if (foundFormatIndex == -1)
        {
            LOG_E("Failed to find a suitable surface format,will use the first surface format");
            foundFormatIndex = 0;
        }
        mSurfaceInfo.formats = formats[foundFormatIndex];

        // 3.查询surface支持的像显示格式
        uint32_t presentModeCount;

        CALL_VK(vkGetPhysicalDeviceSurfacePresentModesKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &presentModeCount, nullptr));
        if (presentModeCount == 0)
        {
            LOG_E("Failed to find any surface format");
            return;
        }
        VkPresentModeKHR presentModes[presentModeCount];
        CALL_VK(vkGetPhysicalDeviceSurfacePresentModesKHR(mContext->GetPhysicalDevice(), mContext->GetSurface(), &presentModeCount, presentModes));
        int32_t foundPresentModeIndex = -1;
        for (int i = 0; i < presentModeCount; i++)
        {
            if (presentModes[i] == mDevice->GetSettings().presentMode)
            {

                foundPresentModeIndex = i;
                break;
            }
        }

        if (foundPresentModeIndex == -1)
        {
            LOG_E("Failed to find a suitable surface present mode,will use the first surface format");
            foundPresentModeIndex = 0;
        }
        mSurfaceInfo.presentModes = presentModes[foundPresentModeIndex];
    }
    AdVKSwapchain::~AdVKSwapchain()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(SwapchainKHR, mDevice->GetHandle(), mHandle);//因为 Vulkan 的底层 C API 要的是原生句柄 VkDevice，不是你封装类 AdVKDevice*。
            mHandle = VK_NULL_HANDLE;
        }
    }
}