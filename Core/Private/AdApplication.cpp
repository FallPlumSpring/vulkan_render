#include "AdApplication.h"
#include"ECS/AdEntity.h"
#include "AdLog.h"
namespace ve
{
    AdAppContext AdApplication::mAppContext{}; // 定义静态成员变量 mAppContext，类型为 AdAppContext

    void AdApplication::OnConfiguration(AppSettings *settings)
    {
        (void)settings;
    }

    void AdApplication::OnInit()
    {
    }

    void AdApplication::OnUpdate(float deltaTime)
    {
        (void)deltaTime;
    }

    void AdApplication::OnRender()
    {
    }

    void AdApplication::OnDestory()
    {
    }

    void AdApplication::OnSceneInit(AdScene *scene)
    {
        (void)scene;
    }

    void AdApplication::OnSceneDestroy(AdScene *scene)
    {
        (void)scene;
    }

    void AdApplication::Start(int argc, char **argv)
    {
        AdLog::Init(); // 初始化日志系统
        ParseArgs(argc, argv);
        OnConfiguration(&mSettings);                                                    // 配置子类
        mWindow = AdWindow::Create(mSettings.width, mSettings.height, mSettings.title); // 创建一个窗口，宽800高600，标题为"Vulkan Renderer"


        mAppContext.application = this; // 把当前应用程序对象的指针存储到全局上下文中，方便其他模块访问
        mAppContext.scene = nullptr;   // 场景指针初始化为nullptr，
        mRenderContext = std::make_unique<AdRenderContext>(mWindow.get());
        mAppContext.renderContext = mRenderContext.get();
        OnInit();    
        LoadScene();                                  // 调用子类的初始化函数，进行一些特定的初始化操作
        mStartTime = std::chrono::steady_clock::now(); // 记录应用程序开始时间
    }
    void AdApplication::Stop()

    {
            UnloadScene(); // 卸载当前场景，释放相关资源
        OnDestory(); // 调用子类的销毁函数，进行资源清理等操作
        mAppContext.renderContext = nullptr;
        mRenderContext.reset();
    }
    void AdApplication::MainLoop()
    {
        mLastFrameTime = std::chrono::steady_clock::now(); // 记录上一帧的时间点
        while (mWindow && !mWindow->ShouldClose())
        {

            mWindow->PollEvents();                                                                                     // 处理窗口事件，比如输入、关闭等
            float deltaTime = std::chrono::duration<float>(std::chrono::steady_clock::now() - mLastFrameTime).count(); // 计算两帧之间的时间差，单位为秒
            mLastFrameTime = std::chrono::steady_clock::now();                                                         // 更新上一帧的时间点
            mFrameCount++;                                                                                             // 帧计数器加1
            if (!bPaused)
                OnUpdate(deltaTime); // 调用子类的更新函数，进行游戏逻辑更新等操作
            OnRender();              // 调用子类的渲染函数，进行绘制操作
            mWindow->SwapBuffer();   // 交换前后缓冲区，显示渲染结果
        }
    }
   void AdApplication::ParseArgs(int argc, char **argv)
    {
        (void)argc;
        (void)argv;
    }
    bool AdApplication::LoadScene(const std::string &scenePath)//目前是加载空场景
    {
        if(mScene){
            UnloadScene();
        }
        mScene = std::make_shared<AdScene>();
        OnSceneInit(mScene.get());
        mAppContext.scene = mScene.get();

        return true;
    }
    void AdApplication::UnloadScene()
    {
        if(mScene){
            OnSceneDestroy(mScene.get());
            mScene.reset();
            mAppContext.scene = nullptr;
        }
    }
}
