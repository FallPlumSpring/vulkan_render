#ifndef AD_BASE_MATERIAL_SYSTEM_H
#define AD_BASE_MATERIAL_SYSTEM_H
#include "ECS/System/AdMaterialSystem.h"
#include "ECS/Component/AdTransformComponent.h"
#include "ECS/Component/Material/AdBaseMaterialComponent.h"
#include "AdGraphicContext.h"
#include"Graphic/AdVKPipeline.h"
//pipeline那一块，就是图形渲染管线，pushcontant
namespace ve
{

    struct PushConstants
{
    glm::mat4 model;
    glm::mat4 view;
    glm::mat4 projection;
    uint32_t colorType;
};
    class AdBaseMaterialSystem : public AdMaterialSystem
    {
    public:
    

    void OnInit(AdVKRenderPass* renderPass) override;
   void  OnRender(VkCommandBuffer ommandBuffer,AdRenderTarget* renderTarget) override;
   void OnDestroy() override;
   private:
     std::shared_ptr<ve::AdVKPipelineLayout> mPipelineLayout;
    std::shared_ptr<ve::AdVKPipeline> mPipeline;

    };
}

#endif // AD_BASE_MATERIAL_SYSTEM_H