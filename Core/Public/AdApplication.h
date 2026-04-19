#ifndef AD_APPLICATION_H
#define AD_APPLICATION_H
#include "AdWindow.h"
#include "AdApplicationContext.h"
#include "render/AdRenderContext.h"
namespace ve
{
    struct AppSettings
    {
        uint32_t width = 800;
        uint32_t height = 600;
        const char *title = "Vulkan Renderer";
    };
    class AdApplication
    {
    public:
        void Start(int argc, char **argv);

        void Stop();
        void MainLoop();
        void Pause() { bPaused = true; }
        void Resume() { if(bPaused) { bPaused = false;} }//恢复运行
        uint64_t GetFrameIndex() const { return mFrameCount; }
        bool IsPaused() const { return bPaused; }
        static AdAppContext *GetAppContext() { return &mAppContext; }
         float GetStartTimeSecond() const { return std::chrono::duration<float>(std::chrono::steady_clock::now() - mStartTime).count(); }
    private:
        void ParseArgs(int argc, char **argv);
        bool LoadScene(const std::string &scenePath="");
        void UnloadScene();
        AppSettings mSettings;
    
        std::shared_ptr<AdRenderContext> mRenderContext;
        // std::chrono — C++ 标准库时间库命名空间

        //        steady_clock — 时钟类型，返回单调递增的时间（不受系统调时影响）

        bool bPaused = false;
         static AdAppContext mAppContext;
         std::shared_ptr<AdScene> mScene; // 当前场景的智能指针，管理场景对象的生命周期，并允许在应用程序中访问当前场景

    protected:
        virtual void OnConfiguration(AppSettings *settings);
        virtual void OnInit();
        virtual void OnUpdate(float deltaTime);
        virtual void OnRender();
        virtual void OnDestory();
        virtual void OnSceneInit(AdScene *scene);
        virtual void OnSceneDestroy(AdScene *scene);
            std::unique_ptr<AdWindow> mWindow;

        
                std::chrono::steady_clock::time_point mLastFrameTime;
        std::chrono::steady_clock::time_point mStartTime;
        uint32_t mFrameCount = 0;
    };
}

#endif
// 应用，需要用平台层