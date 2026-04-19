#include "render/AdMesh.h"
#include "render/AdRenderContext.h"
#include "AdApplication.h"
namespace ve
{

    AdMesh::AdMesh(const std::vector<ve::AdVertex> &vertices, const std::vector<uint32_t> &indices)
    {
        if (vertices.empty())
        {
            LOG_W("Mesh created with empty vertex data");
            return;
        }
        mVertexCount = static_cast<uint32_t>(vertices.size());
        AdRenderContext *renderContext = AdApplication::GetAppContext()->renderContext; // 获取设备对象的指针，方便后续使用
        AdVKDevice *device = renderContext->GetDevice();
        AdVKSwapchain *swapchain = renderContext->GetSwapChain();
        mVertexBuffer = std::make_shared<ve::AdVKBuffer>(
            device,
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            vertices.size() * sizeof(ve::AdVertex),
            false,
            const_cast<void*>(static_cast<const void*>(vertices.data())));

        if (indices.empty())
        {

            LOG_W("Mesh created with empty vertex data");
            return;
        }
        mIndexCount = static_cast<uint32_t>(indices.size());
        mIndexBuffer = std::make_shared<ve::AdVKBuffer>(
            device,
            VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            indices.size() * sizeof(uint32_t),
            false,
            const_cast<void*>(static_cast<const void*>(indices.data())));
    }

    void AdMesh::Draw(VkCommandBuffer commandBuffer)
    {



           //绑定顶点和索引缓冲
            VkBuffer vertexBuffers[] = {mVertexBuffer->GetHandle()};
            VkDeviceSize offsets[] = {0};
            vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);//为每一个cmdbuffer绑定一组顶点缓冲，binding=0，偏移为0
            if(mIndexCount>0){




            
            vkCmdBindIndexBuffer(commandBuffer, mIndexBuffer->GetHandle(), 0, VK_INDEX_TYPE_UINT32);//绑定索引缓冲，偏移为0，，索引类型为32位无符号整数
   vkCmdDrawIndexed(commandBuffer, static_cast<uint32_t>(mIndexCount), 1, 0, 0, 0); // 绘制一个立方体，索引数量为36，实例数量为1，索引偏移为0，顶点偏移为0，实例偏移为0
            }
            else{
                vkCmdDraw(commandBuffer, mVertexCount, 1, 0, 0); // 绘制一个三角形，顶点数量为3，实例数量为1，顶点偏移为0，实例偏移为0
            }



            // 5.draw

       
           // 6.结束渲染流程
    }

    AdMesh::~AdMesh()
    {
    }
}
