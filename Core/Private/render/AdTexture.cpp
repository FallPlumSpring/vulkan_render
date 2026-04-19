#include "render/AdTexture.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
#include "Graphic/AdVKDevice.h"
#include "render/AdRenderContext.h"
#include "AdApplication.h"


namespace ve
{
    AdTexture::AdTexture(const char *filePath)
    {
        // 加载纹理数据并创建 Vulkan 纹理对象的逻辑
        // 这里可以使用第三方库（如 stb_image）加载图像数据，然后创建 Vulkan 图像、图像视图和采样器
        // 例如：
        // 1. 使用 stb_image 加载图像数据，获取宽度、高度和像素数据指针

        int channels;
        uint8_t *data = stbi_load(filePath, reinterpret_cast<int *>(&mWidth), reinterpret_cast<int *>(&mHeight), &channels, STBI_rgb_alpha);
        if (!data)
        {
            LOG_E("Failed to load texture image: {0}", filePath);
            return;
        }
             mFormat = VK_FORMAT_R8G8B8A8_UNORM;
 size_t size = sizeof(uint8_t) * 4 * mWidth * mHeight;
        CreateImage(size, data);



        stbi_image_free(data); // 这里应该在上传数据到 Vulkan 图像后再释放，示例中先释放了，实际使用时要注意时机
    }
      AdTexture::AdTexture(uint32_t width, uint32_t height, RGBAColor *pixels) : mWidth(width), mHeight(height) {
        mFormat = VK_FORMAT_R8G8B8A8_UNORM;
        size_t size = sizeof(uint8_t) * 4 * mWidth * mHeight;
        CreateImage(size, pixels);
    }
    AdTexture::~AdTexture()
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        // VK_D(Sampler, device->GetHandle(), mSampler);
        mImageView.reset();
        mImage.reset();
        LOG_T("{0}:AdTexture destroyed successfully", __FUNCTION__);
    }
    void AdTexture::CreateImage(size_t size, void *data) {
        // 2. 创建 Vulkan 图像对象，上传图像数据，并创建图像视图和采样器
        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

   
        mImage = std::make_shared<AdVKImage>(device, mFormat, VkExtent3D{mWidth, mHeight, 1}, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
        mImageView = std::make_shared<AdVKImageView>(device, mImage->GetHandle(), mFormat, VK_IMAGE_ASPECT_COLOR_BIT);
     //   CALL_VK(device->CreateSimpleSampler(VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_REPEAT, &mSampler));

        // 3.cpoy data to buffer
        std::shared_ptr<AdVKBuffer> stagingBuffer = std::make_shared<AdVKBuffer>(device, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,size, true, data); // 创建一个临时的 staging buffer，并将图像数据写入其中
        // 4.copy bufer to image
        //创建图片是layout是undefined,image需要用作贴图,所以需要转换为transfer dst optimal，后面copy，copy完了之后还需要转换为shader read optimal

        VkCommandBuffer cmdBuffer = device->CreeateAndBeginOneDefaultCmdBuffer();
         AdVKImage::TransitionLayout(cmdBuffer, mImage->GetHandle(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL); // 在复制数据之前，先将图像的布局转换为适合传输的布局
     
        mImage->CopyFromBuffer(cmdBuffer, stagingBuffer.get());
            AdVKImage::TransitionLayout(cmdBuffer, mImage->GetHandle(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL); // 数据复制完成后，将图像布局转换为适合着色器读取的布局
        device->SubmitOneDefaultCmdBuffer(cmdBuffer);

        stagingBuffer.reset(); // 释放 staging buffer 的资源
    }
}
