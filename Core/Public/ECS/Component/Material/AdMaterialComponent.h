#ifndef ADMATERIALCOMPONENT_H
#define ADMATERIALCOMPONENT_H

#include "render/AdMesh.h"
#include "render/AdMaterial.h"
#include "ECS/AdComponent.h"
//用于记录每种材质的组件，而不是材质
namespace ve{
    template<typename T>
    class AdMaterialComponent : public AdComponent{
    public:
        void AddMesh(AdMesh *mesh, T *material = nullptr){
            if(!mesh){
                return;
            }
            uint32_t meshIndex = mMeshList.size();
            mMeshList.push_back(mesh);

            if(mMeshMaterials.find(material) != mMeshMaterials.end()){
                mMeshMaterials[material].push_back(meshIndex);
            } else {
                mMeshMaterials.insert({ material, { meshIndex } });
            }
        }

        uint32_t GetMaterialCount() const {
            return mMeshMaterials.size();
        }

        const std::unordered_map<T*, std::vector<uint32_t>> &GetMeshMaterials() const {
            return mMeshMaterials;
        }

        AdMesh *GetMesh(uint32_t index) const {
            if(index < mMeshList.size()){
                return mMeshList[index];
            }
            return nullptr;
        }
    private:
        std::vector<AdMesh*> mMeshList;
        std::unordered_map<T*, std::vector<uint32_t>> mMeshMaterials;//T是材质类型的指针，vector里是使用这个材质的mesh在mMeshList里的索引
    };
}

#endif