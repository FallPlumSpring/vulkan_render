#include <iostream>
#include "AdLog.h"
#include "AdWindow.h"
#include "AdGraphicContext.h"
#include "Graphic/AdVKGraphicContext.h"
#include "Graphic/AdVKDevice.h"
#include "Graphic/AdVKSwapchain.h"
#include "Graphic/AdVKRenderPass.h"
#include "Graphic/AdVKFrameBuffer.h"
#include "Graphic/AdVKImageView.h"
#include "Graphic/AdVKPipeline.h"
#include "AdFileUtil.h"
#include "Graphic/AdVKCommandBuffer.h"
#include "Graphic/AdVKImage.h"
#include "AdGeometryUtil.h"
#include "Graphic/AdVKBuffer.h"
struct  PushConstants{
    glm::mat4 model;
    glm::mat4 view;
    glm::mat4 projection;
    uint32_t colorType=0;
};
PushConstants pushConstants={
    .model=glm::mat4(1.0f),
    .view=glm::lookAt(glm::vec3(2.0f,2.0f,2.0f),glm::vec3(0.0f,0.0f,0.0f),glm::vec3(0.0f,1.0f,0.0f)),
    .projection=glm::perspective(glm::radians(45.0f),800.0f/600.0f,0.1f,10.0f)
};

int main()
{
    try
    {
        std::cout << "Hello vulkan engine." << std::endl;

        ve::AdLog::Init();
        LOG_I("Log system initialized");

        LOG_I("Creating window...");
        std::unique_ptr<ve::AdWindow> window = ve::AdWindow::Create(800, 600, "firstcube");
        if (!window)
        {
            LOG_E("Failed to create window");
            return EXIT_FAILURE;
        }
        LOG_I("Window created successfully");

        LOG_I("Entering main loop...");
        std::unique_ptr<ve::AdGraphicContext> graphicContext = ve::AdGraphicContext::Create(window.get());
        auto vkContext = dynamic_cast<ve::AdVKGraphicContext *>(graphicContext.get());
        std::shared_ptr<ve::AdVKDevice> device = std::make_shared<ve::AdVKDevice>(vkContext, 1, 1); // 请求1个图形队列和1个显示队列
        //.get() 不是你类里写的 get 成员函数，而是智能指针自己的函数。

        std::shared_ptr<ve::AdVKSwapchain> swapchain = std::make_shared<ve::AdVKSwapchain>(vkContext, device.get());
        swapchain->Recreate();


        std::vector<ve::Attachment> attachments = {
            {
                .format = device->GetSettings().surfaceFormat, // 默认使用设备设置(想要)中的交换链图像格式
                .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,          // 每次渲染开始前清空附件内容
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,        // 每次渲染结束后保留附件内容，以便呈现
                .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
                .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
              //  .samples = VK_SAMPLE_COUNT_1_BIT,
            },
            {
                .format = device->GetSettings().depthFormat, // 深度附件使用32位浮点格式
                .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
                .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
                .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
              //  .samples = VK_SAMPLE_COUNT_1_BIT,
            },
        };
        // std::vector<ve::RenderSubPass> subpasses = {
        //     {
        //         .inputAttachment = {-1, VK_IMAGE_LAYOUT_UNDEFINED}, // 不使用输入附件
        //         .colorAttachment = {0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL}, // 使用第0个附件作为颜色附件，渲染过程中使用适合颜色附件的布局
        //         .depthStencilAttachment = {1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL}, // 使用第1个附件作为深度模板附件
        //         .resolveAttachment = {-1, VK_IMAGE_LAYOUT_UNDEFINED} // 不使用多重采样解析附件
        //     }
        // };

                std::vector<ve::RenderSubPass> subpasses = {
            {
                // .inputAttachment = {-1, VK_IMAGE_LAYOUT_UNDEFINED}, // 不使用输入附件
                .colorAttachments= {0},        // 使用第0个附件作为颜色附件，渲染过程中使用适合颜色附件的布局
                .depthStencilAttachment = {1}, // 使用第1个附件作为深度模板附件

                .sampleCount = VK_SAMPLE_COUNT_1_BIT // 不使用多重采样
            }
        };
        std::shared_ptr<ve::AdVKRenderPass> renderPass = std::make_shared<ve::AdVKRenderPass>(device.get(), attachments, subpasses  );
        const auto &swapchainImages = swapchain->GetImages();
        // 每个image创建一个framebuffer
        std::vector<std::shared_ptr<ve::AdVKFramebuffer>> framebuffers;
        //std::vector<std::shared_ptr<ve::AdVKImage>> depthImages(swapchainImages.size());
        VkExtent3D depthImageExtent = {swapchain->GetWidth(), swapchain->GetHeight(), 1};
        for(int i=0;i<swapchainImages.size();i++){
            std::vector<std::shared_ptr<ve::AdVKImage>> i_depth_color_images={
                //        AdVKImage(AdVKDevice *device, VkImage image, VkFormat format, VkExtent3D extent, VkImageUsageFlags usage);
std::make_shared<ve::AdVKImage>(device.get(), swapchainImages[i], device->GetSettings().surfaceFormat, VkExtent3D{swapchain->GetWidth(), swapchain->GetHeight(), 1}, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT),//color
std::make_shared<ve::AdVKImage>(device.get(), VK_FORMAT_D32_SFLOAT, VkExtent3D{swapchain->GetWidth(), swapchain->GetHeight(), 1}, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)//depth


            };
        
                std::shared_ptr<ve::AdVKFramebuffer> framebuffer = std::make_shared<ve::AdVKFramebuffer>(device.get(), renderPass.get(), i_depth_color_images, swapchain->GetWidth(), swapchain->GetHeight());
            framebuffers.push_back(framebuffer);
        }
        framebuffers.reserve(swapchainImages.size());

        ve::ShaderLayout shaderLayout={

            .mPushConstantRanges={
                {
                    .stageFlags=VK_SHADER_STAGE_VERTEX_BIT,
                    .offset=0,
                    .size=sizeof(PushConstants)
                }
            },
            // .mDescriptorSetLayouts=
        };
        // 1.PIPELINE->SHADER,LAYOUT,PIPELINE,CONFIG
        //std::shared_ptr<ve::AdVKPipelineLayout> pipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device.get(), AD_RES_SHADER_DIR "00_hello_triangle.vert", AD_RES_SHADER_DIR "00_hello_triangle.frag");
        std::shared_ptr<ve::AdVKPipelineLayout> pipelineLayout = std::make_shared<ve::AdVKPipelineLayout>(device.get(), AD_RES_SHADER_DIR "01_hello_buffer.vert", AD_RES_SHADER_DIR "01_hello_buffer.frag",shaderLayout);
        std::shared_ptr<ve::AdVKPipeline> pipeline = std::make_shared<ve::AdVKPipeline>(device.get(), renderPass.get(), pipelineLayout.get());

        std::vector<VkVertexInputBindingDescription> vertexBindingDescriptions = {
//             vertexBindingDescriptions 说明“整条顶点记录”的布局
// binding = 0：这组描述对应顶点缓冲槽位 0。从0开始走
// stride = sizeof(Vertex)：每个顶点占多少字节。你的 Vertex 是 vec3 + vec2 + vec3，通常是 32 字节（12 + 8 + 12）。
// inputRate = VK_VERTEX_INPUT_RATE_VERTEX：每处理 1 个顶点，就向后走一个 stride。
// vertexAttributeDescriptions 说明“顶
            {
                .binding = 0,
                .stride = sizeof(ve::AdVertex),//步长
                .inputRate = VK_VERTEX_INPUT_RATE_VERTEX//.inputRate = VK_VERTEX_INPUT_RATE_VERTEX 的意思是：按“每个顶点”前进一次数据。也就是每处理一个顶点，就从该绑定里读取下一份顶点属性（position/normal/uv 等）。
            }
        };
        std::vector<VkVertexInputAttributeDescription> vertexAttributeDescriptions = {//决定顶点内部分布
            {
                .location = 0,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT, // position,vec3
                .offset = offsetof(ve::AdVertex, position)
            },
            {
                .location = 1,
                .binding = 0,
                .format = VK_FORMAT_R32G32_SFLOAT, // texCoord
                .offset = offsetof(ve::AdVertex, texcoord0)
            },
            {
                .location = 2,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT, // normal
                .offset = offsetof(ve::AdVertex, normal)
            },
        };
        pipeline
            ->SetVertexInputState(vertexBindingDescriptions, vertexAttributeDescriptions) // 后续根据需要设置顶点输入状态信息
            ->SetInputAssemblyState(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, VK_FALSE)   // 后续根据需要设置输入装配状态信息
                                                                                     // ->SetRasterizationState({}) // 后续根据需要设置光栅化状态信息
                                                                                     // ->SetMultisampleState(VK_SAMPLE_COUNT_1_BIT) // 后续根据需要设置多重采样状态信息
                                                                                     // ->SetDepthStencilState({}) // 后续根据需要设置深度模板状态信息
                                                                                     //   ->SetColorBlendAttachmentState(VK_FALSE, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ZERO, VK_BLEND_OP_ADD) // 后续根据需要设置颜色混合状态信息
            ->SetDynamicState({VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR}) // 动态，不写死
                    ->EnableAlphaBlending()                                                 // 后续根据需要启用颜色混合
                    ->EnableDepthTest() ;// 后续根据需要启用深度测试
        pipeline->Create();
        // 2.COMMAND BUFFER->DRAW CALL
        std::shared_ptr<ve::AdVKCommandPool> commandPool = std::make_shared<ve::AdVKCommandPool>(device.get(), vkContext->GetGraphicsQueueFamily().queueFamilyIndex);
        std::vector<VkCommandBuffer> cmdBuffers = commandPool->AllocateCommandBuffers(swapchainImages.size());


        ve::AdVKQueue* graphicQueue = device->GetFirstGraphicQueue();

    std::vector<VkClearValue> clearValues = {
        {
            .color = {{0.1f, 1.0f, 0.0f, 1.0f}} // 清屏颜色
        },
        {
            .depthStencil = {1.0f, 0} // 深度清为最远，模板清为0
        }
    };
    //1.AcquireImage的semaphore
//2.submit的waitSemaphore.SIGNAL Semaphore
//3.PRESENT的waitSemaphore
//3.  framefen'ce         // vkWaitForFences 等待fence触发才继续工作
const uint32_t syncFrameCount=2;
std::vector<VkSemaphore> imageAvailableSemaphores(syncFrameCount);
std::vector<VkSemaphore> submitSemaphores(syncFrameCount);
std::vector<VkFence> frameFences(syncFrameCount);
 VkSemaphoreCreateInfo semaphoreInfo = {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0
    };

    VkFenceCreateInfo fenceInfo = {
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .pNext = nullptr,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT // 创建时就设置为已触发状态，避免第一次等待时死锁
    };
for (size_t i = 0; i < syncFrameCount ; i++)
{
    
    CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &imageAvailableSemaphores[i]));
      CALL_VK(vkCreateSemaphore(device->GetHandle(), &semaphoreInfo, nullptr, &submitSemaphores[i]));
     CALL_VK(vkCreateFence(device->GetHandle(), &fenceInfo, nullptr, &frameFences[i]));
    
}

uint32_t currentFrame = 0; // 当前帧索引，用于循环使用同步对象
//几何体
std::vector<ve::AdVertex> vertices ;
std::vector<uint32_t> indices ;
ve::AdGeometryUtil::CreateCube(-0.5f,0.5f,-0.5f,0.5f,-0.5f,0.5f,vertices,indices);
std::shared_ptr<ve::AdVKBuffer> vertexBuffer = std::make_shared<ve::AdVKBuffer>(device.get(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT , vertices.size() * sizeof(ve::AdVertex), false, vertices.data());
std::shared_ptr<ve::AdVKBuffer> indexBuffer = std::make_shared<ve::AdVKBuffer>(device.get(), VK_BUFFER_USAGE_INDEX_BUFFER_BIT , indices.size() * sizeof(uint32_t), false, indices.data());






//设置动画
std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
        while (!window->ShouldClose())
        {
            window->PollEvents();

            //cpu-GPU同步，确保上一帧渲染完成才继续执行下一帧的渲染工作,cpu等待gpu，gpu完成后cpu继续工作+
            CALL_VK(vkWaitForFences(device->GetHandle(), 1, &frameFences[currentFrame], VK_TRUE, UINT64_MAX)); // 等待当前帧的fence触发，确保GPU完成前一帧的渲染工作
            CALL_VK(vkResetFences(device->GetHandle(), 1, &frameFences[currentFrame])) ; // 重置fence为未触发状态，为下一帧的同步做准备
            // 1.获取交换链图片
            int32_t imageIndex = -1;
            VkResult result = swapchain->AcquireImage(&imageIndex, imageAvailableSemaphores[currentFrame]);
     CALL_VK(result);

            std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
            float time = std::chrono::duration<float>(currentTime - startTime).count();
            pushConstants.model = glm::rotate(glm::mat4(1.0f), time * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));

            pushConstants.view = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            pushConstants.projection = glm::perspective(
                glm::radians(45.0f),
                static_cast<float>(swapchain->GetWidth()) / static_cast<float>(swapchain->GetHeight()),
                0.1f,
                10.0f);
            pushConstants.projection[1][1] *= -1.0f; // GLM 默认是 OpenGL 风格，Vulkan 需翻转 Y



            // 2.为每个交换链图片开始命令缓冲
            commandPool->BeginCommandBuffer(cmdBuffers[imageIndex]); // 缓冲区数量对于交换链图片数量来说是足够的，直接用imageIndex索引就行了
            // 3.开启渲染流程,同时绑定framebuffer
            renderPass->Begin(cmdBuffers[imageIndex], framebuffers[imageIndex].get(), clearValues); // renderArea和clearValue先用默认值，后续根据需要设置
            

// 概念	Framebuffer	Command Buffer。每个交换链图片对应一个framebyffer和commandbuffer
// 作用	存储要渲染到的图像（attachment）	存储要执行的命令





            // 4.绑定资源-》管线(绑定到commandbuffer)，几何体，贴图，descriptorest.....
            pipeline->Bind(cmdBuffers[imageIndex]);
            VkViewport viewport = {
                .x = 0.0f,
                .y = 0.0f,
                .width = static_cast<float>(swapchain->GetWidth()),
                .height = static_cast<float>(swapchain->GetHeight()),
                .minDepth = 0.0f,//深度范围，默认0.0到1.0
                .maxDepth = 1.0f
            };
            VkRect2D scissor = {
                .offset = {0, 0},
                .extent = {swapchain->GetWidth(), swapchain->GetHeight()}
            };  
            vkCmdSetViewport(cmdBuffers[imageIndex], 0, 1, &viewport);//firstViewport	0	从第 0 个 viewport 开始设置,viewportCount	1	设置 1 个 viewport
            vkCmdSetScissor(cmdBuffers[imageIndex], 0, 1, &scissor);//告诉 GPU 这一帧要用哪些 viewport。通常就是设置 1 个全屏 viewport



            vkCmdPushConstants(cmdBuffers[imageIndex], pipelineLayout->GetHandle(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(PushConstants), &pushConstants);//把常量数据直接推送到命令缓冲区，供顶点着色器使用。这里我们推送了一个包含模型、视图和投影矩阵的结构体。{
                

            //绑定顶点和索引缓冲
            VkBuffer vertexBuffers[] = {vertexBuffer->GetHandle()};
            vkCmdBindVertexBuffers(cmdBuffers[imageIndex], 0, 1, vertexBuffers, (VkDeviceSize[]){0});//为每一个cmdbuffer绑定一组顶点缓冲，binding=0，偏移为0
            vkCmdBindIndexBuffer(cmdBuffers[imageIndex], indexBuffer->GetHandle(), 0, VK_INDEX_TYPE_UINT32);//绑定索引缓冲，偏移为0，，索引类型为32位无符号整数





            // 5.draw
// 实例化渲染是一种优化技术，一次 draw call 可以渲染同一个几何体多次：

// instanceCount = 1（你现在的）
// → 三角形绘制 1 次

// instanceCount = 10
// → 三角形绘制 10 次，每次可以用 gl_InstanceIndex 在 shader 里做不同的变换
           // vkCmdDraw(cmdBuffers[imageIndex], 3, 1, 0, 0); // 绘制一个三角形，顶点数量为3，实例数量为1，顶点偏移为0，实例偏移为0
          vkCmdDrawIndexed(cmdBuffers[imageIndex], static_cast<uint32_t>(indices.size()), 1, 0, 0, 0); // 绘制一个立方体，索引数量为36，实例数量为1，索引偏移为0，顶点偏移为0，实例偏移为0
           // 6.结束渲染流程
            renderPass->End(cmdBuffers[imageIndex]);
            // 7.结束当前交换链命令缓冲
            commandPool->EndCommandBuffer(cmdBuffers[imageIndex]);

            // 8.提交命令缓冲到队列
            graphicQueue->Submit({cmdBuffers[imageIndex]},{imageAvailableSemaphores[currentFrame]},{submitSemaphores[currentFrame]},frameFences[currentFrame]); // 直接提交当前交换链图片对应的命令缓冲
           // graphicQueue->WaitIdle(); // 等待 GPU 执行完当前提交的命令，确保渲染完成后再进行下一步操作。后续可以优化成使用信号量同步，而不是每帧都等待空闲。
            // 9。present
            result=swapchain->present(imageIndex,{submitSemaphores[currentFrame]}); // 提交当前交换链图片对应的信号量，确保显示之前渲染完成


            window->SwapBuffer();

            //10.循环使用同步对象
            currentFrame = (currentFrame + 1) % syncFrameCount; // 
        }
        LOG_I("Main loop exited");



        // 10.清理同步对象
        for (size_t i = 0; i < syncFrameCount ; i++)
{
    vkDeviceWaitIdle(device->GetHandle()); // 确保 GPU 不再使用这些同步对象
    VK_D(Semaphore, device->GetHandle(), imageAvailableSemaphores[i]);
      VK_D(Semaphore, device->GetHandle(), submitSemaphores[i]);
     VK_D(Fence, device->GetHandle(), frameFences[i]);
    
}


        return EXIT_SUCCESS;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr << "Unknown exception" << std::endl;
        return EXIT_FAILURE;
    }
}
// 4. 示例应用（SandBox）
// 主函数 Main.cpp 演示了基本使用流程：
// 初始化日志系统
// 创建窗口（800x600，标题 "SandBox"）
// 创建图形上下文
// 进入主循环：轮询事件并交换缓冲区



//cpu和gpu信号同步：

// 1.信号量与栅栏

// 代码示例
// Semaphore 用法（GPU同步）：进入调用函数时，只有等待信号量被释放才执行，结束触发新的信号量
// // Acquire image → Submit render → Present 的流程中
// graphicQueue->Submit(
//     {cmdBuffers[imageIndex]},
//     {imageAvailableSemaphores[currentFrame]},  // 等待该信号量
//     {submitSemaphores[currentFrame]}           // 触发该信号量
// );

// Fence 用法（CPU等待GPU）：
// // CPU 等待当前帧 GPU 工作完成
// CALL_VK(vkWaitForFences(device->GetHandle(), 1, &frameFences[currentFrame], VK_TRUE, UINT64_MAX));
// // 重置为未触发状态，为下一帧做准备
// CALL_VK(vkResetFences(device->GetHandle(), 1, &frameFences[currentFrame]));

// submit的wait信号量
// 贴图读取和写入

//2.立方体
//2.1.glm引入
//2.2renderpass+1attachment以便于处理深度
//2.3framebuffer+深度image以便于处理深度
//2.4编写shader
//2.5创建pipeline：配置顶点输入状态，添加常量，开启深度测试
//2.6 准备几何体顶点数据：坐标，法线，uv
//2.7创建顶点数据缓冲（类似Vbo），上传数据
//2.8绘制
