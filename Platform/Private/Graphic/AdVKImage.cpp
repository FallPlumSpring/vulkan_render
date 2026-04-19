#include "Graphic/AdVKImage.h"

namespace ve
{
    AdVKImage::AdVKImage(AdVKDevice *device, VkFormat format, VkExtent3D extent, VkImageUsageFlags usage, VkSampleCountFlagBits samples) : mDevice(device), mFormat(format), mExtent(extent), mUsage(usage)
    {
        bool bDepthStencilFormat = IsDepthStencilFormat(format);
        // VkImageCreateInfo
        VkImageCreateInfo createInfo{
            .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,                                                                                                          // 可选的创建标志，通常为0
            .imageType = VK_IMAGE_TYPE_2D,                                                                                       // 图像类型，常用的有1D、2D、3D
            .format = format,                                                                                                    // 图像格式，常用的有RGBA8、BGRA8等
            .extent = extent,                                                                                                    // 图像尺寸，宽度、高度和深度（对于2D图像，深度为1）
            .mipLevels = 1,                                                                                                      // MIP层级数量，通常为1
            .arrayLayers = 1,                                                                                                    // 数组层数量，通常为1
            .samples = samples,                                                                                                  // 多重采样级别，通常为1
            .tiling = bDepthStencilFormat || samples > VK_SAMPLE_COUNT_1_BIT ? VK_IMAGE_TILING_OPTIMAL : VK_IMAGE_TILING_LINEAR, // tiling 是 Vulkan 里图像在内存中的“排布方式”，深度模板图像通常使用OPTIMAL，其他图像可以使用LINEAR
            .usage = usage,                                                                                                      // 图像用途，这里示例为颜色附件和采样使用
            .sharingMode = VK_SHARING_MODE_EXCLUSIVE,                                                                            // 共享模式，通常为EXCLUSIVE
            .queueFamilyIndexCount = 0,                                                                                          // 队列族索引数量，如果共享模式是CONCURRENT则需要设置
            .pQueueFamilyIndices = nullptr,                                                                                      // 队列族索引数组，如果共享模式是CONCURRENT则需要设置
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED                                                                           // 初始布局，通常为UNDEFINED
        };

        // 创建 VkImage
        CALL_VK(vkCreateImage(mDevice->GetHandle(), &createInfo, nullptr, &mHandle));

        // 获取图像内存需求
        VkMemoryRequirements memRequirements;
        vkGetImageMemoryRequirements(mDevice->GetHandle(), mHandle, &memRequirements);
        VkMemoryAllocateInfo allocateInfo{
            .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
            .pNext = nullptr,
            .allocationSize = memRequirements.size,                                                                                                     // 需要根据图像内存需求计算
            .memoryTypeIndex = static_cast<uint32_t>(mDevice->GetMemoryTypeIndex(memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)), // 需要根据图像内存需求选择合适的内存类型
        };
        // 申请内存
        CALL_VK(vkAllocateMemory(mDevice->GetHandle(), &allocateInfo, nullptr, &mMemory));
        // 绑定内存与图像
        CALL_VK(vkBindImageMemory(mDevice->GetHandle(), mHandle, mMemory, 0));
    }

    AdVKImage::AdVKImage(AdVKDevice *device, VkImage image, VkFormat format, VkExtent3D extent, VkImageUsageFlags usage, VkSampleCountFlagBits samples) : mDevice(device), mHandle(image), mFormat(format), mExtent(extent), mUsage(usage), bCreateNewImage(false)
    {
    }
    AdVKImage::~AdVKImage()
    {
        if (bCreateNewImage)
        {
            // 注意：AdVKImage 不负责销毁 VkImage，因为它不拥有它
            VK_D(Image, mDevice->GetHandle(), mHandle);
            VK_F(mDevice->GetHandle(), mMemory);
        }
    }
    void AdVKImage::CopyFromBuffer(VkCommandBuffer cmdBuffer, AdVKBuffer *buffer)
    {

        VkBufferImageCopy copyRegion{
                .bufferOffset = 0,                   // 从缓冲区的哪个偏移开始复制
                .bufferRowLength = mExtent.width,    // 缓冲区中每行的字节数，0表示紧密排列
                .bufferImageHeight = mExtent.height, // 缓冲区中每层的字节数，0表示紧密排列
                .imageSubresource = {
                    .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, // 图像子资源的方面掩码，通常为颜色位
                    .mipLevel = 0,                           // MIP层级索引，通常为0
                    .baseArrayLayer = 0,                     // 基础数组层索引，通常为0
                    .layerCount = 1,                         // 数组层数量，通常为1
                },
                .imageOffset = {0, 0, 0},                          // 图像中的偏移量，通常为(0, 0, 0)
                .imageExtent = {mExtent.width, mExtent.height, 1}, // 图像区域的尺寸，必须与图像的尺寸匹配
            };
        vkCmdCopyBufferToImage(
            cmdBuffer,
            buffer->GetHandle(),
            mHandle,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, // 目标图像的布局，必须是适合传输的布局
            1,                                    // 复制区域数量
            &copyRegion                             // 复制区域数组
        
        
        );
    }
 bool AdVKImage::TransitionLayout(VkCommandBuffer cmdBuffer, VkImage image, VkImageLayout oldLayout, VkImageLayout newLayout) {
        if(image == VK_NULL_HANDLE){
            return false;
        }
        if(oldLayout == newLayout){
            return true;
        }
        VkImageMemoryBarrier barrier;
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.pNext = nullptr;
        barrier.oldLayout = oldLayout;
        barrier.newLayout = newLayout;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = image;
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = 1;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;

        VkPipelineStageFlags srcStage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
        VkPipelineStageFlags dstStage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;

        // Source layouts (old)
        // The source access mask controls actions to be finished on the old
        // layout before it will be transitioned to the new layout.
        switch (oldLayout) {
            case VK_IMAGE_LAYOUT_UNDEFINED:
                // Image layout is undefined (or does not matter).
                // Only valid as initial layout. No flags required.
                barrier.srcAccessMask = 0;
                break;

            case VK_IMAGE_LAYOUT_PREINITIALIZED:
                // Image is preinitialized.
                // Only valid as initial layout for linear images; preserves memory
                // contents. Make sure host writes have finished.
                barrier.srcAccessMask = VK_ACCESS_HOST_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
                // Image is a color attachment.
                // Make sure writes to the color buffer have finished
                barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
                // Image is a depth/stencil attachment.
                // Make sure any writes to the depth/stencil buffer have finished.
                barrier.srcAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
                // Image is a transfer source.
                // Make sure any reads from the image have finished
                barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
                break;

            case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
                // Image is a transfer destination.
                // Make sure any writes to the image have finished.
                barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
                // Image is read by a shader.
                // Make sure any shader reads from the image have finished
                barrier.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
                break;
            default:
                LOG_E("Unsupported layout transition ");
                return false;
        }

        // Target layouts (new)
        // The destination access mask controls the dependency for the new image
        // layout.
        switch (newLayout) {
            case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
                // Image will be used as a transfer destination.
                // Make sure any writes to the image have finished.
                barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
                // Image will be used as a transfer source.
                // Make sure any reads from and writes to the image have finished.
                barrier.srcAccessMask |= VK_ACCESS_TRANSFER_READ_BIT;
                barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
                break;

            case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
                // Image will be used as a color attachment.
                // Make sure any writes to the color buffer have finished.
                barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
                barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
                // Image layout will be used as a depth/stencil attachment.
                // Make sure any writes to depth/stencil buffer have finished.
                barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
                break;

            case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
                // Image will be read in a shader (sampler, input attachment).
                // Make sure any writes to the image have finished.
                if (barrier.srcAccessMask == 0)
                {
                    barrier.srcAccessMask = VK_ACCESS_HOST_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
                }
                barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
                break;
            default:
                LOG_E("Unsupported layout transition ");
                return false;
        }

        vkCmdPipelineBarrier(
                cmdBuffer,
                srcStage, dstStage,
                0,
                0, nullptr,
                0, nullptr,
                1, &barrier
        );
        return true;
    }
}
