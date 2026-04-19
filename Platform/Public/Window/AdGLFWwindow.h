#ifndef AD_GLFWWINDOW_H
#define AD_GLFWWINDOW_H

#include "AdWindow.h"
#include "GLFW/glfw3.h"
#include "Event/AdMouseEvent.h"

#include "AdGraphicContext.h"
namespace ve
{
    class AdGLFWwindow : public AdWindow
    { // 稍微具体化
    public:
        AdGLFWwindow() = delete;
        AdGLFWwindow(uint32_t width, uint32_t height, const char *title);
        ~AdGLFWwindow() override;

        bool ShouldClose() override;
        void PollEvents() override;
        void SwapBuffer() override;
        // GLFWwindow* GetGLFWwindow() const{
        //     return mGLFWwindow;
        // };
        void *GetImplWindow() const override
        {
            return mGLFWwindow;
        }

        void GetMousePosition(glm::vec2 &mousePos) const override;
        bool IsMouseButtonPressed(MouseButton button = MOUSE_BUTTON_LEFT) const override;
        bool IsMouseButtonReleased(MouseButton button = MOUSE_BUTTON_LEFT) const override;
        bool IsKeyPressed(Key key) const override;
        bool IsKeyReleased(Key key) const override;

    private:
        void SetupWindowCallbacks();

        GLFWwindow *mGLFWwindow;
    };
}

#endif