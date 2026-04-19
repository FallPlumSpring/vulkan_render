#include "Graphic/AdVKRenderPass.h"
#include "Graphic/AdVKFrameBuffer.h"

#include "Graphic/AdVKDevice.h"

namespace ve
{
    // Keep constructor ABI aligned with the public header signature.
    AdVKRenderPass::AdVKRenderPass(AdVKDevice *device, const std::vector<Attachment> &attachments, const std::vector<RenderSubPass> &subpasses)
        : mDevice(device), mAttachments(attachments), mSubpasses(subpasses)
    {
        // 1.为空的时候，构建默认的attachment、和subpass，默认一个subpass有颜色附件，mttachment有一个颜色附件
        if (subpasses.empty())
        {
            if (attachments.empty())
            {
                Attachment defaultAttachment = {
             
                    .format = device->GetSettings().surfaceFormat, // 默认使用设备设置(想要)中的交换链图像格式
                    //.samples = VK_SAMPLE_COUNT_1_BIT,
                    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,            // 每次渲染开始前清空附件内容
                    .storeOp = VK_ATTACHMENT_STORE_OP_STORE,          // 每次渲染结束后保留附件内容，以便呈现
                    .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, // 默认只有颜色附件，不使用模板附件，所以加载操作无关紧要
                    .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                  //  .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,    // 每次渲染开始前不关心附件的布局，驱动会自动转换到合适的布局
               
                    .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, // 每次渲染结束后将附件转换为适合呈现的布局，以便交换链使用
              
                    .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT // 默认附件用作颜色附件
                };










      
                mAttachments.push_back(defaultAttachment);
            }
            RenderSubPass defaultSubpass = {
                //.inputAttachment = {.ref = -1, .layout = VK_IMAGE_LAYOUT_UNDEFINED},
             //   .colorAttachment = {.ref = 0, .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL}, // 默认使用第一个附件作为颜色附件，并且在渲染过程中使用适合颜色附件的布局
                // .depthStencilAttachment = {.ref = -1, .layout = VK_IMAGE_LAYOUT_UNDEFINED},
                //.resolveAttachment = {.ref = -1, .layout = VK_IMAGE_LAYOUT_UNDEFINED}
              .colorAttachments = {0} ,// 默认使用第一个附件作为颜色附件，并且在渲染过程中使用适合颜色附件的布局
                .sampleCount = VK_SAMPLE_COUNT_1_BIT // 默认不使用多重采样，所以样本数量为1
                
            };
            mSubpasses.push_back(defaultSubpass);
 
        }
        // 2.根据attchment构建subpass,修正不规范的输入subpass
        // std::vector<VkSubpassDescription> subpassDescriptions(mSubpasses.size());
        //  for (int i=0; i < mSubpasses.size(); ++i)
        // {
        //     RenderSubPass subpass = mSubpasses[i];
        //     if (subpass.inputAttachment.ref >= 0 && subpass.inputAttachment.layout == VK_IMAGE_LAYOUT_UNDEFINED)
        //     {

        //         subpass.inputAttachment.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL; // 如果用户没有指定颜色附件的布局，就默认使用适合着色器读取的布局，这样就可以在后续的渲染过程中直接读取颜色附件的内容了
        //     }
        //     if (subpass.colorAttachment.ref >= 0 && subpass.colorAttachment.layout == VK_IMAGE_LAYOUT_UNDEFINED)
        //     {
        //         subpass.colorAttachment.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; // 如果用户没有指定颜色附件的布局，就默认使用适合颜色附件的布局，这样就可以在后续的渲染过程中直接将颜色写入颜色附件了
        //     }
        //     if (subpass.depthStencilAttachment.ref >= 0 && subpass.depthStencilAttachment.layout == VK_IMAGE_LAYOUT_UNDEFINED)
        //     {
        //         subpass.depthStencilAttachment.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL; // 如果用户没有指定深度模板附件的布局，就默认使用适合深度模板附件的布局，这样就可以在后续的渲染过程中直接将深度和模板写入深度模板附件了
        //     }
        //     if (subpass.resolveAttachment.ref >= 0 && subpass.resolveAttachment.layout == VK_IMAGE_LAYOUT_UNDEFINED)
        //     {
        //         subpass.resolveAttachment.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; // 如果用户没有指定解析附件的布局，就默认使用适合颜色附件的布局，这样就可以在后续的渲染过程中直接将解析结果写入解析附件了
        //     }

              std::vector<VkSubpassDescription> subpassDescriptions(mSubpasses.size());
        std::vector<VkAttachmentReference> inputAttachmentRefs[mSubpasses.size()];
        std::vector<VkAttachmentReference> colorAttachmentRefs[mSubpasses.size()];
        std::vector<VkAttachmentReference> depthStencilAttachmentRefs[mSubpasses.size()];
        VkAttachmentReference resolveAttachmentRefs[mSubpasses.size()];
        for(int i=0; i < mSubpasses.size(); ++i){

            

            RenderSubPass subpass = mSubpasses[i];
            // 修正不规范的输入subpass
            for (const auto &inputAttachment : subpass.inputAttachments)
            {

                
               inputAttachmentRefs[i].push_back({inputAttachment,VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL});//输入附件是“读”
            }
            for (const auto &colorAttachment : subpass.colorAttachments)
            {
                colorAttachmentRefs[i].push_back({colorAttachment,VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL});
                mAttachments[colorAttachment].samples= subpass.sampleCount; // 如果该subpass使用了颜色附件，就将该附件的样本数量设置为该subpass的样本数量，这样就可以在后续的渲染过程中正确地使用多重采样了
                if(subpass.sampleCount > VK_SAMPLE_COUNT_1_BIT){
                    mAttachments[colorAttachment].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; // 如果该subpass使用了多重采样，就将该附件的最终布局设置为适合颜色附件的布局，这样就可以在后续的渲染过程中正确地使用多重采样了
                }//这个判断的意图是：当开启 MSAA（sampleCount 大于 1）时，把“多重采样颜色附件”的最终布局保留为颜色附件可写布局，避免错误地把它当成可直接呈现的图像
            }
            for (const auto &depthStencilAttachment : subpass.depthStencilAttachment)
            {
                depthStencilAttachmentRefs[i].push_back({depthStencilAttachment,VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL});
                mAttachments[depthStencilAttachment].samples = subpass.sampleCount; // 如果该subpass使用了深度模板附件，就将该附件的样本数量设置为该subpass的样本数量，这样就可以在后续的渲染过程中正确地使用多重采样了      
            }
            //handle 多重采样数组
            if(subpass.sampleCount > VK_SAMPLE_COUNT_1_BIT){
                //构造多重采样附件
                mAttachments.push_back(Attachment{

                    .format = device->GetSettings().surfaceFormat, // 多重采样附件的格式与颜色附件相同
                    .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,//不做清平
                    .storeOp = VK_ATTACHMENT_STORE_OP_STORE, // 每次渲染结束后不保留多重采样附件的内容，因为我们会将解析结果写入颜色附件，所以多重采样附件的内容不重要了
                    .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, // 默认只有颜色附件，不使用模板附件，所以加载操作无关紧要
                    .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED, // 每次渲染开始前不关心多重采样附件的布局，驱动会自动转换到合适的布局
                    .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, // 每次渲染结束后将多重采样附件转换为适合颜色附件的布局，以便解析结果写入颜色附件时使用
                    .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT // 多重采样附件只用作颜色附件，并且是临时的，所以使用适合临时附件的使用标志，这样驱动可能会优化内存分配和访问性能
                });
             resolveAttachmentRefs[i]={static_cast<uint32_t>(mAttachments.size()-1),VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
            }
        
            // 2.1为每一个subpass构建VkSubpassDescription结构体数组，为了构建createrenderpass
            //             typedef struct VkSubpassDescription {
            //     VkSubpassDescriptionFlags       flags;
            //     VkPipelineBindPoint             pipelineBindPoint;
            //     uint32_t                        inputAttachmentCount;
            //     const VkAttachmentReference*    pInputAttachments;
            //     uint32_t                        colorAttachmentCount;//颜色可以多个，但我定义的Pass结构体里只有一个，所以要么0要么1
            //     const VkAttachmentReference*    pColorAttachments;
            //     const VkAttachmentReference*    pResolveAttachments;
            //     const VkAttachmentReference*    pDepthStencilAttachment;
            //     uint32_t                        preserveAttachmentCount;
            //     const uint32_t*                 pPreserveAttachments;
            // } VkSubpassDescription;
            // “引用某个附件”的描述结构体，后续会用到
            // VkAttachmentReference inputAttachmentRef[] = {{// 如果该subpass使用了输入附件，就构建一个VkAttachmentReference结构体，否则就设置为nullptr
            //                                                static_cast<uint32_t>(subpass.inputAttachment.ref),
            //                                                 subpass.inputAttachment.layout}};
            // VkAttachmentReference colorAttachmentRef[] = {{static_cast<uint32_t>(subpass.colorAttachment.ref),
            //                                                subpass.colorAttachment.layout}};
            // VkAttachmentReference depthStencilAttachmentRef[] = {{static_cast<uint32_t>(subpass.depthStencilAttachment.ref),
            //                                                       subpass.depthStencilAttachment.layout}};
            // VkAttachmentReference resolveAttachmentRef[] = {{static_cast<uint32_t>(subpass.resolveAttachment.ref),
            //                                                  .layout = subpass.resolveAttachment.layout}};

        //     subpassDescriptions[i].flags = 0,
        //         subpassDescriptions[i].pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS, // 默认都是图形管线
        //        subpassDescriptions[i] .inputAttachmentCount = subpass.inputAttachment.ref >= 0 ?ARRAY_SIZE(inputAttachmentRef): 0,    // 如果该subpass使用了输入附件，就设置输入附件数量为1，否则为0
        //         subpassDescriptions[i].pInputAttachments = subpass.inputAttachment.ref >= 0 ? inputAttachmentRef: nullptr,
        //         subpassDescriptions[i].colorAttachmentCount = subpass.colorAttachment.ref >= 0 ?ARRAY_SIZE(colorAttachmentRef): 0,    // 如果该subpass使用了颜色附件，就设置颜色附件数量为1，否则为0
        //         subpassDescriptions[i].pColorAttachments = subpass.colorAttachment.ref >= 0 ? colorAttachmentRef: nullptr,
        //         subpassDescriptions[i].pResolveAttachments = subpass.resolveAttachment.ref >= 0 ? resolveAttachmentRef: nullptr,
        //         subpassDescriptions[i].pDepthStencilAttachment = subpass.depthStencilAttachment.ref >= 0 ? depthStencilAttachmentRef: nullptr,
        //         subpassDescriptions[i].preserveAttachmentCount = 0,
        //         subpassDescriptions[i].pPreserveAttachments = nullptr; // 本框架暂时不支持保留附件，所以保留附件数量为0，保留附件数组为nullptr
        // }
      subpassDescriptions[i].flags = 0;
        subpassDescriptions[i].pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
               subpassDescriptions[i] .inputAttachmentCount =  inputAttachmentRefs[i].size();// 如果该subpass使用了输入附件，就设置输入附件数量为1，否则为0
                subpassDescriptions[i].pInputAttachments = inputAttachmentRefs[i].data();
                subpassDescriptions[i].colorAttachmentCount = colorAttachmentRefs[i].size();    // 如果该subpass使用了颜色附件，就设置颜色附件数量为1，否则为0
                subpassDescriptions[i].pColorAttachments = colorAttachmentRefs[i].data();
                subpassDescriptions[i].pResolveAttachments = subpass.sampleCount > VK_SAMPLE_COUNT_1_BIT ? &resolveAttachmentRefs[i] : nullptr;
                subpassDescriptions[i].pDepthStencilAttachment =depthStencilAttachmentRefs[i].data();
                subpassDescriptions[i].preserveAttachmentCount = 0;
                subpassDescriptions[i].pPreserveAttachments = nullptr; // 本框架暂时不支持保留附件，所以保留附件数量为0，保留附件数组为nullptr
        }



        // 2.2为每2个subpass之间构建VkSubpassDependency结构体数组，默认没有依赖关系
        //          std::vector<VkSubpassDependency> dependencies;
        //  typedef struct VkSubpassDependency {
        //      uint32_t                srcSubpass;
        //      uint32_t                dstSubpass;
        //      VkPipelineStageFlags    srcStageMask;
        //      VkPipelineStageFlags    dstStageMask;
        //      VkAccessFlags           srcAccessMask;
        //      VkAccessFlags           dstAccessMask;
        //      VkDependencyFlags       dependencyFlags;
        //  } VkSubpassDependency;
            std::vector<VkSubpassDependency> dependencies(mSubpasses.size() - 1); // 每2个subpass之间有一个依赖关系，所以依赖关系数量为subpass数量-1
           if(mSubpasses.size() > 1){
            
               for (int i = 0; i < mSubpasses.size() - 1; ++i)
            {
                dependencies[i] = {
                    .srcSubpass = static_cast<uint32_t>(i),
                    .dstSubpass = static_cast<uint32_t>(i + 1),
                    .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, // 默认前一个subpass的颜色附件输出阶段依赖后一个subpass的颜色附件输入阶段
                    .dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                    .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, // 默认前一个subpass的颜色附件写入依赖后一个subpass的颜色附件读取
                    .dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
                    .dependencyFlags = 0};
            }
           }
         
        //  3.构建VkRenderPassCreateInfo结构体
        //         typedef struct VkRenderPassCreateInfo {
        //     VkStructureType                   sType;
        //     const void*                       pNext;
        //     VkRenderPassCreateFlags           flags;
        //     uint32_t                          attachmentCount;
        //     const VkAttachmentDescription*    pAttachments;//每个subpass的文件引用
        //     uint32_t                          subpassCount;
        //     const VkSubpassDescription*       pSubpasses;
        //     uint32_t                          dependencyCount;//多个subpass之间的依赖关系数量，默认没有依赖关系
        //     const VkSubpassDependency*        pDependencies;
        // } VkRenderPassCreateInfo;
        std::vector<VkAttachmentDescription> vkAttachmentDescriptions;
        vkAttachmentDescriptions.reserve(mAttachments.size());
        for (const Attachment &attachment : mAttachments)
        {
            VkAttachmentDescription attachmentDescription = {
                .flags = 0,
                .format = attachment.format,
                .samples = attachment.samples,
                .loadOp = attachment.loadOp,
                .storeOp = attachment.storeOp,
                .stencilLoadOp = attachment.stencilLoadOp,
                .stencilStoreOp = attachment.stencilStoreOp,
                .initialLayout = attachment.initialLayout,
                .finalLayout = attachment.finalLayout};
            vkAttachmentDescriptions.push_back(attachmentDescription);
        }
        VkRenderPassCreateInfo renderPassInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .attachmentCount = static_cast<uint32_t>(mAttachments.size()),
            .pAttachments = vkAttachmentDescriptions.data(),
            .subpassCount = static_cast<uint32_t>(subpassDescriptions.size()),
            .pSubpasses = subpassDescriptions.data(),
            .dependencyCount = static_cast<uint32_t>(dependencies.size()),
            .pDependencies = dependencies.data()

        };

        CALL_VK(vkCreateRenderPass(mDevice->GetHandle(), &renderPassInfo, nullptr, &mHandle));
        LOG_T("{0}:Vulkan render pass{1} created successfully with {2} attachments and {3} subpasses", __FUNCTION__, (void *)mHandle, mAttachments.size(), mSubpasses.size());
    }
    AdVKRenderPass::~AdVKRenderPass() {
        if (mHandle != VK_NULL_HANDLE)
        {
      VK_D(RenderPass, mDevice->GetHandle(), mHandle);
            LOG_T("{0}:Vulkan render pass{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }
    }

    
    void AdVKRenderPass::Begin(VkCommandBuffer cmdBuffer, const AdVKFramebuffer *framebuffer, const std::vector<VkClearValue> &clearValues)
{
    VkRect2D renderArea={
        .offset={0,0},//左上角坐标
        .extent={framebuffer->GetWidth(),framebuffer->GetHeight()}
    };
    VkRenderPassBeginInfo renderPassBeginInfo = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .pNext = nullptr,
        .renderPass = mHandle,
        .framebuffer = framebuffer->GetHandle(),
        .renderArea = renderArea,
        .clearValueCount = static_cast<uint32_t>(clearValues.size()),
        .pClearValues = clearValues.data()};//pClearValues 是一个数组，每个元素对应一个 attachment 的清除值
    vkCmdBeginRenderPass(cmdBuffer, &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE); // 所有渲染命令直接写到主命令缓冲区里
    }
void AdVKRenderPass::End(VkCommandBuffer cmdBuffer)
{
     vkCmdEndRenderPass(cmdBuffer);
}

}

