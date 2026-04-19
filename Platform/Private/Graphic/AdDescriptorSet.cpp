
#include"Graphic/AdDescriptorSet.h"
namespace ve
{

    AdDescriptorSetLayout::    AdDescriptorSetLayout(AdVKDevice *device, const std::vector<VkDescriptorSetLayoutBinding> &bindings):mDevice(device)
{
    VkDescriptorSetLayoutCreateInfo createInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0,
        .bindingCount = static_cast<uint32_t>(bindings.size()),
        .pBindings = bindings.data()
    };
    CALL_VK(vkCreateDescriptorSetLayout(device->GetHandle(), &createInfo, nullptr, &mHandle));
}

AdDescriptorSetLayout::~AdDescriptorSetLayout()
{
    if (mHandle != VK_NULL_HANDLE)
    {
VK_D(DescriptorSetLayout, mDevice->GetHandle(), mHandle);
        mHandle = VK_NULL_HANDLE;
    }
}

    AdDescriptorSetPool::AdDescriptorSetPool(AdVKDevice *device,const std::vector<VkDescriptorPoolSize> &poolSizes,uint32_t maxSets):mDevice(device)
    {
        
        VkDescriptorPoolCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .maxSets = maxSets, // 设置一个足够大的值，实际使用时根据需要分配
            .poolSizeCount = static_cast<uint32_t>(poolSizes.size()),
            .pPoolSizes = poolSizes.data()
        };
        
        
        CALL_VK(vkCreateDescriptorPool(device->GetHandle(), &createInfo, nullptr, &mHandle));
    }
    AdDescriptorSetPool::~AdDescriptorSetPool()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(DescriptorPool, mDevice->GetHandle(), mHandle);
            mHandle = VK_NULL_HANDLE;
        }
    }
    std::vector<VkDescriptorSet> AdDescriptorSetPool::AllocateDescriptorSet(AdDescriptorSetLayout *layout,uint32_t count) const
    {


           std::vector<VkDescriptorSet> descriptorSets(count);


           std::vector<VkDescriptorSetLayout> layouts(count, layout->GetHandle()); // 创建一个包含相同布局的列表，数量与请求的描述符集数量相同
           VkDescriptorSetAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,    

        .pNext = nullptr,
        .descriptorPool = mHandle,
        .descriptorSetCount = count,
        .pSetLayouts = layouts.data()


           };

       VkResult ret= vkAllocateDescriptorSets(mDevice->GetHandle(), &allocInfo, descriptorSets.data()); // 输出的描述符集列表可以通过参数传入，这里为了简化示例暂时不返回分配的描述符集
    CALL_VK(ret);
       if(ret!=VK_SUCCESS)
        {
            descriptorSets.clear(); // 分配失败，返回一个空的描述符集列表



        }
       
       
       return descriptorSets;
    }
}

