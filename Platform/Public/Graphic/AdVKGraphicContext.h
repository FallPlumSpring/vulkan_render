#ifndef AD_VK_GRAPHIC_CONTEXT_H
#define AD_VK_GRAPHIC_CONTEXT_H

#include "AdGraphicContext.h"
#include "AdVKCommon.h"
namespace ve{
    struct QueueFamilyInfo{
        int32_t queueFamilyIndex=-1;//不会是fu'shu
        uint32_t queueCount=0;
   
    };
    class AdVKGraphicContext : public AdGraphicContext{
    public:
      AdVKGraphicContext(AdWindow *window);
        ~AdVKGraphicContext() override;
        VkInstance GetInstance() const { return mInstance; }
        VkSurfaceKHR GetSurface() const { return mSurface; }
        VkPhysicalDevice GetPhysicalDevice() const { return mPhysicalDevice; }
        VkPhysicalDeviceMemoryProperties GetPhysicalDeviceMemoryProperties() const { return mPhysicalDeviceMemoryProperties; }
        const QueueFamilyInfo& GetGraphicsQueueFamily() const { return mGraphicsQueueFamily; }
        const QueueFamilyInfo& GetPresentQueueFamily() const { return mPresentQueueFamily; }
        bool IsSameGraphicPresentQueueFamily(){return  mGraphicsQueueFamily.queueFamilyIndex== mPresentQueueFamily.queueFamilyIndex;}
    private:
        static uint32_t GetPhysicalDeviceScore(VkPhysicalDeviceProperties &physicalDeviceproperties);
        void CreateInstance();
        void CreateSurface(AdWindow* window);
        void SelectPhyDev();
        bool bShouldVaildate=true;//是否启用验证层，调试阶段启用，发布阶段禁用
        VkInstance mInstance;
        VkSurfaceKHR mSurface;
        VkPhysicalDevice mPhysicalDevice;
        VkPhysicalDeviceMemoryProperties mPhysicalDeviceMemoryProperties;
        QueueFamilyInfo mGraphicsQueueFamily;//记录原来渲染的队列族
        QueueFamilyInfo mPresentQueueFamily;//记录原来显示的队列族
    };
}

#endif