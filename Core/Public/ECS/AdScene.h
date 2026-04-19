#ifndef ADSCENE_H
#define ADSCENE_H

#include <memory>
#include <string>
#include <unordered_map>

#include "AdUUID.h"
#include"entt/entity/registry.hpp"
// #include"AdEntity.h"
namespace ve
{
    class AdNode;
    class AdEntity;

    class AdScene
    {
    public:
        AdScene();
        ~AdScene();
        entt::registry &GetRegistry() { return mRegistry; }
        AdEntity *GetEntity(entt::entity entity);
        AdNode*GetRootNode() const{return mRootNode.get();}
       

        AdEntity* CreateEntity(const std::string &name = "");
        AdEntity* CreateEntityWithUUID(const AdUUID &id, const std::string &name = "");
        void DestroyEntity(const AdEntity *entity);
        void DestroyAllEntity();
        

    private:
        void Update(float deltaTime);
        std::string mSceneName;
        entt::registry mRegistry; // 使用entt库的registry类型，管理场景中的实体和组件
        std::unordered_map< entt::entity,std::shared_ptr<AdEntity>> mEntities;//使用entt库的entity作为键，AdEntity的智能指针作为值，存储场景中的实体对象
   
   
    std::shared_ptr<AdNode> mRootNode; // 场景的根节点，所有实体都应该是根节点的子节点，方便场景层次结构的管理和遍历
    friend class AdEntity; // 声明AdEntity为AdScene的友元类，允许AdEntity访问AdScene的私有成员函数和变量，以便在实体内部实现对场景的操作，比如添加子节点、获取父节点等
    };

}

#endif // ADSCENE_H