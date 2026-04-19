#ifndef ADTEXTURE_H
#define ADTEXTURE_H
#include"Graphic/AdVKCommon.h"
#include"Graphic/AdVKImage.h"
#include"Graphic/AdVKImageView.h"
#include"Graphic/AdVKBuffer.h"

namespace ve
{

     struct RGBAColor{
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a;
    };
    class AdTexture
    {
    public:
        AdTexture(const char *filePath) ;
        AdTexture(uint32_t width, uint32_t height, RGBAColor *pixels);
        ~AdTexture() ;
        // 这里可以添加一些公共的纹理相关方法，例如绑定、更新等
        uint32_t GetWidth() const { return mWidth; }
        uint32_t GetHeight() const { return mHeight; }
            std::shared_ptr<AdVKImage> GetImage() const { return mImage; } // 获取 Vulkan 图像对象的智能指针，供子类使用
        std::shared_ptr<AdVKImageView> GetImageView() const { return mImageView; } // 获取 Vulkan 图像视图对象的智能指针，供子类使用
       // VkSampler GetSampler() const { return mSampler; } // 获取 Vulkan 采样
        private:    

          void CreateImage(size_t size, void *data);
        std::shared_ptr<AdVKImage> mImage; // Vulkan 图像对象，表示纹理的实际图像数据
        std::shared_ptr<AdVKImageView> mImageView; // Vulkan 图像
     //   VkSampler mSampler; // Vulkan 采样器对象，定义纹理采样的方式，例如过滤和重复模式
        uint32_t mWidth; // 纹理的宽度
        uint32_t mHeight; // 纹理的高度
        VkFormat mFormat; // 纹理的像素格式，例如 VK_FORMAT_R8G8B8A8_SRGB
    };
}

#endif // ADTEXTURE_H