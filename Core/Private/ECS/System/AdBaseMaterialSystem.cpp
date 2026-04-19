#include "ECS/System/AdBaseMaterialSystem.h"
// #include "AdFileUtil.h"
// #include "AdGeometryUtil.h"
// #include "render/AdRenderTarget.h"
// #include "AdGraphicContext.h"
// #include "AdApplication.h"
// #include "ECS/AdEntity.h"

// // #include "ECS/Component/AdMeshComponent.h"
// #include "Graphic/AdVKFrameBuffer.h"
// #include "render/AdRenderTarget.h"
// #include "ECS/AdEntity.h"
// #include "ECS/Component/AdLookAtCameraComponent.h"

// #include "ECS/Component/AdTransformComponent.h"

#include "AdFileUtil.h"
#include "AdGeometryUtil.h"
#include "AdApplication.h"

#include "Render/AdRenderContext.h"
#include "Render/AdRenderTarget.h"

#include "Graphic/AdVKPipeline.h"
#include "Graphic/AdVKFrameBuffer.h"

#include "ECS/AdEntity.h"
#include "ECS/Component/AdLookAtCameraComponent.h"
#include "ECS/Component/AdTransformComponent.h"
#include "ECS/Component/Material/AdBaseMaterialComponent.h"

namespace ve
{

    void AdBaseMaterialSystem::OnInit(AdVKRenderPass *renderPass)
    {
        // 3.piprline
       
        ve::AdVKDevice *device = GetDevice();
        // ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

        ve::ShaderLayout shaderLayout = {

            .mPushConstantRanges = {
                {.stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                 .offset = 0,
                 .size = sizeof(PushConstants)}},
            // .mDescriptorSetLayouts=
        };
        // 1.PIPELINE->SHADER,LAYOUT,PIPELINE,CONFIG
        // std::shared_ptr<ve::AdVKPipelineLayout> pipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device.get(), AD_RES_SHADER_DIR "00_hello_triangle.vert", AD_RES_SHADER_DIR "00_hello_triangle.frag");
        mPipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device, AD_RES_SHADER_DIR "01_hello_buffer.vert", AD_RES_SHADER_DIR "01_hello_buffer.frag", shaderLayout);
        mPipeline = std::make_shared<ve::AdVKPipeline>(device, renderPass, mPipelineLayout.get());

        std::vector<VkVertexInputBindingDescription> vertexBindingDescriptions = {
            //             vertexBindingDescriptions 说明“整条顶点记录”的布局
            // binding = 0：这组描述对应顶点缓冲槽位 0。从0开始走
            // stride = sizeof(Vertex)：每个顶点占多少字节。你的 Vertex 是 vec3 + vec2 + vec3，通常是 32 字节（12 + 8 + 12）。
            // inputRate = VK_VERTEX_INPUT_RATE_VERTEX：每处理 1 个顶点，就向后走一个 stride。
            // vertexAttributeDescriptions 说明“顶
            {
                .binding = 0,
                .stride = sizeof(ve::AdVertex),          // 步长
                .inputRate = VK_VERTEX_INPUT_RATE_VERTEX //.inputRate = VK_VERTEX_INPUT_RATE_VERTEX 的意思是：按“每个顶点”前进一次数据。也就是每处理一个顶点，就从该绑定里读取下一份顶点属性（position/normal/uv 等）。
            }};
        std::vector<VkVertexInputAttributeDescription> vertexAttributeDescriptions = {
            // 决定顶点内部分布
            {
                .location = 0,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT, // position,vec3
                .offset = offsetof(ve::AdVertex, position)},
            {.location = 1,
             .binding = 0,
             .format = VK_FORMAT_R32G32_SFLOAT, // texCoord
             .offset = offsetof(ve::AdVertex, texcoord0)},
            {.location = 2,
             .binding = 0,
             .format = VK_FORMAT_R32G32B32_SFLOAT, // normal
             .offset = offsetof(ve::AdVertex, normal)},
        };
        mPipeline
            ->SetVertexInputState(vertexBindingDescriptions, vertexAttributeDescriptions) // 后续根据需要设置顶点输入状态信息
            ->SetInputAssemblyState(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, VK_FALSE)        // 后续根据需要设置输入装配状态信息
                                                                                          // ->SetRasterizationState({}) // 后续根据需要设置光栅化状态信息
                                                                                          // ->SetMultisampleState(VK_SAMPLE_COUNT_1_BIT) // 后续根据需要设置多重采样状态信息
                                                                                          // ->SetDepthStencilState({}) // 后续根据需要设置深度模板状态信息
                                                                                          //   ->SetColorBlendAttachmentState(VK_FALSE, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ZERO, VK_BLEND_OP_ADD) // 后续根据需要设置颜色混合状态信息
            ->SetDynamicState({VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR})      // 动态，不写死
            ->SetMultisampleState(VK_SAMPLE_COUNT_4_BIT)                                  // 后续根据需要设置多重采样状态信息
            ->EnableAlphaBlending()                                                       // 后续根据需要启用颜色混合
            ->EnableDepthTest();                                                          // 后续根据需要启用深度测试
        mPipeline->Create();
    }

    void AdBaseMaterialSystem::OnRender(VkCommandBuffer commandBuffer, AdRenderTarget *renderTarget)
    {

        // 1.entt::each
      AdScene *scene = GetScene();
        if (!scene)
        {
            return;
        }
        entt::registry &registry = scene->GetRegistry();
        auto entityView = registry.view<AdTransformComponent, AdBaseMaterialComponent>();
        // 找组件,这个视图只包含同时拥有这 3 个组件的实体：
        if (entityView.begin() == entityView.end())
        {
            return;
        }
        // 2.绑定管线
        mPipeline->Bind(commandBuffer);
        // 3.全局参数
        ve::AdVKFramebuffer *currentFramebuffer = renderTarget->GetCurrentFramebuffer();
        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(currentFramebuffer->GetWidth());
        viewport.height = static_cast<float>(currentFramebuffer->GetHeight());
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = {currentFramebuffer->GetWidth(), currentFramebuffer->GetHeight()};

        vkCmdSetViewport(commandBuffer, 0, 1, &viewport); // firstViewport	0	从第 0 个 viewport 开始设置,viewportCount	1	设置 1 个 viewport
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);   // 告诉 GPU 这一帧要用哪些 viewport。通常就是设置 1 个全屏 viewport

        // vkCmdPushConstants(mCmdBuffers[imageIndex], mPipelineLayout->GetHandle(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(PushConstants), &mPushConstants); // 把常量数据直接推送到命令缓冲区，供顶点着色器使用。这里我们推送了一个包含模型、视图和投影矩阵的结构体。{

        ////4.自定义参数
        // glm::mat4 model = glm::rotate(glm::mat4(1.0f), glm::radians(17.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        // glm::mat4 view = glm::lookAt(glm::vec3(0, 0, 1.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        // glm::mat4 projection = glm::perspective(glm::radians(45.0f), currentFramebuffer->GetWidth() / (float)currentFramebuffer->GetHeight(), 0.1f, 10.0f);
        // projection[1][1] *= -1.0f; // GLM 默认是 OpenGL 风格，Vulkan 需翻转 Y

        glm::mat4 projection=GetProjMat(renderTarget);
        glm::mat4 view= GetViewMat(renderTarget);
   
        // 5.mesh list draw
        entityView.each([this, &commandBuffer, &projection, &view](auto e, const AdTransformComponent &transformComp, const AdBaseMaterialComponent &materialComp)
        {
          //(const auto &e, const AdTransformComponent &transformComp, const AdMeshComponent &meshComp, const AdBase    MaterialComponent &matComp)
// 含义：每次遍历传进来的参数。
// [this,&commandBuffer,&projection,&view]
// 含义：lambda 捕获列表。
          
        //     if(meshComp.GetMesh())
        //         {
        //                     PushConstants pushConstants;
        //             pushConstants.model=transformComp.GetTransform();
        //     pushConstants.projection=projection;
        //     pushConstants.view=view;

        //     pushConstants.colorType=matComp.GetColorType();

        //     vkCmdPushConstants(commandBuffer,mPipelineLayout->GetHandle(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(PushConstants), &pushConstants);
        //      // 把常量数据直接推送到命令缓冲区，供顶点着色器使用。这里我们推送了一个包含模型、视图和投影矩阵的结构体。{
        //        meshComp.GetMesh()->Draw(commandBuffer);
        //    } });
                  auto meshMaterials = materialComp.GetMeshMaterials();
         for (const auto &entry: meshMaterials){
                AdBaseMaterial *material = entry.first;
                if(!material){
                    LOG_W("TODO: default material or error material ?");
                    continue;
                }
                PushConstants pushConstants {
                        //.matrix = projMat * viewMat * transComp.GetTransform(),
                        .model = transformComp.GetTransform(),
                        .view = view,
                        .projection = projection,
                        .colorType = material->colorType
                };
                vkCmdPushConstants(commandBuffer, mPipelineLayout->GetHandle(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(pushConstants), &pushConstants);

                // mesh list draw
                for (const auto &meshIndex: entry.second){
                    AdMesh *mesh = materialComp.GetMesh(meshIndex);
                    if(mesh){
                        mesh->Draw(commandBuffer);
                    }
                }
            } });
    }

    void AdBaseMaterialSystem::OnDestroy()
    {
        mPipeline.reset();
        mPipelineLayout.reset();
    }

}
