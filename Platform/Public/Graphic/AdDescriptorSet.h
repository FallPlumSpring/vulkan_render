#ifndef AD_DESCRIPTOR_SET_H
#define AD_DESCRIPTOR_SET_H
#include"Graphic/AdVKDevice.h"
#include "AdVKCommon.h"
namespace ve
{

    class AdDescriptorSetLayout

    {
    public:
    AdDescriptorSetLayout(AdVKDevice *device, const std::vector<VkDescriptorSetLayoutBinding> &bindings);
    ~AdDescriptorSetLayout();   
     VkDescriptorSetLayout GetHandle() const { return mHandle; } // 获取Vulkan描述符集布局的句柄，供子类使用
    private:
        VkDescriptorSetLayout mHandle= VK_NULL_HANDLE;
        AdVKDevice *mDevice; // 持有设备的引用，以便在需要的时候访问设备的信息和功能
    };

class AdDescriptorSetPool
    {

    public:
        AdDescriptorSetPool(AdVKDevice *device,const std::vector<VkDescriptorPoolSize> &poolSizes,uint32_t maxSets=100);
        ~AdDescriptorSetPool();
            VkDescriptorPool GetHandle() const { return mHandle; } // 获取Vulkan描述符池的句柄，供子类使用
        std::vector<VkDescriptorSet> AllocateDescriptorSet(AdDescriptorSetLayout *layout,uint32_t count) const; // 从描述符池中分配描述符集，输入一个描述符集布局，输出一个对应的描述符集
        private:
        VkDescriptorPool mHandle= VK_NULL_HANDLE;   
         AdVKDevice *mDevice; // 持有设备的引用，以便在需要的时候访问设备的信息和功能

    };


   class DescriptorSetWriter{
    public:
        static VkDescriptorBufferInfo BuildBufferInfo(VkBuffer buffer, VkDeviceSize offset, VkDeviceSize range){
            VkDescriptorBufferInfo bufferInfo{
                .buffer = buffer,
                .offset = offset,
                .range = range
            };
            return bufferInfo;
        }

        static VkDescriptorImageInfo BuildImageInfo(VkSampler sampler, VkImageView imageView){
            VkDescriptorImageInfo imageInfo{
                .sampler = sampler,
                .imageView = imageView,
                .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
            };
            return imageInfo;
        }

        static VkWriteDescriptorSet WriteBuffer(VkDescriptorSet dstSet, uint32_t dstBinding, VkDescriptorType descriptorType, const VkDescriptorBufferInfo *pBufferInfo){
            VkWriteDescriptorSet writeDescriptorSet{
                .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                .pNext = nullptr,
                .dstSet = dstSet,
                .dstBinding = dstBinding,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType = descriptorType,
                .pBufferInfo = pBufferInfo
            };
            return writeDescriptorSet;
        }
        static VkWriteDescriptorSet WriteImage(VkDescriptorSet dstSet, uint32_t dstBinding, VkDescriptorType descriptorType, const VkDescriptorImageInfo *pImageInfo){
            VkWriteDescriptorSet writeDescriptorSet{
                .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                .pNext = nullptr,
                .dstSet = dstSet,
                .dstBinding = dstBinding,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType = descriptorType,
                .pImageInfo = pImageInfo
            };
            return writeDescriptorSet;
        }
        static void UpdateDescriptorSets(VkDevice device, const std::vector<VkWriteDescriptorSet> &writes) {
            vkUpdateDescriptorSets(device, writes.size(), writes.data(), 0, nullptr);
        }
    };
  
}
#endif // AD_DESCRIPTOR_SET_H