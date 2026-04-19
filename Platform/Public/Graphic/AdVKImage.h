#ifndef AD_VK_IMAGE_H
#define AD_VK_IMAGE_H

#include "Graphic/AdVKDevice.h"
#include"Graphic/AdVKBuffer.h"
namespace ve
{

    class AdVKImage
    {
    public:
        AdVKImage(AdVKDevice *device, VkFormat format, VkExtent3D extent, VkImageUsageFlags usage, VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT    );
        AdVKImage(AdVKDevice *device, VkImage image, VkFormat format, VkExtent3D extent, VkImageUsageFlags usage, VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT    );
        ~AdVKImage();

        void CopyFromBuffer(VkCommandBuffer cmdBuffer,AdVKBuffer *buffer);
        VkImage GetHandle() { return mHandle; }
        VkFormat GetFormat() const { return mFormat; }
        static  bool TransitionLayout(VkCommandBuffer cmdBuffer, VkImage image, VkImageLayout oldLayout, VkImageLayout newLayout) ;

    private:
        VkImage mHandle = VK_NULL_HANDLE;
        AdVKDevice *mDevice;         // swapchain的image是由交换链创建的，所以不需要重新申请内存和handle
        bool bCreateNewImage = true; // 是否需要创建新的image，交换链的image不需要创建新的image
        VkDeviceMemory mMemory = VK_NULL_HANDLE;
        VkFormat mFormat;
        VkExtent3D mExtent;
        VkImageUsageFlags mUsage;
    };

} // namespace ve

#endif // AD_VK_IMAGE_H