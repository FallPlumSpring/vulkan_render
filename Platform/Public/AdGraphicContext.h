#ifndef AD_GRAPHIC_CONTEXT_H
#define AD_GRAPHIC_CONTEXT_H

#include "AdEngine.h"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include"glm/gtx/quaternion.hpp"
#include"glm/gtc/type_ptr.hpp"
namespace ve{
    class AdWindow;
    class AdGraphicContext{
    public:
        AdGraphicContext(const AdGraphicContext&) = delete;
        AdGraphicContext &operator=(const AdGraphicContext&) = delete;
        virtual ~AdGraphicContext() = default;

        static std::unique_ptr<AdGraphicContext> Create(AdWindow *window);//创建上下文需要window
    protected:
        AdGraphicContext() = default;
    private:

    };
}

#endif
// 3. 图形上下文（AdGraphicContext & AdVKGraphicContext）渲染api，具体可以是vulkan，也可以是opengl等
// 定义了抽象图形上下文接口 AdGraphicContext
// 实现了 Vulkan 图形上下文 AdVKGraphicContext
// 目前仅创建 Vulkan 实例并列出可用的实例层（调试信息）