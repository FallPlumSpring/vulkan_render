#ifndef ADUNLITMATERIALCOMPONENT_H
#define ADUNLITMATERIALCOMPONENT_H

#include "AdMaterialComponent.h"
//定义材质加组件
//没有光照的材质组件，只有基础颜色和纹理参数，没有法线、金属度、粗糙度等参数，适合一些简单的物体或者UI元素使用
namespace ve{
    enum UnlitMaterialTexture{
        UNLIT_MAT_BASE_COLOR_0,
        UNLIT_MAT_BASE_COLOR_1
    };

    struct FrameUbo{
        glm::mat4  projMat{ 1.f };
        glm::mat4  viewMat{ 1.f };
        alignas(8) glm::ivec2 resolution;
        alignas(4) uint32_t frameId;
        alignas(4) float time;
    };

    struct UnlitMaterialUbo{
        alignas(16) glm::vec3 baseColor0;
        alignas(16) glm::vec3 baseColor1;
        alignas(4) float mixValue;
        alignas(16) TextureParam textureParam0;
        alignas(16) TextureParam textureParam1;
    };

    class AdUnlitMaterial : public AdMaterial{
    public:
        const UnlitMaterialUbo &GetParams() const { return mParams; }
        const glm::vec3 &GetBaseColor0() const { return mParams.baseColor0; }
        const glm::vec3 &GetBaseColor1() const { return mParams.baseColor1; }
        float GetMixValue() const { return mParams.mixValue; }

        void SetBaseColor0(const glm::vec3 &color) {
            mParams.baseColor0 = color;
            bShouldFlushParams = true;
        }

        void SetBaseColor1(const glm::vec3 &color) {
            mParams.baseColor1 = color;
            bShouldFlushParams = true;
        }

        void SetMixValue(float mixValue) {
            mParams.mixValue = mixValue;
            bShouldFlushParams = true;
        }
    private:
        UnlitMaterialUbo mParams{};
    };

    class AdUnlitMaterialComponent : public AdMaterialComponent<AdUnlitMaterial>{

    };
}

#endif