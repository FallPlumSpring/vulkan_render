// #ifndef ADUNITYMATERIALCOMPONENT_H
// #define ADUNITYMATERIALCOMPONENT_H

// #include "ECS/AdComponent.h"
// #include"ECS/Component/AdTransformComponent.h"

// namespace ve
// {
//     enum BaseMaterialColor{//它的作用就是让代码里用这两个名字表示不同类型，而不是直接写数字。
//         COLOR_TYPE_NORMAL,
//         COLOR_TYPE_TEXCOORD
//     };
//     class AdBaseMaterialComponent : public AdComponent
//     {
//     public:
//         AdBaseMaterialComponent() = default;
//         ~AdBaseMaterialComponent() = default;

//         BaseMaterialColor GetColorType() const { return mColorType; }
//         void SetColorType(BaseMaterialColor colorType) { mColorType = colorType; }

//     private:
//         void Update(float deltaTime);
//         BaseMaterialColor mColorType = COLOR_TYPE_NORMAL; // 基础颜色类型，决定了着色器中使用哪种方式计算基础颜色，比如使用固定颜色还是使用纹理坐标
//     };
// }

// #endif // ADUNITYMATERIALCOMPONENT_H
#ifndef ADBASERENDERCOMPONENT_H
#define ADBASERENDERCOMPONENT_H

#include "AdMaterialComponent.h"

namespace ve{
    enum BaseMaterialColor{
        COLOR_TYPE_NORMAL = 0,
        COLOR_TYPE_TEXCOORD = 1
    };

    struct AdBaseMaterial : public AdMaterial{
        BaseMaterialColor colorType;
    };

    struct AdBaseMaterialComponent : public AdMaterialComponent<AdBaseMaterial> {

    };
}

#endif