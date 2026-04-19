#include "render/AdMaterial.h"

namespace ve    {
    AdMaterialFactory AdMaterialFactory::s_MaterialFactory{};

    bool AdMaterial::HasTexture(uint32_t id) const {
        if(mTextures.find(id) != mTextures.end()){
            return true;
        }
        return false;
    }

    const TextureView *AdMaterial::GetTextureView(uint32_t id) const {
        if(HasTexture(id)){
            return &mTextures.at(id);//at() 是 C++ 所有的 map 和 unordered_map 提供的一个专门用来 “安全读取元素”的函数。

//它和大家常用的中括号 mTextures[id] 作用类
        }
        return nullptr;
    }

    void AdMaterial::SetTextureView(uint32_t id, AdTexture *texture, AdSampler *sampler) {
        if(HasTexture(id)){
            mTextures[id].texture = texture;
            mTextures[id].sampler = sampler;
        } else {
            mTextures[id] = { texture, sampler };//利用 { texture, sampler } 这是 C++ 的列表初始化操作法，它会新建一个 TextureView，把你传进来的这两个指针填进去
        }
        bShouldFlushResource = true;
    }

    void AdMaterial::UpdateTextureViewEnable(uint32_t id, bool enable) {
        if(HasTexture(id)){
            mTextures[id].bEnable = enable;
            bShouldFlushParams = true;//标志修改材质参数了
        }
    }

    void AdMaterial::UpdateTextureViewUVTranslation(uint32_t id, const glm::vec2 &uvTranslation) {
        if(HasTexture(id)){
            mTextures[id].uvTranslation = uvTranslation;
            bShouldFlushParams = true;
        }
    }

    void AdMaterial::UpdateTextureViewUVRotation(uint32_t id, float uvRotation) {
        if(HasTexture(id)){
            mTextures[id].uvRotation = uvRotation;
            bShouldFlushParams = true;
        }
    }

    void AdMaterial::UpdateTextureViewUVScale(uint32_t id, const glm::vec2 &uvScale) {
        if(HasTexture(id)){
            mTextures[id].uvScale = uvScale;
            bShouldFlushParams = true;
        }
    }
}