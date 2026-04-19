#ifndef AD_RENDER_TARGET_H
#define AD_RENDER_TARGET_H
#include "Graphic/AdVKFrameBuffer.h"
#include "Render/AdRenderContext.h"
#include "ECS/System/AdMaterialSystem.h"
#include "ECS/AdEntity.h"


namespace ve
{
    class AdRenderTarget
    {
    public:
        AdRenderTarget(AdVKRenderPass *renderpass);                                          // 基于swapchain的renderpass的图片数量创建一个默认的render target
        AdRenderTarget(AdVKRenderPass *renderpass, uint32_t bufferCount, VkExtent2D extent); // 基于renderpass的图片数量和指定的尺寸创建一个自定义的render target
        ~AdRenderTarget();

        void Begin(VkCommandBuffer cmdBuffer);
        void Init();
        void End(VkCommandBuffer cmdBuffer);
        void Recreate(uint32_t newBufferCount, VkExtent2D newExtent);
        AdVKRenderPass *GetRenderPass() const { return mRenderPass; }

        AdVKFramebuffer *GetCurrentFramebuffer() const { return mFramebuffers[mCurrentBufferIndex].get(); }
        void SetExtent(VkExtent2D newExtent) { mExtent = newExtent;bShouldUpdate=true; }
        void SetBufferCount(uint32_t newBufferCount) { mBufferCount = newBufferCount; bShouldUpdate=true; }
        void SetColorClearValues(VkClearValue newClearValues);
        void SetColorClearValues(uint32_t attachmentIndex, VkClearValue newClearValues);
        void SetDepthStencilClearValues(VkClearValue newClearValues);
        void SetDepthStencilClearValue(uint32_t attachmentIndex, VkClearValue newClearValue);



        


        //   template<typename T, typename... Args>
        // void AddMaterialSystem(Args&&... args) {
        //     std::shared_ptr<AdMaterialSystem> system = std::make_shared<T>(std::forward<Args>(args)...);
        //     system->OnInit(mRenderPass);
        //     mMaterialSystemList.push_back(system);
        // }

        // void RenderMaterialSystems(VkCommandBuffer cmdBuffer) {
        //     for (auto &item: mMaterialSystemList){
        //         item->OnRender(cmdBuffer, this);
        //     }
        // }

        template<typename T, typename... Args>
        void AddMaterialSystem(Args&&... args)
         {
             std::shared_ptr<AdMaterialSystem> materialSystem = std::make_shared<T>(std::forward<Args>(args)...);
             materialSystem->OnInit(mRenderPass);
             mMaterialSystems.push_back(materialSystem);
            
            }

         void RenderMaterialSystems(VkCommandBuffer commandBuffer)
         {
             for (const auto& system : mMaterialSystems)
             {
                
                     system->OnRender(commandBuffer, this);
                
             }
         }

        void SetCamera(AdEntity *camera) { mCamera = camera; }
        AdEntity *GetCamera() const { return mCamera; }

          AdVKFramebuffer *GetFrameBuffer() const { return mFramebuffers[mCurrentBufferIndex].get(); }
    private:
        std::vector<std::shared_ptr<AdVKFramebuffer>> mFramebuffers;
        std::vector<std::shared_ptr<AdMaterialSystem>> mMaterialSystems;//所有材质系统
        uint32_t mCurrentBufferIndex = 0; // 当前渲染使用的帧缓对象索引
        AdVKRenderPass *mRenderPass;
        uint32_t mBufferCount;
        VkExtent2D mExtent;
        std::vector<VkClearValue> mClearValues;//每个附件的清屏颜色
        bool bBeginTarget = false;
        bool bSwapChainTarget = false;
        bool bShouldUpdate = false; // 更新之前先销毁窗口再创建窗口

        AdEntity *mCamera;

    };
}

#endif // AD_RENDER_TARGET_H