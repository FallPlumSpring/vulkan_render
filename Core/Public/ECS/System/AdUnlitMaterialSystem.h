#ifndef ADUNLITMATERIALSYSTEM_H
#define ADUNLITMATERIALSYSTEM_H


#include "ECS/Component/Material/AdUnlitMaterialComponent.h"
#include "ECS/System/AdMaterialSystem.h"

//03shader，用descriprorset
namespace ve{
#define NUM_MATERIAL_BATCH              16
#define NUM_MATERIAL_BATCH_MAX          2048

    class AdVKPipelineLayout;
    class AdVKPipeline;
    class AdDescriptorSetLayout;
    class AdDescriptorSetPool;

    class AdUnlitMaterialSystem : public AdMaterialSystem{
    public:
       void OnInit(AdVKRenderPass *renderPass) override;
        void OnRender(VkCommandBuffer cmdBuffer, AdRenderTarget *renderTarget) override;
        void OnDestroy() override;
    private:
        void ReCreateMaterialDescPool(uint32_t materialCount);
        void UpdateFrameUboDescSet(AdRenderTarget *renderTarget);
        void UpdateMaterialParamsDescSet(VkDescriptorSet descSet, AdUnlitMaterial *material);
        void UpdateMaterialResourceDescSet(VkDescriptorSet descSet, AdUnlitMaterial *material);

        std::shared_ptr<AdDescriptorSetLayout> mFrameUboDescSetLayout;
        std::shared_ptr<AdDescriptorSetLayout> mMaterialParamDescSetLayout;
        std::shared_ptr<AdDescriptorSetLayout> mMaterialResourceDescSetLayout;

        std::shared_ptr<AdVKPipelineLayout> mPipelineLayout;
        std::shared_ptr<AdVKPipeline> mPipeline;

        std::shared_ptr<AdDescriptorSetPool> mDescriptorPool;//每帧都要更新的描述符池，包含了frame ubo
        std::shared_ptr<AdDescriptorSetPool> mMaterialDescriptorPool;//材质相关的

        VkDescriptorSet mFrameUboDescSet;
        std::shared_ptr<AdVKBuffer> mFrameUboBuffer;

        uint32_t mLastDescriptorSetCount = 0;//mMaterialDescriptorPool的数量用于扩容
        std::vector<VkDescriptorSet> mMaterialDescSets;
        std::vector<VkDescriptorSet> mMaterialResourceDescSets;
        std::vector<std::shared_ptr<AdVKBuffer>> mMaterialBuffers;
    };
}

#endif