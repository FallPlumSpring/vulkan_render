#ifndef ADRENDER_H  
#define ADRENDER_H
#include"render/AdRenderContext.h"
namespace ve

{
    #define RENDER_NUM_BUFFER 2
    class AdRender
    {
    public:
        AdRender() ;
        virtual ~AdRender() ;
        virtual void Render() ; // 默认空实现，当前框架直接实例化该类型
        bool Begin(int32_t *outImageIndex);
        bool End(int32_t imageIndex,const std::vector<VkCommandBuffer> &commandBuffers); // 默认空实现，当前框架直接实例化该类型
        private:
      
    std::vector<VkSemaphore> mImageAvailableSemaphores;
    std::vector<VkSemaphore> mSubmitSemaphores;
    std::vector<VkFence> mFrameFences;
    uint32_t mCurrentFrame = 0;
    };
}
#endif