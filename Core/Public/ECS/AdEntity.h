#ifndef ADENTITY_H
#define ADENTITY_H

#include "AdNode.h"
#include"AdScene.h"
namespace ve
{
    class AdEntity : public AdNode
    {
    public:
        AdEntity(const entt::entity &entity, AdScene *scene) : mEntity(entity), mScene(scene) {};
        ~AdEntity() override;

          static bool IsValid(AdEntity *entity){
            return entity && entity->IsValid();
        }
 bool IsValid() const { return mScene && mScene->mRegistry.valid(mEntity); }
           template<typename T>
        static bool HasComponent(AdEntity *entity){//某个实体是否有组件
            return IsValid(entity) && entity->HasComponent<T>();
        }

        template<typename T, typename... Args>
        T &AddComponent(Args &&... args)
        {
            // 1.向实体所在的场景的注册表中添加组件，返回组件的引用
            T &component = mScene->mRegistry.emplace<T>(mEntity, std::forward<Args>(args)...);
            // 2.返回组件的引用，方便调用者使用
            component.SetOwner(this); // 设置组件的所属实体指针，方便组件访问实体数据
             
            return component;
        }
        template<typename T>
        bool HasComponent() const
        {
            // 1.检查实体所在的场景的注册表中是否有该类型的组件，返回布尔值
            return mScene->mRegistry.any_of<T>(mEntity);
        }
        template<typename ...T>
        bool HasAnyComponent() const
        {
            // 1.检查实体所在的场景的注册表中是否有任意一个类型的组件，返回布尔值
            return mScene->mRegistry.any_of<T...>(mEntity);
        }
        template<typename ...T>
        bool HasAllComponents() const
        {
            // 1.检查实体所在的场景的注册表中是否有所有指定类型的组件，返回布尔值
            return mScene->mRegistry.all_of<T...>(mEntity);
        }
        template<typename T>
        T &GetComponent() const
        {
            assert(HasComponent<T>() && "Entity does not have the specified component");

            // 1.从实体所在的场景的注册表中获取该类型的组件，返回组件的引用
            return mScene->mRegistry.get<T>(mEntity);
        }
        template<typename T>
        void RemoveComponent()
        {
            assert(HasComponent<T>() && "Entity does not have the specified component");

            // 1.从实体所在的场景的注册表中移除该类型的组件
            mScene->mRegistry.remove<T>(mEntity);
        }



        const entt::entity &GetEntity() const { return mEntity; }
    private:
        void Update(float deltaTime);
        entt::entity mEntity; // 使用entt库的entity类型，表示实体在ECS中的唯一标识符
        AdScene *mScene;      // 指向所属场景的指针，方便访问场景数据
    };
}

#endif // ADENTITY_H