#include "Graphic/AdVKCommandBuffer.h"
#include "Graphic/AdVKDevice.h"


namespace ve
{
    // AdCommandBuffer::AdCommandBuffer(AdVKDevice *device) : mDevice(device)
    // {
    //     // 创建命令池
    //     VkCommandPoolCreateInfo poolInfo = {
    //         .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    //         .pNext = nullptr,
    //         .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, // 允许重置命令缓冲区
    //         .queueFamilyIndex = mDevice->GetGraphicQueueFamilyIndex()};
    //     CALL_VK(vkCreateCommandPool(mDevice->GetHandle(), &poolInfo, nullptr, &mHandle));
    //     LOG_T("{0}:Vulkan command buffer created successfully", __FUNCTION__);
    // }
    // AdCommandBuffer::~AdCommandBuffer()
    // {
    //     if (mHandle != VK_NULL_HANDLE)
    //     {
    //         vkDestroyCommandPool(mDevice->GetHandle(), mHandle, nullptr);
    //         LOG_T("{0}:Vulkan command buffer destroyed successfully", __FUNCTION__);
    //         mHandle = VK_NULL_HANDLE;
    //     }
    // }
    // void AdCommandBuffer::Begin()
    // {
    //     VkCommandBufferAllocateInfo allocInfo = {
    //         .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    //         .pNext = nullptr,
    //         .commandPool = mHandle,
    //         .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    //         .commandBufferCount = 1};
    //     CALL_VK(vkAllocateCommandBuffers(mDevice->GetHandle(), &allocInfo, &mHandle));
    //     VkCommandBufferBeginInfo beginInfo = {
    //         .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    //         .pNext = nullptr,
    //         .flags = 0,
    //         .pInheritanceInfo = nullptr};
    //     CALL_VK(vkBeginCommandBuffer(mHandle, &beginInfo));
    // }
    // void AdCommandBuffer::End()
    // {
    //     CALL_VK(vkEndCommandBuffer(mHandle));
    // }

    AdVKCommandPool::AdVKCommandPool(AdVKDevice *device, uint32_t queueFamilyIndex) : mDevice(device)
    {
        //             typedef struct VkCommandPoolCreateInfo {
        //     VkStructureType             sType;
        //     const void*                 pNext;
        //     VkCommandPoolCreateFlags    flags;
        //     uint32_t                    queueFamilyIndex;
        // } VkCommandPoolCreateInfo;
        VkCommandPoolCreateInfo poolInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
            .pNext = nullptr,                                         // 扩展链指针
            .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, // 命令池创建标志，控制命令池行为// 允许重置命令缓冲区
            .queueFamilyIndex = queueFamilyIndex};                    // 这个命令池绑定到哪个队列族。
        CALL_VK(vkCreateCommandPool(mDevice->GetHandle(), &poolInfo, nullptr, &mHandle));
        LOG_T("{0}:Vulkan command pool created successfully", __FUNCTION__);
    }

    AdVKCommandPool::~AdVKCommandPool()
    {
        VK_D(CommandPool, mDevice->GetHandle(), mHandle);
        LOG_T("{0}:Vulkan command pool destroyed successfully", __FUNCTION__);
    }
    std::vector<VkCommandBuffer> AdVKCommandPool::AllocateCommandBuffers(uint32_t count) const // 从当前命令池里申请 count 个 VkCommandBuffer
    {
        std::vector<VkCommandBuffer> commandBuffers(count);
        VkCommandBufferAllocateInfo allocInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .pNext = nullptr,
            .commandPool = mHandle,
            .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY, // VK_COMMAND_BUFFER_LEVEL_PRIMARY：主命令缓冲区可以直接提交到队列执行（vkQueueSubmit）
            .commandBufferCount = count};

        CALL_VK(vkAllocateCommandBuffers(mDevice->GetHandle(), &allocInfo, commandBuffers.data()));

        return commandBuffers;
    }

    VkCommandBuffer AdVKCommandPool::AllocateCommandBuffer() const
    {
            std::vector<VkCommandBuffer> commandBuffers = AllocateCommandBuffers(1);
        return commandBuffers.empty() ? VkCommandBuffer() : commandBuffers[0];
    }
void AdVKCommandPool::BeginCommandBuffer(VkCommandBuffer commandBuffer)
{
    CALL_VK(vkResetCommandBuffer(commandBuffer, 0)); // 重置命令缓冲区，清除之前的记录

    VkCommandBufferBeginInfo beginInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .pNext = nullptr,
        .flags = 0, // 可以设置一些标志，例如 VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT 表示这个命令缓冲区只会被提交一次
        .pInheritanceInfo = nullptr // 只有当 level 是 VK_COMMAND_BUFFER_LEVEL_SECONDARY 时才需要设置，表示继承信息
    };
    CALL_VK(vkBeginCommandBuffer(commandBuffer, &beginInfo)); // 开始记录命令
}

void AdVKCommandPool::EndCommandBuffer(VkCommandBuffer commandBuffer)
{
    CALL_VK(vkEndCommandBuffer(commandBuffer));
}

}