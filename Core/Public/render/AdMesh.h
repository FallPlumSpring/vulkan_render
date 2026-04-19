#ifndef ADMESH_H
#define ADMESH_H
#include"Graphic/AdVKBuffer.h"
#include"AdGeometryUtil.h"

namespace ve
{
class AdMesh
{
public:
    AdMesh(const std::vector<AdVertex>& vertices, const std::vector<uint32_t>& indices = {});
    void Draw(VkCommandBuffer commandBuffer);
    ~AdMesh();

private:

    uint32_t mVertexCount;

    uint32_t mIndexCount;
    std::shared_ptr<AdVKBuffer> mVertexBuffer;
    std::shared_ptr<AdVKBuffer> mIndexBuffer;
};
}

#endif // ADMESH_H