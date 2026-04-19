#ifndef AD_ENTRYPOINT_H
#define AD_ENTRYPOINT_H
#include "AdEngine.h"
#include "AdApplication.h"
extern ve::AdApplication *CreateApplicationEntryPoint(); // 声明一个工厂函数，返回一个AdApplication实例的指针。这个函数将在Sample模块中定义，用于创建具体的应用程序对象。

#if AD_ENGINE_PLATFORM_WIN32 ||AD_ENGINE_PLATFORM_LINUX ||AD_ENGINE_PLATFORM_MACOS
int main(int argc, char** argv)
{
    std::cout << "VE start..." << std::endl; // 输出日志，确认程序入口被调用
    ve::AdApplication *app=CreateApplicationEntryPoint(); // 调用工厂函数创建应用程序实例
    //启动application
    app->Start(argc,argv);
    //main loop
    app->MainLoop();
    //stop
    app->Stop();
    //destroy
    delete app;
    // ve::AdEntryPoint entryPoint;
    // entryPoint.Run(); // 运行引擎入口，进行全局初始化等工作

    // std::unique_ptr<ve::AdApplication> app(CreateApplicationEntryPoint()); // 调用工厂函数创建应用程序实例
    // if (app)
    // {
    //     // 这里可以调用app的成员函数来启动应用程序的主循环等
    //     // 例如：app->Run();
   // }
    return EXIT_SUCCESS;
}
#endif
#endif