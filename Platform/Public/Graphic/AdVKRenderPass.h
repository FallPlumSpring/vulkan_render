#ifndef AD_VK_RENDER_PASS_H
#define AD_VK_RENDER_PASS_H
#include"Graphic/AdVKCommon.h"
#include"Graphic/AdVKDevice.h"
namespace ve
{
    class AdVKFramebuffer;

    // struct Attachment
    // {
    //     int32_t ref=-1;//引用的图像索引，-1表示不使用
    //     VkImageLayout layout=VK_IMAGE_LAYOUT_UNDEFINED;//该附件在渲染过程中使用的布局，默认未定义
    // };
    //优化后
        struct Attachment//附件的各种操作
    {
        
        VkFormat format=VK_FORMAT_UNDEFINED;//附件的格式，默认未定义
        VkAttachmentLoadOp loadOp=VK_ATTACHMENT_LOAD_OP_DONT_CARE;//加载操作，默认不关心
        VkAttachmentStoreOp storeOp=VK_ATTACHMENT_STORE_OP_DONT_CARE;//存储操作，默认不关心
        VkAttachmentLoadOp stencilLoadOp=VK_ATTACHMENT_LOAD_OP_DONT_CARE;//模板加载操作，默认不关心
        VkAttachmentStoreOp stencilStoreOp=VK_ATTACHMENT_STORE_OP_DONT_CARE;//模板存储操作，默认不关心
        VkImageLayout initialLayout=VK_IMAGE_LAYOUT_UNDEFINED;//初始布局，默认未    定义
        VkImageLayout finalLayout=VK_IMAGE_LAYOUT_UNDEFINED;//最终布局，默认未定义
        VkImageUsageFlags usage=VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;//使用标志，默认没有
        VkSampleCountFlagBits samples=VK_SAMPLE_COUNT_1_BIT;//样本数量，默认不使用多重采样
    };
    // struct RenderSubPass{
    //     Attachment inputAttachment;
    //     Attachment colorAttachment;
    //     Attachment depthStencilAttachment;//深度模板附件可以同时作为输入和输出
    //     Attachment resolveAttachment;//多重采样的解析附件
    // };
    //优化后
    struct RenderSubPass
    {
        // std::vector<Attachment> inputAttachments;//输入附件列表，可以有多个
        // std::vector<Attachment> colorAttachments;//颜色附件列表，可以有多个
        // Attachment depthStencilAttachment;//深度模板附件，只有一个
      //  Attachment resolveAttachment;//多重采样的解析附件，只有一个
      std::vector<uint32_t> inputAttachments;//输入附件索引列表，可以有多个
        std::vector<uint32_t> colorAttachments;//颜色附件索引列表，可以有多个   
        std::vector<uint32_t> depthStencilAttachment;//深度模板附件，只有一个
        VkSampleCountFlagBits sampleCount=VK_SAMPLE_COUNT_1_BIT;//样本数量，默认不使用多重采样
    };

    class AdVKRenderPass
    {
    public:
    
    //  AdVKRenderPass(AdVKDevice*device,const std::vector<VkAttachmentDescription>&attachments={},const std::vector<RenderSubPass>&subpasses={});

        AdVKRenderPass(AdVKDevice*device,const std::vector<Attachment>&attachments={},const std::vector<RenderSubPass>&subpasses={});
        ~AdVKRenderPass();
        VkRenderPass GetHandle() const { return mHandle; }
        const std::vector<Attachment>& GetAttachments() const { return mAttachments; }
        const std::vector<RenderSubPass>& GetSubpasses() const { return mSubpasses; }
        void Begin(VkCommandBuffer cmdBuffer, const AdVKFramebuffer* framebuffer, const std::vector<VkClearValue>& clearValues);
        void End(VkCommandBuffer cmdBuffer);
        uint32_t GetSubpassCount() const { return static_cast<uint32_t>(mSubpasses.size()); }
        uint32_t GetAttachmentCount() const { return static_cast<uint32_t>(mAttachments.size()); }
    private:
        VkRenderPass mHandle = VK_NULL_HANDLE;
        AdVKDevice* mDevice;
            std::vector<Attachment> mAttachments;
            std::vector<RenderSubPass> mSubpasses;
    };
}
#endif