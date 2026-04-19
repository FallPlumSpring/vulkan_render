#ifndef AD_VK_FRAMEBUFFER_H
#define AD_VK_FRAMEBUFFER_H
#include "Graphic/AdVKDevice.h"
#include "Graphic/AdVKRenderPass.h"
#include"Graphic/AdVKImageView.h"
#include"Graphic/AdVKImage.h"
namespace ve
{
    class AdVKFramebuffer
    {
    public:
        AdVKFramebuffer(AdVKDevice *device,  AdVKRenderPass* renderPass, const std::vector<std::shared_ptr<AdVKImage>> &images, uint32_t width, uint32_t height);
        ~AdVKFramebuffer();
        void Recreate( const std::vector<std::shared_ptr<AdVKImage>> &images, uint32_t width, uint32_t height);
        uint32_t GetWidth() const { return mWidth; }
        uint32_t GetHeight() const { return mHeight; }
        VkFramebuffer GetHandle() const { return mHandle; }

    private:
        VkFramebuffer mHandle = VK_NULL_HANDLE;
        AdVKDevice *mDevice;
        AdVKRenderPass* mRenderPass;
       // std::vector<VkImage> mImages;
        uint32_t mWidth;
        uint32_t mHeight;
        std::vector<std::shared_ptr<AdVKImage>> mImages;//持有图像的引用，以便在需要的时候访问图像的信息
         
        std::vector<std::shared_ptr<AdVKImageView>> mImageViews;//“一个动态数组，里面存的是 AdVKImageView 的共享智能指针”。
    };
}
#endif
//在你的例子里，颜色附件就是交换链图片对应的 image view，所以渲染结果最后就在交换链图片里。