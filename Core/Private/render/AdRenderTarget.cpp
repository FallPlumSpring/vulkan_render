#include "render/AdRenderTarget.h"
#include "AdApplication.h"
#include "ECS/Component/AdLookAtCameraComponent.h"
namespace ve
{

    AdRenderTarget::~AdRenderTarget()
    {
        for (const auto &item :mMaterialSystems)
        {
           item->OnDestroy();
        }
    }
    AdRenderTarget::AdRenderTarget(AdVKRenderPass *renderpass)
    {
        AdRenderContext *renderContext = AdApplication::GetAppContext()->renderContext;
        AdVKSwapchain *swapChain = renderContext->GetSwapChain();

        mExtent = {swapChain->GetWidth(), swapChain->GetHeight()};
        mBufferCount = swapChain->GetImages().size();
        mRenderPass = renderpass;
        bSwapChainTarget = true;
        Init();
        Recreate(mBufferCount, mExtent);
    }

    AdRenderTarget::AdRenderTarget(AdVKRenderPass *renderpass, uint32_t bufferCount, VkExtent2D extent)
    {
        mRenderPass = renderpass;
        mBufferCount = bufferCount;
        mExtent = extent;
        bSwapChainTarget = false;
        Init();
        Recreate(mBufferCount, mExtent);
    }

    void AdRenderTarget::Begin(VkCommandBuffer cmdBuffer)
    {
        assert(!bBeginTarget && "Render target has already begun, cannot begin again without ending"); //
        // bBeginTarget = true;
        if (bShouldUpdate)
        {
            // 在这里开始渲染目标的渲染过程，比如绑定帧缓对象、设置视口和剪裁矩形等
            bShouldUpdate = false;
            Recreate(mBufferCount, mExtent);
        }
         if(AdEntity::HasComponent<AdLookAtCameraComponent>(mCamera)){
            mCamera->GetComponent<AdLookAtCameraComponent>().SetAspect(mExtent.width * 1.f / mExtent.height);
        }
        // 在这里开始渲染目标的渲染过程，比如绑定帧缓对象、设置视口和剪裁矩形等
        if (bSwapChainTarget)
        {
            AdRenderContext *renderContext = AdApplication::GetAppContext()->renderContext;
            AdVKSwapchain *swapChain = renderContext->GetSwapChain();
            mCurrentBufferIndex = swapChain->GetCurrentImageIndex();
        }
        else
        {
            mCurrentBufferIndex = (mCurrentBufferIndex + 1) % mBufferCount; // 循环使用帧缓对象
        }
        mRenderPass->Begin(cmdBuffer, GetCurrentFramebuffer(), mClearValues);
        bBeginTarget = true;
    }
    void AdRenderTarget::Init()
    {
        mClearValues.resize(mRenderPass->GetAttachmentCount());
        SetColorClearValues({0.0f, 0.0f, 0.0f, 1.0f}); // 默认清屏颜色为黑色
        SetDepthStencilClearValues({1.0f, 0});         // 默认深度清除值为1.0f，模板清除值为0
    }
    void AdRenderTarget::End(VkCommandBuffer cmdBuffer)
    {
        // 在这里结束渲染目标的渲染过程，比如解绑帧缓对象、提交命令缓冲区等
        if (bBeginTarget)
        {

            mRenderPass->End(cmdBuffer);
            bBeginTarget = false;
        }
    }
    void AdRenderTarget::Recreate(uint32_t newBufferCount, VkExtent2D newExtent)
    {
        // 在这里重新创建渲染目标，比如销毁旧的帧缓对象、创建新的帧缓对象等
        if (mExtent.width == 0 && mExtent.height == 0)
        {
            LOG_W("{0}:Cannot recreate render target with zero extent", __FUNCTION__);
            return;
        }
        mFramebuffers.clear();
        mBufferCount = newBufferCount;
        mExtent = newExtent;
        mFramebuffers.resize(mBufferCount);
        AdRenderContext *renderContext = AdApplication::GetAppContext()->renderContext;
        AdVKDevice *device = renderContext->GetDevice();
        AdVKSwapchain *swapChain = renderContext->GetSwapChain();
        std::vector<Attachment> attachments = mRenderPass->GetAttachments();
        if (attachments.empty())
        {
            LOG_W("{0}:Cannot recreate render target with no attachments", __FUNCTION__);
            return;
        }

        for (uint32_t i = 0; i < mBufferCount; ++i)
        {
            std::vector<std::shared_ptr<AdVKImage>> images;
            for (int j = 0; j < attachments.size(); ++j)
            {

                if (bSwapChainTarget && attachments[j].finalLayout == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR && attachments[j].samples == VK_SAMPLE_COUNT_1_BIT)
                { // 如果是基于交换链的渲染目标，并且该附件的最终布局是呈现源，并且不使用多重采样，就直接使用交换链的图像创建帧缓对象

                    images.push_back(std::make_shared<AdVKImage>(device, swapChain->GetImages()[i], attachments[j].format, VkExtent3D{mExtent.width, mExtent.height, 1}, attachments[j].usage));
                }
                else
                {

                    images.push_back(std::make_shared<AdVKImage>(device, attachments[j].format, VkExtent3D{mExtent.width, mExtent.height, 1}, attachments[j].usage,     attachments[j].samples));
                }
            }

            mFramebuffers[i] = std::make_shared<AdVKFramebuffer>(device, mRenderPass, images, mExtent.width, mExtent.height);
        }
    }

    void AdRenderTarget::SetColorClearValues(VkClearValue newClearValues)
    {
        std::vector<Attachment> attachments = mRenderPass->GetAttachments();
        for (uint32_t i = 0; i < attachments.size(); ++i)
        {
            if (!IsDepthStencilFormat(attachments[i].format) && attachments[i].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR) // 如果该附件是颜色附件，并且加载操作是清除，就设置该附件的清除值
            {

                mClearValues[i] = newClearValues;
            }
        }
    }
    void AdRenderTarget::SetColorClearValues(uint32_t attachmentIndex, VkClearValue newClearValues)
    {
        std::vector<Attachment> attachments = mRenderPass->GetAttachments();
        if (attachmentIndex < mClearValues.size())
        {
            if (!IsDepthStencilFormat(attachments[attachmentIndex].format) && attachments[attachmentIndex].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR) // 如果该附件是颜色附件，并且加载操作是清除，就设置该附件的清除值
            {

                mClearValues[attachmentIndex] = newClearValues;
            }
        }
    }
    void AdRenderTarget::SetDepthStencilClearValues(VkClearValue newClearValues)
    {
        std::vector<Attachment> attachments = mRenderPass->GetAttachments();
        for (uint32_t i = 0; i < attachments.size(); ++i)
        {
            if (IsDepthStencilFormat(attachments[i].format) && attachments[i].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR) // 如果该附件是深度模板附件，并且加载操作是清除，就设置该附件的清除值
            {

                mClearValues[i] = newClearValues;
            }
        }
    }
    void AdRenderTarget::SetDepthStencilClearValue(uint32_t attachmentIndex, VkClearValue newClearValue)
    {
        std::vector<Attachment> attachments = mRenderPass->GetAttachments();
        if (attachmentIndex < mClearValues.size())
        {
            if (IsDepthStencilFormat(attachments[attachmentIndex].format) && attachments[attachmentIndex].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR) // 如果该附件是深度模板附件，并且加载操作是清除，就设置该附件的清除值
            {

                mClearValues[attachmentIndex] = newClearValue;
            }
        }
    }
}
