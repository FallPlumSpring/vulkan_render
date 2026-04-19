#include "AdEntryPoint.h"

#include "render/AdRenderTarget.h"
#include "Graphic/AdVKRenderPass.h"

#include "Graphic/AdVKCommandBuffer.h"
#include "render/AdMesh.h"

#include "render/AdRender.h"
#include "ECS/System/AdBasicMaterialSystem.h"
#include "ECS/AdScene.h"
#include "ECS/AdEntity.h"
#include "ECS/Component/AdTransformComponent.h"
#include "ECS/Component/AdMeshComponent.h"
#include "ECS/Component/AdBasicMaterialComponent.h"

class SandBoxApp : public ve::AdApplication
{
protected:
    void OnConfiguration(ve::AppSettings *settings) override
    {
        settings->width = 1280;
        settings->height = 720;
        settings->title = "ECS";
    }
    void OnInit() override
    {

        //  1.render context
        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        // 在这里进行一些特定的初始化操作，比如加载资源、设置初始状态等

        // 2.render target+renderpass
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

        mRenderTarget->AddMaterialSystem<ve::AdBasicMaterialSystem>(); // 添加一个基本材质系统，后续可以添加更多系统来实现不同的渲染效果
        mRender = std::make_shared<ve::AdRender>();
        // 3.piprline

        // 4.command buffer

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
    }
    void OnUpdate(float deltaTime) override
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();
    }

    void OnSceneInit(ve::AdScene *scene) override // 创建场景回调
    {
        // 场景初始化，创建一个实体并添加组件
        {
            ve::AdEntity *entity = scene->CreateEntity("Cube 0");
            auto &materialComp = entity->AddComponent<ve::AdBasicMaterialComponent>();
            materialComp.SetColorType(ve::COLOR_TYPE_TEXCOORD);
            auto &meshComp = entity->AddComponent<ve::AdMeshComponent>();
            meshComp.SetMesh(mCubeMesh.get());
            auto &transComp = entity->GetComponent<ve::AdTransformComponent>();
            transComp.SetPosition({0.0f, 0.0f, 0.0f});
            transComp.SetRotation({17.0f, 30.0f, 0.0f});
            transComp.SetScale({1.0f, 1.0f, 1.0f});
        }
        {
            ve::AdEntity *entity = scene->CreateEntity("Cube 1");
            auto &materialComp = entity->AddComponent<ve::AdBasicMaterialComponent>();
            materialComp.SetColorType(ve::COLOR_TYPE_NORMAL);
            auto &meshComp = entity->AddComponent<ve::AdMeshComponent>();
            meshComp.SetMesh(mCubeMesh.get());
            auto &transComp = entity->GetComponent<ve::AdTransformComponent>();
            transComp.SetPosition({ -1.f, 0.f, 0.0f });
            transComp.SetRotation({17.0f, 30.0f, 0.0f});
            transComp.SetScale({ 0.5f, 0.5f, 0.5f });
        }
    }
    void OnSceneDestroy(ve::AdScene *scene) override
    {
        // 场景销毁，清理资源
        // scene->GetRegistry().clear();
    }

    void OnRender() override
    {

        ve::AdRenderContext *renderContext = ve::AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        ve::AdVKDevice *device = renderContext->GetDevice();
        ve::AdVKSwapchain *swapchain = renderContext->GetSwapChain();

        int32_t imageIndex;

        if (mRender->Begin(&imageIndex))
        {
            mRenderTarget->SetExtent({swapchain->GetWidth(), swapchain->GetHeight()});
        };
        // 在这里进行绘制操作，比如调用渲染器绘制场景等

        // 2.为每个交换链图片开始命令缓冲
        ve::AdVKCommandPool::BeginCommandBuffer(mCmdBuffers[imageIndex]); // 缓冲区数量对于交换链图片数量来说是足够的，直接用imageIndex索引就行了
        mRenderTarget->Begin(mCmdBuffers[imageIndex]);                    // 开始渲染目标，传入当前交换链图片的索引，以便正确绑定对应的帧缓冲

        mRenderTarget->RenderMaterialSystems(mCmdBuffers[imageIndex]); // 渲染所有材质系统，传入当前交换链图片的索引，以便正确绑定对应的帧缓冲
        mRenderTarget->End(mCmdBuffers[imageIndex]);                   // 结束渲染目标，传入当前交换链图片的索引，以便正确绑定对应的帧缓冲
        ve::AdVKCommandPool::EndCommandBuffer(mCmdBuffers[imageIndex]);
        if (mRender->End(imageIndex, {mCmdBuffers[imageIndex]}))
        {
            mRenderTarget->SetExtent({swapchain->GetWidth(), swapchain->GetHeight()});
        }

        // graphicQueue->WaitIdle(); // 等待 GPU 执行完当前提交的命令，确保渲染完成后再进行下一步操作。后续可以优化成使用信号量同步，而不是每帧都等待空闲。
    }
    void OnDestory() override
    {

        mCubeMesh.reset();

        mRenderTarget.reset();
        mRenderPass.reset();
        mCmdBuffers.clear();
        mRender.reset();
    }

private:
    std::shared_ptr<ve::AdVKRenderPass> mRenderPass;
    std::shared_ptr<ve::AdRenderTarget> mRenderTarget;

    std::vector<VkCommandBuffer> mCmdBuffers;
    std::shared_ptr<ve::AdMesh> mCubeMesh;

    std::shared_ptr<ve::AdRender> mRender;
};
ve::AdApplication *CreateApplicationEntryPoint()
{
    return new SandBoxApp(); // definr  app  entry
}