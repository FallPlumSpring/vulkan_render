#include "ECS/AdScene.h"

#include"ECS/AdEntity.h"
#include "ECS/Component/AdTransformComponent.h"


namespace ve
{
AdScene::AdScene() {
mRootNode = std::make_shared<AdNode>();
}

AdScene::~AdScene() {
mRootNode.reset();
DestroyAllEntity();
mEntities.clear();
}

AdEntity *AdScene::GetEntity(entt::entity entity)
{
    if (mEntities.find(entity) != mEntities.end())
    {
        return mEntities[entity].get();
    }
    return nullptr;
}


AdEntity *AdScene::CreateEntity(const std::string &name)
{
    return CreateEntityWithUUID(AdUUID(), name);
}

AdEntity *AdScene::CreateEntityWithUUID(const AdUUID &id, const std::string &name)
{
    auto enttEntity = mRegistry.create();
    mEntities.insert({enttEntity,std::make_shared<AdEntity>(enttEntity, this)});
    mEntities[enttEntity]->SetParent(mRootNode.get());
     mEntities[enttEntity]->SetId(id);
    mEntities[enttEntity]->SetName(name.empty() ? "Entity" : name);
    mEntities[enttEntity]->AddComponent<AdTransformComponent>();
     

    return mEntities[enttEntity].get();
}

void AdScene::DestroyEntity(const AdEntity *entity)
{if(entity&&entity->IsValid())
    {
        mRegistry.destroy(entity->GetEntity());
    }
     auto it = mEntities.find(entity->GetEntity());
        if(it != mEntities.end()){
            AdNode *parent = it->second->GetParent();//second 是值（value）
            if(parent){
                parent->RemoveChild(it->second.get());
            }
            mEntities.erase(it);
        }
}

void AdScene::DestroyAllEntity()
{
    mRegistry.clear();
    mEntities.clear();
}

}
