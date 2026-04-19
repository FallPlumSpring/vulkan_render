#include "AdGraphicContext.h"
#include "Graphic/AdVKGraphicContext.h"

namespace ve{
    std::unique_ptr<AdGraphicContext> AdGraphicContext::Create(AdWindow *window) {
#ifdef AD_ENGINE_GRAPHIC_API_VULKAN//如果定义了使用Vulkan作为图形API，则创建AdVKGraphicContext实例
        return std::make_unique<AdVKGraphicContext>(window);
#endif
        return nullptr;
    }
}