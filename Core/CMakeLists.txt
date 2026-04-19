cmake_minimum_required(VERSION 3.22)

add_library(ve_core STATIC
    Private/AdApplication.cpp
   # Private/AdEntryPoint.cpp
    Private/render/AdRenderContext.cpp
    Private/render/AdRenderTarget.cpp
    Private/render/AdMesh.cpp
    Private/render/AdTexture.cpp
    Private/render/AdRender.cpp
    Private/ECS/AdUUID.cpp
    Private/ECS/AdNode.cpp
    Private/ECS/AdScene.cpp
    Private/ECS/AdEntity.cpp
    Private/render/AdMaterial.cpp


    Private/ECS/Component/AdLookAtCameraComponent.cpp
    Private/ECS/System/AdBaseMaterialSystem.cpp
    Private/render/AdSampler.cpp
    Private/ECS/System/AdUnlitMaterialSystem.cpp
     Private/ECS/System/AdMaterialSystem.cpp


)# 核心层的库
target_link_libraries(ve_core PUBLIC ve_platform)