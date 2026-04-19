#ifndef AD_TRANSFORM_COMPONENT_H
#define AD_TRANSFORM_COMPONENT_H


#include"ECS/AdComponent.h"
#include"AdGraphicContext.h"
namespace ve
{
    class AdTransformComponent : public AdComponent
    {
    public:
        AdTransformComponent() = default;
        ~AdTransformComponent() = default;

        glm::mat4 GetTransform() const {

            glm::mat4 translationMat = glm::translate(glm::mat4(1.0f), mPosition);
            glm::mat4 rotationMat = glm::rotate(glm::mat4(1.0f), glm::radians(mRotation.x), glm::vec3(1.0f, 0.0f, 0.0f));//用欧拉角表示旋转
         rotationMat = glm::rotate(rotationMat, glm::radians(mRotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        rotationMat = glm::rotate(rotationMat, glm::radians(mRotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
            glm::mat4 scale = glm::scale(glm::mat4(1.0f), mScale);
            return translationMat * rotationMat * scale; // 注意旋转顺序
        }
        void SetPosition(const glm::vec3 &position) { mPosition = position; }
        void SetRotation(const glm::vec3 &rotation) { mRotation = rotation; }
        void SetScale(const glm::vec3 &scale) { mScale = scale; }
        const glm::vec3 &GetPosition() const { return mPosition; }
        const glm::vec3 &GetRotation() const { return mRotation; }
        const glm::vec3 &GetScale() const { return mScale; }
    private:
        void Update(float deltaTime);
        glm::vec3 mPosition = glm::vec3(0.0f); // 位置，表示物体在世界空间中的坐标
        glm::vec3 mRotation = glm::vec3(0.0f); // 旋转，通常以欧拉角（pitch/yaw/roll）或四元数表示，决定物体的朝向
        glm::vec3 mScale = glm::vec3(1.0f);    // 缩放，表示物体在各个轴向上的缩放比例，默认是 (1, 1, 1) 表示不缩放
    };
}  

#endif // AD_TRANSFORM_COMPONENT_H