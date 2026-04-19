#include "render/AdSampler.h"

#include "AdApplication.h"
#include "render/AdRenderContext.h"

namespace ve{
    AdSampler::AdSampler(VkFilter filter, VkSamplerAddressMode addressMode) : mFilter(filter), mAddressMode(addressMode) {
        ve::AdRenderContext *renderCxt = AdApplication::GetAppContext()->renderContext;
        ve::AdVKDevice *device = renderCxt->GetDevice();

        CALL_VK(device->CreateSimpleSampler(mFilter, mAddressMode, &mHandle));
    }

    AdSampler::~AdSampler() {
        ve::AdRenderContext *renderCxt = AdApplication::GetAppContext()->renderContext;
        ve::AdVKDevice *device = renderCxt->GetDevice();
        VK_D(Sampler, device->GetHandle(), mHandle);
    }
}