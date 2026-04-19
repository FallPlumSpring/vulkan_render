#ifndef AD_VK_IMAGE_VIEW_H
#define AD_VK_IMAGE_VIEW_H
#include "AdVKDevice.h" 
namespace ve
{
    class AdVKImageView
    {
    public:
        AdVKImageView(AdVKDevice *device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags);//VkImageAspectFlags用于区分image的不同用途，比如颜色附件、深度附件等
        ~AdVKImageView();
        VkImageView GetHandle() const { return mHandle; }

    private:
        VkImageView mHandle = VK_NULL_HANDLE;
        AdVKDevice *mDevice;
    };
}
#endif