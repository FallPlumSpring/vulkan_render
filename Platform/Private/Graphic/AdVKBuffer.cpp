#include "Graphic/AdVKBuffer.h"

#include "Graphic/AdVKCommandBuffer.h"
#include <cstring>

namespace ve
{

    AdVKBuffer::AdVKBuffer(AdVKDevice *device, VkBufferUsageFlags usage,size_t size, bool bHostVisible,  void *data) : mDevice(device), mSize(size), bHostVisible(bHostVisible)
    {

        CreateBuffer(usage, data);
    }
    AdVKBuffer::~AdVKBuffer()
    {
        VK_D(Buffer, mDevice->GetHandle(), mHandle);
        VK_F(mDevice->GetHandle(), mMemory);
    }

    void AdVKBuffer::CreateBufferInternal(AdVKDevice *device, VkMemoryPropertyFlags memProps, VkBufferUsageFlags usage, size_t size, VkBuffer *outBuffer, VkDeviceMemory *outMemory)
    {
        // 创建buffer
        VkBufferCreateInfo bufferInfo = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .size = size,
            .usage = usage,
            .sharingMode = VK_SHARING_MODE_EXCLUSIVE, // 默认使用独占模式，除非你有特殊需求需要多个队列访问同一个缓冲区
            .queueFamilyIndexCount = 0,
            .pQueueFamilyIndices = nullptr};
        CALL_VK(vkCreateBuffer(device->GetHandle(), &bufferInfo, nullptr, outBuffer));
        // 获取缓冲区内存需求
        VkMemoryRequirements memRequirements;
        vkGetBufferMemoryRequirements(device->GetHandle(), *outBuffer, &memRequirements);
        VkMemoryAllocateInfo allocateInfo{
            .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
            .pNext = nullptr,
            .allocationSize = memRequirements.size,                                                                         // 需要根据缓冲区内存需求计算
            .memoryTypeIndex = static_cast<uint32_t>(device->GetMemoryTypeIndex(memRequirements.memoryTypeBits, memProps)), // 需要根据缓冲区内存需求选择合适的内存类型
        };
        // 申请内存
        CALL_VK(vkAllocateMemory(device->GetHandle(), &allocateInfo, nullptr, outMemory));
        // 绑定内存与缓冲区
        CALL_VK(vkBindBufferMemory(device->GetHandle(), *outBuffer, *outMemory, 0));
    }

    VkResult AdVKBuffer::WriteData(const void *data)//cpu可见的vkbuffer通过借助映射内存写入数据cpu
    {
        if (data && bHostVisible)
        {

            void *mappedMemory;
            VkResult ret = vkMapMemory(mDevice->GetHandle(), mMemory, 0, VK_WHOLE_SIZE, 0, &mappedMemory); // 映射内存到cpu地址空间,mMemory 映射到进程地址空间，拿到 mappedMemory 指针。这样 CPU 才能像普通内存一样操作它。

            memcpy(mappedMemory, data, mSize);            // 将数据复制到映射的内存中
            vkUnmapMemory(mDevice->GetHandle(), mMemory); // 取消映射，确保数据写入内存
            return ret;
        }

        return VK_ERROR_INITIALIZATION_FAILED;
    }

    void AdVKBuffer::CopyToBuffer(AdVKDevice *device, VkBuffer srcBuffer, VkBuffer dstBuffer, size_t size)
    {
        VkCommandBuffer commandBuffer = device->CreeateAndBeginOneDefaultCmdBuffer();
        VkBufferCopy copyRegion = {
            .srcOffset = 0, // 从源缓冲区的起始位置开始复制
            .dstOffset = 0, // 到目标缓冲区的起始位置开始复制
            .size = size    // 复制整个缓冲区
        };
        vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion); // 复制整个缓冲区
        device->SubmitOneDefaultCmdBuffer(commandBuffer);                     // 提交命令缓冲
        //     AdVKCommandPool* commandPool = device->GetDefaultCommandPool();
        //     VkCommandBuffer commandBuffer = commandPool->AllocateCommandBuffer();
        //     commandPool->BeginCommandBuffer(commandBuffer);
        //     commandPool->EndCommandBuffer(commandBuffer);

        // mDevice->GetFirstGraphicQueue()->Submit({commandBuffer},{},{})->WaitIdle(); // 提交命令缓冲区并等待完成，确保复制操作完成
    }
    void AdVKBuffer::CreateBuffer(VkBufferUsageFlags usage, void *data)
    {


         if(bHostVisible){
            CreateBufferInternal(mDevice, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, usage, mSize, &mHandle, &mMemory);//创建 &mHandle, &mMemory为cpu可见
            WriteData(data);
        } else {//cpu不可见的vkbuffer通过Staging 中转：先写一个 host visible 的 staging buffer。通过映射内存联系cpu，再 vkCmdCopyBuffer 复制到 DEVICE_LOCAL 的真正目标 buffer。
            VkBuffer stageBuffer;
            VkDeviceMemory stageMemory;
            CreateBufferInternal(mDevice, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                 VK_BUFFER_USAGE_TRANSFER_SRC_BIT, mSize, &stageBuffer, &stageMemory);

            void *mapping;
            CALL_VK(vkMapMemory(mDevice->GetHandle(), stageMemory, 0, VK_WHOLE_SIZE, 0, &mapping));
            if (data)
            {
                memcpy(mapping, data, mSize);
            }
            vkUnmapMemory(mDevice->GetHandle(), stageMemory);//创建cpu可见的buffer，并把数据写入这个buffer


            CreateBufferInternal(mDevice, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT, mSize, &mHandle, &mMemory);////创建 &mHandle, &mMemory为gpu可见

            // copy
            CopyToBuffer(mDevice, stageBuffer, mHandle, mSize);

            VK_D(Buffer, mDevice->GetHandle(), stageBuffer);
            VK_F(mDevice->GetHandle(), stageMemory);
        }

       
        
    }
}
