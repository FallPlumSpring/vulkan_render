#include "Graphic/AdVKImageView.h"
namespace ve
{
    AdVKImageView::AdVKImageView(AdVKDevice *device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags) : mDevice(device)
    {
        VkImageViewCreateInfo imageViewInfo = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .image = image,
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = format,
            .components = {
                .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                .a = VK_COMPONENT_SWIZZLE_IDENTITY
            },
//             typedef struct VkComponentMapping {
//     VkComponentSwizzle    r;
//     VkComponentSwizzle    g;
//     VkComponentSwizzle    b;
//     VkComponentSwizzle    a;
// } VkComponentMapping;
// typedef enum VkComponentSwizzle {
//     VK_COMPONENT_SWIZZLE_IDENTITY = 0,//默认值，表示不进行重排，直接使用原始的组件值
//     VK_COMPONENT_SWIZZLE_ZERO = 1,//表示将该组件的值设置为0
//     VK_COMPONENT_SWIZZLE_ONE = 2,//表示将该组件的值设置为1
//     VK_COMPONENT_SWIZZLE_R = 3,//表示将该组件的值重排为输入图像的R分量
//     VK_COMPONENT_SWIZZLE_G = 4,//表示将该组件的值重排为输入图像的G分量
//     VK_COMPONENT_SWIZZLE_B = 5,//表示将该组件的值重排为输入图像的B分量
//     VK_COMPONENT_SWIZZLE_A = 6,//表示将该组件的值重排为输入图像的A分量
//     VK_COMPONENT_SWIZZLE_MAX_ENUM = 0x7FFFFFFF
// } VkComponentSwizzle;
            .subresourceRange = {
                .aspectMask = aspectFlags,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1
            }
//             typedef struct VkImageSubresourceRange {
//     VkImageAspectFlags    aspectMask;//图像的用途，比如颜色附件、深度附件等
//     uint32_t              baseMipLevel;//起始的mip级别，默认0
//     uint32_t              levelCount;//mip级别数量，默认1
//     uint32_t              baseArrayLayer;//起始的数组层，默认0
//     uint32_t              layerCount;//数组层数量，默认1
// } VkImageSubresourceRange;
        };

        CALL_VK(vkCreateImageView(mDevice->GetHandle(), &imageViewInfo, nullptr, &mHandle));
    }
    AdVKImageView::~AdVKImageView()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(ImageView, mDevice->GetHandle(), mHandle);
            LOG_T("{0}:Vulkan image view{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }
    }
}