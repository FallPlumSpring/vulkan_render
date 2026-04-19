#include "AdWindow.h"
#include "Window/AdGLFWwindow.h"

namespace ve{
    std::unique_ptr<AdWindow> AdWindow::Create(uint32_t width, uint32_t height, const char *title) {
#ifdef AD_ENGINE_PLATFORM_WIN32
        return std::make_unique<AdGLFWwindow>(width, height, title);//创建一个 AdGLFWwindow 类的实例，并将其封装为 std::unique_ptr 智能指针后返回,std::make_unique：创建 unique_ptr 的安全、高效工具函数（C++14 新增），替代手动 new + unique_ptr。
#elif AD_ENGINE_PLATFORM_MACOS
        return std::make_unique<AdGLFWwindow>(width, height, title);
#elif AD_ENGINE_PLATFORM_LINUX
        return std::make_unique<AdGLFWwindow>(width, height, title);
#endif
        return nullptr;
    }
}