#ifndef AD_VK_DEVICE_H
#define AD_VK_DEVICE_H
#include"AdEngine.h"
#include"AdVKGraphicContext.h"
#include"AdVKQueue.h"
#include"AdVKCommandBuffer.h"
//逻辑设备
namespace ve
{
    // class AdVKGraphicContext;
    struct AdVKSettings{

        VkFormat surfaceFormat=VK_FORMAT_B8G8R8A8_UNORM;//交换链图像的像素格式，默认是我们需要的格式
        VkPresentModeKHR presentMode=VK_PRESENT_MODE_IMMEDIATE_KHR;//交换链的显示模式，默认是垂直同步
        uint32_t swapchainImageCount=3;//图形队列数量，默认1个
        VkFormat depthFormat=VK_FORMAT_D32_SFLOAT;//深度附件的格式，默认使用32位浮点格式
    };
    class AdVKDevice
    {
    public:
        AdVKDevice(AdVKGraphicContext*graphicContext,uint32_t graphicQueueCount,uint32_t presentQueueCount,const AdVKSettings &settings={});
        ~AdVKDevice();
        VkDevice GetHandle() const { return mHandle; }
         const std::vector<std::shared_ptr<AdVKQueue>>& GetGraphicQueues() const { return mGraphicQueues; }
         const std::vector<std::shared_ptr<AdVKQueue>>& GetPresentQueues() const { return mPresentQueues; }
         AdVKQueue* GetGraphicQueue(uint32_t index) const { return index < mGraphicQueues.size() ? mGraphicQueues[index].get() : nullptr; }
         AdVKQueue* GetPresentQueue(uint32_t index) const { return index < mPresentQueues.size() ? mPresentQueues[index].get() : nullptr; }
        AdVKQueue* GetFirstGraphicQueue() const { return mGraphicQueues.size()>0?mGraphicQueues[0].get():nullptr; }
         AdVKQueue* GetFirstPresentQueue() const { return mPresentQueues.size()>0?mPresentQueues[0].get():nullptr; }
         const AdVKSettings& GetSettings() const { return mSettings; }
         VkPipelineCache GetPipelineCache() const { return mPipelineCache; }
         int32_t GetMemoryTypeIndex(uint32_t typeBits, VkMemoryPropertyFlags properties) const;
         AdVKCommandPool* GetDefaultCommandPool() const { return mDefaultCommandPool.get(); }


         VkCommandBuffer CreeateAndBeginOneDefaultCmdBuffer();
         void SubmitOneDefaultCmdBuffer(VkCommandBuffer commandBuffer);

         VkResult CreateSimpleSampler(VkFilter filter, VkSamplerAddressMode addressMode,VkSampler *outSampler) ;
    private:
    void CreatePipelineCache();
       void CreateDefaultCommandPool();
    VkDevice mHandle=VK_NULL_HANDLE;
        std::vector<std::shared_ptr<AdVKQueue>> mGraphicQueues;//存指针而不是对象
        std::vector<std::shared_ptr<AdVKQueue>> mPresentQueues;
        std::shared_ptr<AdVKCommandPool> mDefaultCommandPool;//记录第一个图形队列的引用，方便后续使用
        AdVKSettings mSettings;
        VkPipelineCache mPipelineCache=VK_NULL_HANDLE;//管线缓存对象
        AdVKGraphicContext *mGraphicContext;//持有图形上下文的引用，以便在需要的时候访问图形上下文的信息  
    };
}

#endif