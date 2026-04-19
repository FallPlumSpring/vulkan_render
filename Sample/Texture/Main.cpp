#include "AdEntryPoint.h"
#include "AdFileUtil.h"
#include "AdGeometryUtil.h"
#include "render/AdRenderTarget.h"
#include "Graphic/AdVKRenderPass.h"
#include "Graphic/AdVKPipeline.h"
#include "Graphic/AdVKCommandBuffer.h"
#include "render/AdMesh.h"
#include "Graphic/AdVKQueue.h"
#include "Graphic/AdDescriptorSet.h"
#include"render/AdTexture.h"
#include "render/AdSampler.h"
struct GlobalUbo
{
    glm::mat4 projection;
    glm::mat4 view;
};
struct InstanceUbo
{
    glm::mat4 model;
};

class SandBoxApp : public ve::AdApplication
{
protected:
    void OnConfiguration(ve::AppSettings *settings) override
    {
        settings->width = 1280;
        settings->height = 720;
        settings->title = "Texture";
    }
    void OnInit() override
    {

        //  1.render context
        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        // 在这里进行一些特定的初始化操作，比如加载资源、设置初始状态等

        // 2.render target
        std::vector<ve::Attachment> attachments = {
            {
                .format = swapchain->GetSurfaceInfo().formats.format, // 默认使用设备设置(想要)中的交换链图像格式

                .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,            // 每次渲染开始前清空附件内容
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,          // 每次渲染结束后保留附件内容，以便呈现
                .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, // 默认只有颜色附件，不使用模板附件，所以加载操作无关紧要
                .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,     // 每次渲染开始前不关心附件的布局，驱动会自动转换到合适的布局
                .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, // 每次渲染结束后将附件转换为适合呈现的布局，以便交换链使用
                .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,   // 该附件用作颜色附件
                .samples = VK_SAMPLE_COUNT_1_BIT,
            },
            {
                .format = device->GetSettings().depthFormat, // 深度附件使用32位浮点格式

                .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,            // 每次渲染开始前清空附件内容
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,          // 每次渲染结束后不保留附件内容，因为我们不需要呈现深度附件
                .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, // 不使用模板附件，所以加载操作无关紧要
                .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,                     // 每次渲染开始前不关心附件的布局，驱动会自动转换到合适的布局
                .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL // 每次渲染结束后将附件转换为适合深度模板附件的布局，以便在渲染过程中使用
                ,
                .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, // 该附件用作
                .samples = VK_SAMPLE_COUNT_1_BIT,
            }

        };
        std::vector<ve::RenderSubPass> subpasses = {
            {
                // .inputAttachment = {-1, VK_IMAGE_LAYOUT_UNDEFINED}, // 不使用输入附件
                .colorAttachments = {0},       // 使用第0个附件作为颜色附件，渲染过程中使用适合颜色附件的布局
                .depthStencilAttachment = {1}, // 使用第1个附件作为深度模板附件

                .sampleCount = VK_SAMPLE_COUNT_4_BIT // 不使用多重采样
            }};

        mRenderPass = std::make_shared<ve::AdVKRenderPass>(device, attachments, subpasses);
        mRenderTarget = std::make_shared<ve::AdRenderTarget>(mRenderPass.get());
        mRenderTarget->SetColorClearValues({{{0.1f, 0.1f, 0.1f, 1.0f}}}); // 设置颜色附件的清屏颜色为暗灰色
        mRenderTarget->SetDepthStencilClearValues({1.0f, 0});             // 设置深度模板附件的清屏值，深度清屏为1.0（最远），模板清屏为0

        // 3.piprline




        //descriptor set layout
        mGlobalDescriptorSetLayout= std::make_shared<ve::AdDescriptorSetLayout>(device, std::vector<VkDescriptorSetLayoutBinding>{
                                                                                      {
                                                                                          .binding = 0,
                                                                                          .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                                                                          .descriptorCount = 1,
                                                                                          .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                                                                                      },
                                                                                               {
                                                                                          .binding = 1,
                                                                                          .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                                                                          .descriptorCount = 1,
                                                                                          .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                                                                                      },
                                                                                         {
                                                                                          .binding = 2,
                                                                                          .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                                                                          .descriptorCount = 1,
                                                                                          .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
                                                                                      },
                                                                                               {
                                                                                          .binding = 3,
                                                                                          .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                                                                          .descriptorCount = 1,
                                                                                          .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
                                                                                      }
                                                                                    
                                                                                    
                                                                                    
                                                                                    });

        ve::ShaderLayout shaderLayout = {

         .mDescriptorSetLayouts = {mGlobalDescriptorSetLayout->GetHandle()},
       
        };
        // 1.PIPELINE->SHADER,LAYOUT,PIPELINE,CONFIG
        // std::shared_ptr<ve::AdVKPipelineLayout> pipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device.get(), AD_RES_SHADER_DIR "00_hello_triangle.vert", AD_RES_SHADER_DIR "00_hello_triangle.frag");
        mPipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device, AD_RES_SHADER_DIR "02_description_set.vert", AD_RES_SHADER_DIR "02_description_set.frag", shaderLayout);
        mPipeline = std::make_shared<ve::AdVKPipeline>(device, mRenderPass.get(), mPipelineLayout.get());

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

        //create descriptor pool
        mGlobalDescriptorSetPool= std::make_shared<ve::AdDescriptorSetPool>(device, std::vector<VkDescriptorPoolSize>{
                                                                                      {
                                                                                          .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                                                                          .descriptorCount = 2, // 这个数量要根据实际需求设置，确保足够分配全局UBO和纹理采样器描述符
                                                                                      },
                                                                                               {
                                                                                          .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                                                                          .descriptorCount = 2, // 这个数量要根据实际需求设置，确保足够分配纹理采样器描述符
                                                                                      }
                                                                                    },
                                                                                    1 // 最大描述符集数量，根据实际需求设置，确保足够分配全局UBO和纹理采样器描述符集
                                                                                    );
 //allocate  descriptor set
        mGlobalDescriptorSets = mGlobalDescriptorSetPool->AllocateDescriptorSet(mGlobalDescriptorSetLayout.get(), 1);
        mGlobalUniformBuffer=std::make_shared<ve::AdVKBuffer>(device, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, sizeof(GlobalUbo), true, nullptr);
                mInstanceBuffer=std::make_shared<ve::AdVKBuffer>(device, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, sizeof(InstanceUbo), true, nullptr);
 mSampler = std::make_shared<ve::AdSampler>();

                mTexture0=std::make_shared<ve::AdTexture>(AD_RES_TEXTURE_DIR "R-C.jpeg");
                mTexture1=std::make_shared<ve::AdTexture>(AD_RES_TEXTURE_DIR "awesomeface.png");
        // 4.framebuffer

        // 2.COMMAND BUFFER->DRAW CALL

        mCmdBuffers.resize(swapchain->GetImages().size());
        for (size_t i = 0; i < mCmdBuffers.size(); ++i)
        {
            mCmdBuffers[i] = device->GetDefaultCommandPool()->AllocateCommandBuffer();
        }

        // 5.mesh
        std::vector<ve::AdVertex> vertices;
        std::vector<uint32_t> indices;
        ve::AdGeometryUtil::CreateCube(-0.5f, 0.5f, -0.5f, 0.5f, -0.5f, 0.5f, vertices, indices);
        mCubeMesh = std::make_shared<ve::AdMesh>(vertices, indices);

               // 6.同步对象
        mImageAvailableSemaphores.resize(mSyncFrameCount);
        mSubmitSemaphores.resize(mSyncFrameCount);
        mFrameFences.resize(mSyncFrameCount);

 

        VkSemaphoreCreateInfo semaphoreInfo{

            .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0
        };
       

        VkFenceCreateInfo fenceInfo{
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            .pNext = nullptr,
            .flags = VK_FENCE_CREATE_SIGNALED_BIT // 创建时就设置为已触发状态，避免第一次等待时死锁
        };
      
        for (size_t i = 0; i < mSyncFrameCount; i++)
        {

            CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &mImageAvailableSemaphores[i]));
            CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &mSubmitSemaphores[i]));
            CALL_VK(vkCreateFence(device->GetHandle(), &fenceInfo, nullptr, &mFrameFences[i]));
        }
    }
    void OnUpdate(float deltaTime) override
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        // 在这里进行游戏逻辑更新等操作，deltaTime是两帧之间的时间差，单位为秒
        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
        float time = std::chrono::duration<float>(currentTime - mStartTime).count();
        mInstanceUbo.model = glm::rotate(glm::mat4(1.0f), glm::radians(17.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // 绕Y轴旋转
                                                                                                               // mPushConstants.view = glm::rotate(mPushConstants.view, time * glm::radians(0.17f * time), glm::vec3(1.0f, 0.0f, 0.0f));

        // mPushConstants.projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 10.0f);
 
 mGlobalUbo.view = glm::lookAt(glm::vec3(0, 0, 2.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f)); //
   mGlobalUbo.projection = glm::perspective(glm::radians(45.0f), swapchain->GetWidth() / (float)swapchain->GetHeight(), 0.1f, 10.0f);
    }
    void OnRender() override
    {
        // 在这里进行绘制操作，比如调用渲染器绘制场景等
        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

        // cpu-GPU同步，确保上一帧渲染完成才继续执行下一帧的渲染工作,cpu等待gpu，gpu完成后cpu继续工作+
        CALL_VK(vkWaitForFences(device->GetHandle(), 1, &mFrameFences[mCurrentFrame], VK_TRUE, UINT64_MAX)); // 等待当前帧的fence触发，确保GPU完成前一帧的渲染工作
        CALL_VK(vkResetFences(device->GetHandle(), 1, &mFrameFences[mCurrentFrame]));                        // 重置fence为未触发状态，为下一帧的同步做准备
                                                                                                             // 切换到下一帧的索引，循环使用同步对象

        // 1.获取交换链图片
        int32_t imageIndex = -1;
        VkResult result = swapchain->AcquireImage(&imageIndex, mImageAvailableSemaphores[mCurrentFrame]);
        CALL_VK(result);

        if (result == VK_ERROR_OUT_OF_DATE_KHR) // 交换链过时了，通常是窗口被调整大小了，这时候需要重新创建交换链和相关资源
        {
            CALL_VK(vkDeviceWaitIdle(device->GetHandle())); // 确保 GPU 不再使用交换链相关资源
            VkExtent2D orginExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            bool bSuc = swapchain->Recreate();
            VkExtent2D newExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            if (bSuc && (orginExtent.width != newExtent.width || orginExtent.height != newExtent.height))
            {
                mRenderTarget->SetExtent(newExtent); // 交换链尺寸改变了，调整渲染目标的尺寸以适应新的交换链尺寸
            }
            result = swapchain->AcquireImage(&imageIndex, mImageAvailableSemaphores[mCurrentFrame]); // 重新获取交换链图片索引
            if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
            {
                LOG_E("Failed to acquire swapchain image after recreation: {0}", VkResultToCString(result));
                return; // 获取图片失败，无法继续渲染
            }
        }

        // 2.为每个交换链图片开始命令缓冲
        ve::AdVKCommandPool::BeginCommandBuffer(mCmdBuffers[imageIndex]); // 缓冲区数量对于交换链图片数量来说是足够的，直接用imageIndex索引就行了
        mRenderTarget->Begin(mCmdBuffers[imageIndex]);                    // 开始渲染目标，传入当前交换链图片的索引，以便正确绑定对应的帧缓冲

        mPipeline->Bind(mCmdBuffers[imageIndex]);
        ve::AdVKFramebuffer *currentFramebuffer = mRenderTarget->GetCurrentFramebuffer();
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

        vkCmdSetViewport(mCmdBuffers[imageIndex], 0, 1, &viewport); // firstViewport	0	从第 0 个 viewport 开始设置,viewportCount	1	设置 1 个 viewport
        vkCmdSetScissor(mCmdBuffers[imageIndex], 0, 1, &scissor);   // 告诉 GPU 这一帧要用哪些 viewport。通常就是设置 1 个全屏 viewport

       // vkCmdPushConstants(mCmdBuffers[imageIndex], mPipelineLayout->GetHandle(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(PushConstants), &mPushConstants); // 把常量数据直接推送到命令缓冲区，供顶点着色器使用。这里我们推送了一个包含模型、视图和投影矩阵的结构体。{

       vkCmdBindDescriptorSets(mCmdBuffers[imageIndex], VK_PIPELINE_BIND_POINT_GRAPHICS, mPipelineLayout->GetHandle(), 0, 1, &mGlobalDescriptorSets[0], 0, nullptr); // 在命令缓冲区中绑定描述符集，供顶点着色器和片段着色器使用。这里我们绑定了之前分配和更新的全局描述符集。
       mGlobalUniformBuffer->WriteData(&mGlobalUbo); // 更新全局UBO的数据，确保最新的视图和投影矩阵被写入到GPU内存中
       mInstanceBuffer->WriteData(&mInstanceUbo); // 更新实例UBO的数据，确保最新的模型矩阵被写入到GPU内存中
       UpdateGlobalDescriptorSet(); // 更新全局描述符集的数据，确保最新的UBO和纹理信息被绑定

        vkCmdBindDescriptorSets(mCmdBuffers[imageIndex], VK_PIPELINE_BIND_POINT_GRAPHICS, mPipelineLayout->GetHandle(), 0, 1, &mGlobalDescriptorSets[0], 0, nullptr); // 在命令缓冲区中绑定描述符集，供顶点着色器和片段着色器使用。这里我们绑定了之前分配和更新的全局描述符集。
       mCubeMesh->Draw(mCmdBuffers[imageIndex]); // 绘制立方体网格，传入当前交换链图片的索引，以便正确绑定对应的帧缓冲
       mRenderTarget->End(mCmdBuffers[imageIndex]);

        ve::AdVKCommandPool::EndCommandBuffer(mCmdBuffers[imageIndex]);

        // 3

        device->GetFirstGraphicQueue()->Submit({mCmdBuffers[imageIndex]}, {mImageAvailableSemaphores[mCurrentFrame]}, {mSubmitSemaphores[mCurrentFrame]}, mFrameFences[mCurrentFrame]); // 直接提交当前交换链图片对应的命令缓冲
                                                                                                                                                                                        // graphicQueue->WaitIdle(); // 等待 GPU 执行完当前提交的命令，确保渲染完成后再进行下一步操作。后续可以优化成使用信号量同步，而不是每帧都等待空闲。
        // 9。present
        result = swapchain->present(imageIndex, {mSubmitSemaphores[mCurrentFrame]}); // 提交当前交换链图片对应的信号量，确保显示之前渲染完成

        if (result == VK_SUBOPTIMAL_KHR)
        {
            // 交换链不再完全匹配窗口表面，但仍然可以使用。这可能发生在窗口被调整大小但未最小化时。你可以选择继续使用当前交换链，或者重新创建交换链以适应新的窗口大小。
            // 这里我们选择重新创建交换链，以确保最佳的呈现效果。
            CALL_VK(vkDeviceWaitIdle(device->GetHandle())); // 确保 GPU 不再使用交换链相关资源
            VkExtent2D orginExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            bool bSuc = swapchain->Recreate();
            VkExtent2D newExtent = {swapchain->GetWidth(), swapchain->GetHeight()};
            if (bSuc && (orginExtent.width != newExtent.width || orginExtent.height != newExtent.height))
            {
                mRenderTarget->SetExtent(newExtent); // 交换链尺寸改变了，调整渲染目标的尺寸以适应新的交换链尺寸
            }
        }

        mCurrentFrame = (mCurrentFrame + 1) % mSyncFrameCount;
    }
    void OnDestory() override
    {
        mGlobalUniformBuffer.reset();
        mInstanceBuffer.reset();
        mTexture0.reset();
        mTexture1.reset();
        mSampler.reset();
         mGlobalDescriptorSetPool.reset();
            mGlobalDescriptorSetLayout.reset();
      
      
      
        // 在这里进行资源清理等操作，比如释放加载的资源等
        mCubeMesh.reset();
        mPipeline.reset();
        mPipelineLayout.reset();
        mRenderTarget.reset();
        mRenderPass.reset();
        mCmdBuffers.clear();
        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        for (size_t i = 0; i < mSyncFrameCount; i++)
        {
            vkDeviceWaitIdle(device->GetHandle()); // 确保 GPU 不再使用这些同步对象
            VK_D(Semaphore, device->GetHandle(), mImageAvailableSemaphores[i]);
            VK_D(Semaphore, device->GetHandle(), mSubmitSemaphores[i]);
            VK_D(Fence, device->GetHandle(), mFrameFences[i]);
        }
    }
    void UpdateGlobalDescriptorSet()
    {
          ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();\
        VkDescriptorBufferInfo globalBufferInfo = {
            .buffer = mGlobalUniformBuffer->GetHandle(),
            .offset = 0,
            .range = sizeof(GlobalUbo),
        };
        VkDescriptorBufferInfo instanceBufferInfo = {
            .buffer = mInstanceBuffer->GetHandle(),
            .offset = 0,
            .range = sizeof(InstanceUbo),
        };
          VkDescriptorImageInfo textureImageInfo0= {
           // .sampler = mTexture0->GetSampler(),
            .sampler = mSampler->GetHandle(),
            .imageView = mTexture0->GetImageView()->GetHandle(),
            .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL

          };
            VkDescriptorImageInfo textureImageInfo1= {
           .sampler = mSampler->GetHandle(),
            //.sampler = mTexture1->GetSampler(),
            .imageView = mTexture1->GetImageView()->GetHandle(),
            .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
          };
        std::vector<VkWriteDescriptorSet> descriptorWrites = {

{


            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = mGlobalDescriptorSets[0],
            .dstBinding = 0,
            .dstArrayElement = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .pBufferInfo = &globalBufferInfo,
         },
         {
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = mGlobalDescriptorSets[0],
            .dstBinding = 1,
            .dstArrayElement = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .pBufferInfo = &instanceBufferInfo,
         },
         {
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = mGlobalDescriptorSets[0],
            .dstBinding = 2,
            .dstArrayElement = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .pImageInfo = &textureImageInfo0
         },
         {
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = mGlobalDescriptorSets[0],
            .dstBinding = 3,
            .dstArrayElement = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .pImageInfo = &textureImageInfo1,
}


        };
          
    vkUpdateDescriptorSets(device->GetHandle(), static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);
    };

private:
    std::shared_ptr<ve::AdVKRenderPass> mRenderPass;
    std::shared_ptr<ve::AdRenderTarget> mRenderTarget;
    std::shared_ptr<ve::AdVKPipelineLayout> mPipelineLayout;
    std::shared_ptr<ve::AdVKPipeline> mPipeline;
    std::vector<VkCommandBuffer> mCmdBuffers;
    std::shared_ptr<ve::AdMesh> mCubeMesh;

    const uint32_t mSyncFrameCount = 2;
    std::vector<VkSemaphore> mImageAvailableSemaphores;
    std::vector<VkSemaphore> mSubmitSemaphores;
    std::vector<VkFence> mFrameFences;
    uint32_t mCurrentFrame = 0;
    GlobalUbo mGlobalUbo;
    InstanceUbo mInstanceUbo;

    std::shared_ptr<ve::AdDescriptorSetLayout> mGlobalDescriptorSetLayout;
    std::shared_ptr<ve::AdDescriptorSetPool> mGlobalDescriptorSetPool;
    std::vector<VkDescriptorSet> mGlobalDescriptorSets;
    std::shared_ptr<ve::AdVKBuffer> mGlobalUniformBuffer;
    std::shared_ptr<ve::AdVKBuffer> mInstanceBuffer;
    std::shared_ptr<ve::AdTexture> mTexture0;
    std::shared_ptr<ve::AdTexture> mTexture1;


     std::shared_ptr<ve::AdSampler> mSampler;



};
ve::AdApplication *CreateApplicationEntryPoint()
{
    return new SandBoxApp(); // definr  app  entry
}