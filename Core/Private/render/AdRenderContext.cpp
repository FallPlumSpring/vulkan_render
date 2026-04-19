#include "render/AdRenderContext.h"
namespace ve{

ve::AdRenderContext::AdRenderContext(AdWindow *window)
{

   mGraphicContext = ve::AdGraphicContext::Create(window);
   ve::AdVKGraphicContext* vkGraphicContext = dynamic_cast<ve::AdVKGraphicContext*>(mGraphicContext.get());
  mDevice = std::make_shared<ve::AdVKDevice>(vkGraphicContext, 1, 1);
  mSwapchain = std::make_shared<ve::AdVKSwapchain>(vkGraphicContext, mDevice.get());

}

AdRenderContext::~AdRenderContext()
{
}
}

