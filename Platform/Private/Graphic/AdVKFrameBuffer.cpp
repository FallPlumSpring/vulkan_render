#include "Graphic/AdVKFrameBuffer.h"

namespace ve
{
    // Keep constructor ABI aligned with the public header signature.
    AdVKFramebuffer::AdVKFramebuffer(AdVKDevice *device, AdVKRenderPass* renderPass, const std::vector<std::shared_ptr<AdVKImage>> &images, uint32_t width, uint32_t height) : mDevice(device), mRenderPass(renderPass), mWidth(width), mHeight(height),mImages(images)
    {
        Recreate(images, width, height);
    }
    void AdVKFramebuffer::Recreate(const std::vector<std::shared_ptr<AdVKImage>> &images, uint32_t width, uint32_t height)
    {

        
 
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(Framebuffer, mDevice->GetHandle(), mHandle);
         //   LOG_T("{0}:Vulkan framebuffer{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }
        mWidth = width;
        mHeight = height;
        mImageViews.clear();
        std::vector<VkImageView> imageViewHandles(mImageViews.size());

        for (const auto &image : images)
        {
            bool bDepthFormat = IsDepthOnlyFormat(image->GetFormat());
            VkImageAspectFlags aspectFlags = bDepthFormat ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
            mImageViews.push_back(std::make_shared<AdVKImageView>(mDevice, image->GetHandle(), image->GetFormat(), aspectFlags)); // 创建图像视图，默认颜色附件
            imageViewHandles.push_back(mImageViews.back()->GetHandle());
        }
   
        VkFramebufferCreateInfo framebufferInfo = {
            .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .renderPass = mRenderPass->GetHandle(), 
            .attachmentCount = static_cast<uint32_t>(mImageViews.size()),
            .pAttachments = imageViewHandles.data(),
            .width = width,
            .height = height,
            .layers = 1
        };

        CALL_VK(vkCreateFramebuffer(mDevice->GetHandle(), &framebufferInfo, nullptr, &mHandle));
        LOG_T("{0}:Vulkan framebuffer{1} created successfully", __FUNCTION__, (void *)mHandle);
    }
    AdVKFramebuffer::~AdVKFramebuffer()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(Framebuffer, mDevice->GetHandle(), mHandle);
            LOG_T("{0}:Vulkan framebuffer{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }
    }
}