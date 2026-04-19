#ifndef AD_WINDOW_H
#define AD_WINDOW_H

#include "AdEngine.h"
#include "Event/AdMouseEvent.h"
#include "AdGraphicContext.h"
namespace ve{
    class AdWindow{
    public:
        AdWindow(const AdWindow&) = delete;
        AdWindow &operator=(const AdWindow&) = delete;
        virtual ~AdWindow() = default;//析构，资源销毁

        static std::unique_ptr<AdWindow> Create(uint32_t width, uint32_t height, const char *title);

        virtual bool ShouldClose() = 0;//虚函数，具体在子类中实现
        virtual void PollEvents() = 0;
        virtual void SwapBuffer() = 0;
        virtual void GetMousePosition(glm::vec2 &mousePos)const=0;
        virtual bool IsMouseButtonPressed(MouseButton button=MOUSE_BUTTON_LEFT) const=0;
        virtual bool IsMouseButtonReleased(MouseButton button=MOUSE_BUTTON_LEFT) const=0;
        virtual bool IsKeyPressed(Key key) const=0;
        virtual bool IsKeyReleased(Key key) const=0;
        virtual void *GetImplWindow() const=0;
    protected:
        AdWindow() = default;//保留默认构造函数，允许子类调用，但禁止外部直接实例化 AdWindow 对象（因为它是一个抽象类，不能直接创建实例）。
    };
}

#endif
// 2. 窗口管理（AdWindow & AdGLFWwindow）
// 定义了抽象窗口接口 AdWindow，可以应用windows文件夹下的不同类型窗口
// 实现了基于 GLFW 的窗口类 AdGLFWwindow
// 支持窗口创建、事件轮询、缓冲区交换
// 窗口设置为 Vulkan 兼容（GLFW_NO_API），并居中显示