#ifndef AD_RENDER_CONTEXT_H
#define AD_RENDER_CONTEXT_H
#include "AdApplicationContext.h"
#include"Graphic/AdVKGraphicContext.h"
#include"Graphic/AdVKSwapChain.h"
#include"Graphic/AdVKDevice.h"
namespace ve
{
    class AdWindow;
    class AdRenderContext
    {
    public:

    
    AdRenderContext(AdWindow *window) ;
        virtual ~AdRenderContext() ;
        virtual void Render() {} // 默认空实现，当前框架直接实例化该类型


        
        AdVKDevice* GetDevice() const { return mDevice.get(); } // 获取Vulkan设备的指针，方便子类访问设备相关功能
        AdVKSwapchain* GetSwapChain() const { return mSwapchain.get(); } // 获取Vulkan交换链的指针，方便子类访问交换链相关功能
        AdGraphicContext* GetGraphicContext() const { return mGraphicContext.get(); } // 获取Vulkan图形上下文的指针，方便子类访问图形上下文相关功能
        private:
        std::unique_ptr<AdGraphicContext> mGraphicContext; // 图形上下文的智能指针，具体类型由工厂决定
        std::shared_ptr<AdVKDevice> mDevice;                 // Vulkan设备的智能指针，管理物理设备和逻辑设备的创建和使用
            std::shared_ptr<AdVKSwapchain> mSwapchain;           // Vulkan交换链的智能指针，管理帧缓冲和呈现操作
    };
}
#endif