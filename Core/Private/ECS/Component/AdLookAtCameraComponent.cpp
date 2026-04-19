#include "ECS/Component/AdLookAtCameraComponent.h"
#include "ECS/Component/AdTransformComponent.h"

namespace ve{
    const glm::mat4 &AdLookAtCameraComponent::GetProjMat() {
        mProjMat = glm::perspective(glm::radians(mFov), mAspect, mNearPlane, mFarPlane);
        mProjMat[1][1] *= -1.f;
        return mProjMat;
    }

    const glm::mat4 &AdLookAtCameraComponent::GetViewMat() {//transComp就是相机，就是人眼
        AdEntity *owner = GetOwner();
        if(AdEntity::HasComponent<AdTransformComponent>(owner)){
            auto &transComp = owner->GetComponent<AdTransformComponent>();
            float yaw = transComp.GetRotation().x;
            float pitch = transComp.GetRotation().y;

            glm::vec3 direction;
            direction.x = cos(glm::radians(pitch)) * sin(glm::radians(yaw));
            direction.y = sin(glm::radians(pitch));
            direction.z = cos(glm::radians(pitch)) * cos(glm::radians(yaw));

            transComp.SetPosition(mTarget + direction * mRadius);//所以你转动鼠标时，你是在围绕着那个 Target 球形公转，这就导致改变的是相机自己的坐标。

            mViewMat = glm::lookAt(transComp.GetPosition(), mTarget, mWorldUp);
        }
        return mViewMat;
    }

    void AdLookAtCameraComponent::SetViewMat(const glm::mat4 &viewMat) {
        // TODO
    }
}