#ifndef AD_VK_SWAPCHAIN_H
#define AD_VK_SWAPCHAIN_H
#include "AdVKDevice.h"
#include "AdVKGraphicContext.h"
#include "AdVKCommon.h"
namespace ve
{
    struct SurfaceInfo
    {
        VkSurfaceCapabilitiesKHR capabilities;      // surface支持的能力
        VkSurfaceFormatKHR formats;    // surface支持的像素格式
        VkPresentModeKHR presentModes; // surface支持的显示模式
    };
    class AdVKSwapchain
    {
    public:
        AdVKSwapchain(AdVKGraphicContext *context, AdVKDevice *device);
        ~AdVKSwapchain();
        bool Recreate();
        const std::vector<VkImage> &GetImages() const { return mImages; }

       // int32_t AcquireImage(VkSemaphore waitSemaphore = VK_NULL_HANDLE, VkFence fence = VK_NULL_HANDLE);
       VkResult AcquireImage(int32_t *outImageIndex, VkSemaphore waitSemaphore = VK_NULL_HANDLE, VkFence fence = VK_NULL_HANDLE);
        //void present(int32_t imageIndex, const std::vector<VkSemaphore> &waitSemaphores);
       VkResult present(int32_t imageIndex, const std::vector<VkSemaphore> &waitSemaphores);
        uint32_t GetWidth() const { return mSurfaceInfo.capabilities.currentExtent.width; }
        uint32_t GetHeight() const { return mSurfaceInfo.capabilities.currentExtent.height; }
        uint32_t GetCurrentImageIndex() const { return mCurrentImageIndex; }
       const SurfaceInfo &GetSurfaceInfo() const { return mSurfaceInfo; }
    private:
    void SetupSurfaceCapabilities();
        VkSwapchainKHR mHandle = VK_NULL_HANDLE;
        AdVKGraphicContext *mContext;
        AdVKDevice *mDevice;
        std::vector<VkImage> mImages; // 交换链图像句柄数组
        SurfaceInfo mSurfaceInfo; // 记录surface信息，后续创建交换链时会用到
        uint32_t mCurrentImageIndex = -1; // 当前交换链图像索引
    };
}

#endif // AD_VK_SWAPCHAIN_H
