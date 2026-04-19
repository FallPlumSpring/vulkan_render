#ifndef AD_APPLICATION_CONTEXT_H
#define AD_APPLICATION_CONTEXT_H
namespace ve
{

    class AdApplication;
    class AdScene;
    class AdRenderContext;
    struct AdAppContext
    {
        AdApplication *application;
        AdScene *scene;
        AdRenderContext *renderContext;

        /* data */
    };

    // class AdApplicationContext
    // {
    // private:
    //     /* data */
    // public:
    //     AdApplicationContext(/* args */);
    //     ~AdApplicationContext();
    // };

    // AdApplicationContext::AdApplicationContext(/* args */)
    // {
    // }

    // AdApplicationContext::~AdApplicationContext()
    // {
    // }

    // class AdApplicationContext
    // {
    // public:
    //     static AdApplicationContext &GetInstance()
    //     {
    //         static AdApplicationContext instance;
    //         return instance;
    //     }
    //     void SetApplication(AdApplication *app) { mApplication = app; }
    //     AdApplication *GetApplication() const { return mApplication; }

    // private:
    //     AdApplicationContext() = default;
    //     ~AdApplicationContext() = default;
    //     AdApplicationContext(const AdApplicationContext &) = delete;
    //     AdApplicationContext &operator=(const AdApplicationContext &) = delete;

    //     AdApplication *mApplication = nullptr;
    // };
}
#endif