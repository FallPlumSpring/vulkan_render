

#include "AdEntryPoint.h"

#include "render/AdRenderTarget.h"
#include "Graphic/AdVKRenderPass.h"

#include "Graphic/AdVKCommandBuffer.h"
#include "render/AdMesh.h"

#include "render/AdRender.h"
#include "ECS/System/AdBaseMaterialSystem.h"
#include "ECS/AdScene.h"
#include "ECS/AdEntity.h"
#include "ECS/Component/AdTransformComponent.h"
// #include "ECS/Component/AdMeshComponent.h"
#include "ECS/Component/Material/AdBaseMaterialComponent.h"
#include "ECS/Component/AdLookAtCameraComponent.h"
#include "AdEventTesting.h"
#include"render/AdMaterial.h"
#include <glm/gtc/random.hpp>
#include "ECS/System/AdUnlitMaterialSystem.h"
#include "render/AdRender.h"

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

        mRenderTarget->AddMaterialSystem<ve::AdBaseMaterialSystem>(); // 添加一个基本材质系统，后续可以添加更多系统来实现不同的渲染效果
       mRenderTarget->AddMaterialSystem<ve::AdUnlitMaterialSystem>(); // 添加一个基本材质系统，后续可以添加更多系统来实现不同的渲染效果
        mRender = std::make_shared<ve::AdRender>();
        // 3.piprline

        // 4.command buffer

        mCmdBuffers.resize(swapchain->GetImages().size());
        for (size_t i = 0; i < mCmdBuffers.size(); ++i)
        {
            mCmdBuffers[i] = device->GetDefaultCommandPool()->AllocateCommandBuffer();
        }

        // event
        mEventTesting = std::make_shared<ve::AdEventTesting>();
        mObserver = std::make_shared<ve::AdEventObserver>();
        mObserver->OnEvent<ve::AdMouseScrollEvent>([this](const ve::AdMouseScrollEvent &event)
                                                    {
            ve::AdEntity *camera = mRenderTarget->GetCamera();
            if(ve::AdEntity::HasComponent<ve::AdLookAtCameraComponent>(camera)){
                auto &cameraComp = camera->GetComponent<ve::AdLookAtCameraComponent>();
                float radius = cameraComp.GetRadius() + event.mYOffset * -0.3f;
                if(radius < 0.1f){
                    radius = 0.1f;
                }
                cameraComp.SetRadius(radius);
            } });

        // 5.mesh
        std::vector<ve::AdVertex> vertices;
        std::vector<uint32_t> indices;
        ve::AdGeometryUtil::CreateCube(-0.1f, 0.1f, -0.1f, 0.1f, -0.1f, 0.1f, vertices, indices);
        mCubeMesh = std::make_shared<ve::AdMesh>(vertices, indices);

        mDefaultSampler = std::make_shared<ve::AdSampler>(VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_REPEAT);
        ve::RGBAColor whiteColor = { 255, 255, 255, 255 };
        ve::RGBAColor blackColor = { 0, 0, 0, 0 };
        ve::RGBAColor multiColors[4] = {
            255, 255, 255, 255,
            192, 192, 192, 255,
            192, 192, 192, 255,
            255, 255, 255, 255
        };
        mWhiteTexture = std::make_shared<ve::AdTexture>(1, 1, &whiteColor);
        mBlackTexture = std::make_shared<ve::AdTexture>(1, 1, &blackColor);
        mMultiPixelTexture = std::make_shared<ve::AdTexture>(2, 2, multiColors);
        mFileTexture = std::make_shared<ve::AdTexture>(AD_RES_TEXTURE_DIR"R-C.jpeg");
    }
    void OnUpdate(float deltaTime) override
    {



            uint64_t frameIndex = GetFrameIndex();

        ve::AdTexture *textures[] = { mWhiteTexture.get(), mBlackTexture.get(), mMultiPixelTexture.get(), mFileTexture.get() };
        if(frameIndex % 2 == 0 && mUnlitMaterials.size() < mSmallCubes.size()){//每2个更新一下
            auto material = ve::AdMaterialFactory::GetInstance()->CreateMaterial<ve::AdUnlitMaterial>();
            material->SetBaseColor0(glm::linearRand(glm::vec3(0.f, 0.f, 0.f), glm::vec3(1.f, 1.f, 1.f)));
            material->SetBaseColor1(glm::linearRand(glm::vec3(0.f, 0.f, 0.f), glm::vec3(1.f, 1.f, 1.f)));
            material->SetTextureView(ve::UNLIT_MAT_BASE_COLOR_0, textures[glm::linearRand(0, (int)ARRAY_SIZE(textures) - 1)], mDefaultSampler.get());//随即纹理
            material->SetTextureView(ve::UNLIT_MAT_BASE_COLOR_1, textures[glm::linearRand(0, (int)ARRAY_SIZE(textures) - 1)], mDefaultSampler.get());
            material->UpdateTextureViewEnable(ve::UNLIT_MAT_BASE_COLOR_0, glm::linearRand(0, 1));
            material->UpdateTextureViewEnable(ve::UNLIT_MAT_BASE_COLOR_1, glm::linearRand(0, 1));
            material->SetMixValue(glm::linearRand(0.1f, 0.8f));

            uint32_t cubeIndex = mUnlitMaterials.size();
            if(!ve::AdEntity::HasComponent<ve::AdUnlitMaterialComponent>(mSmallCubes[cubeIndex])){
                mSmallCubes[cubeIndex]->AddComponent<ve::AdUnlitMaterialComponent>();
            }
            auto &materialComp = mSmallCubes[cubeIndex]->GetComponent<ve::AdUnlitMaterialComponent>();
            materialComp.AddMesh(mCubeMesh.get(), material);

            mUnlitMaterials.push_back(material);
            LOG_D("Unlit Material Count: {0}", mUnlitMaterials.size());
        }

        if(frameIndex % 20 == 0 && !mUnlitMaterials.empty()){
            mUnlitMaterials[0]->SetMixValue(glm::linearRand(0.f, 1.f));//每增加材质所以pool没扩容
            mUnlitMaterials[0]->SetTextureView(ve::UNLIT_MAT_BASE_COLOR_0, textures[glm::linearRand(0, (int)ARRAY_SIZE(textures) - 1)], mDefaultSampler.get());
        }




        // 1视角移动，鼠标左键按下开始移动视角，松开停止移动视角
        ve::AdEntity *camera = mRenderTarget->GetCamera();
        if (ve::AdEntity::HasComponent<ve::AdLookAtCameraComponent>(camera))
        {
            if (!mWindow->IsMouseButtonPressed(ve::MOUSE_BUTTON_LEFT))
            {
                bFirstMouseDrag = true;
                return;
            }

            glm::vec2 mousePos;
            mWindow->GetMousePosition(mousePos);
            glm::vec2 mousePosDelta = {mLastMousePos.x - mousePos.x, mousePos.y - mLastMousePos.y};
            mLastMousePos = mousePos;

            if (abs(mousePosDelta.x) > 0.1f || abs(mousePosDelta.y) > 0.1f)
            { // 鼠标移动太小不动

                if (bFirstMouseDrag)
                {
                    bFirstMouseDrag = false; // 第一次移动不旋转，避免突然跳动
                }
                else
                {
                    auto &transComp = camera->GetComponent<ve::AdTransformComponent>();
                    float yaw = transComp.GetRotation().x;
                    float pitch = transComp.GetRotation().y;

                    yaw += mousePosDelta.x * mMouseSensitivity;
                    pitch += mousePosDelta.y * mMouseSensitivity;

                    if (pitch > 89.f)
                    {
                        pitch = 89.f;
                    }
                    if (pitch < -89.f)
                    {
                        pitch = -89.f;
                    }
                    transComp.SetRotation({yaw, pitch, 0.0f});
                }
            }
        }
    }

    void OnSceneInit(ve::AdScene *scene) override // 创建场景回调
    {

        ve::AdEntity *camera = scene->CreateEntity("Editor Camera");
        camera->AddComponent<ve::AdLookAtCameraComponent>();
        mRenderTarget->SetCamera(camera);

        auto baseMaterial0 = ve::AdMaterialFactory::GetInstance()->CreateMaterial<ve::AdBaseMaterial>();
        auto baseMaterial1 = ve::AdMaterialFactory::GetInstance()->CreateMaterial<ve::AdBaseMaterial>();
        baseMaterial1->colorType = ve::COLOR_TYPE_TEXCOORD;

        // mUnlitMaterials.resize(1);
        // mUnlitMaterials[0] = ve::AdMaterialFactory::GetInstance()->CreateMaterial<ve::AdUnlitMaterial>();


    // // mUnlitMaterials[0]->SetBaseColor0(glm::linearRand(glm::vec3(0.f, 0.f, 0.f), glm::vec3(1.f, 1.f, 1.f)));
    // //         mUnlitMaterials[0]->SetBaseColor1(glm::linearRand(glm::vec3(0.f, 0.f, 0.f), glm::vec3(1.f, 1.f, 1.f)));
    //          mUnlitMaterials[0]->SetTextureView(ve::UNLIT_MAT_BASE_COLOR_0, mWhiteTexture.get(), mDefaultSampler.get());
    //        mUnlitMaterials[0]->SetTextureView(ve::UNLIT_MAT_BASE_COLOR_1, mMultiPixelTexture.get(), mDefaultSampler.get());
    //     mUnlitMaterials[0]->UpdateTextureViewEnable(ve::UNLIT_MAT_BASE_COLOR_0,true);
    //      mUnlitMaterials[0]->UpdateTextureViewEnable(ve::UNLIT_MAT_BASE_COLOR_1,true);
    //       mUnlitMaterials[0]->UpdateTextureViewUVScale(ve::UNLIT_MAT_BASE_COLOR_1,{2,1});
    //       mUnlitMaterials[0]->SetMixValue(1.0f);
        


  uint32_t index = 0;
        float x = -2.f;
        for (int i = 0; i < mSmallCubeSize.x; i++, x += 0.5f)
        {
            float y = -2.f;
            for (int j = 0; j < mSmallCubeSize.y; j++, y += 0.5f)
            {
                float z = -2.f;
                for (int k = 0; k < mSmallCubeSize.z; k++, z += 0.5f)
                {
                    // ve::AdEntity *entity = scene->CreateEntity("Cube 0");
                    // auto &materialComp = entity->AddComponent<ve::AdBasicMaterialComponent>();
                    // // materialComp.SetColorType(ve::COLOR_TYPE_NORMAL);
                    // // auto &meshComp = entity->AddComponent<ve::AdMeshComponent>();
                    // // meshComp.SetMesh(mCubeMesh.get());
                    // // auto &transComp = entity->GetComponent<ve::AdTransformComponent>();

                    // // transComp.SetPosition({x, y, z});
                    //  materialComp.AddMesh(mCubeMesh.get(), index == 0 ? baseMaterial0 : baseMaterial1);
                    // auto &transComp = cube->GetComponent<ade::AdTransformComponent>();
                    // transComp.position = { x, y, z };

                    // index = (index + 1) % 2;
                       ve::AdEntity *cube = scene->CreateEntity("Cube");
                    //auto &materialComp = cube->AddComponent<ve::AdBaseMaterialComponent>();
                    // auto &materialComp = cube->AddComponent<ve::AdUnlitMaterialComponent>();
                    //materialComp.AddMesh(mCubeMesh.get(), index == 0 ? baseMaterial0 : baseMaterial1);

                    // materialComp.AddMesh(mCubeMesh.get(), mUnlitMaterials[0]);
                    auto &transComp = cube->GetComponent<ve::AdTransformComponent>();
                    transComp.SetPosition({x, y, z});
  mSmallCubes.push_back(cube);
                    index = (index + 1) % 2;
                }
            }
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
 ve::AdRenderContext *renderCxt = ve::AdApplication::GetAppContext()->renderContext;
        ve::AdVKDevice *device = renderCxt->GetDevice();
        vkDeviceWaitIdle(device->GetHandle());
        mDefaultSampler.reset();
        mWhiteTexture.reset();
        mBlackTexture.reset();
        mMultiPixelTexture.reset();
        mFileTexture.reset();
        mCubeMesh.reset();
        mCmdBuffers.clear();
        mRenderTarget.reset();
        mRenderPass.reset();
        mRender.reset();
     
    }

private:
    std::shared_ptr<ve::AdVKRenderPass> mRenderPass;
    std::shared_ptr<ve::AdRenderTarget> mRenderTarget;
      std::shared_ptr<ve::AdRender> mRenderer;

 std::vector<ve::AdUnlitMaterial*> mUnlitMaterials;
    std::vector<VkCommandBuffer> mCmdBuffers;
    std::shared_ptr<ve::AdMesh> mCubeMesh;

    std::shared_ptr<ve::AdRender> mRender;
    std::shared_ptr<ve::AdEventTesting> mEventTesting;
    glm::ivec3 mSmallCubeSize{10, 10, 10}; // x, y, z
    std::vector<ve::AdEntity *> mSmallCubes;

    std::shared_ptr<ve::AdEventObserver> mObserver;

    bool bFirstMouseDrag = true;
    glm::vec2 mLastMousePos;
    float mMouseSensitivity = 0.25f;

      std::shared_ptr<ve::AdTexture> mWhiteTexture;
    std::shared_ptr<ve::AdTexture> mBlackTexture;
    std::shared_ptr<ve::AdTexture> mMultiPixelTexture;
    std::shared_ptr<ve::AdTexture> mFileTexture;
    std::shared_ptr<ve::AdSampler> mDefaultSampler;
};
ve::AdApplication *CreateApplicationEntryPoint()
{
    return new SandBoxApp(); // definr  app  entry
}
