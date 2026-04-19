#ifndef AD_VK_BUFFER_H
#define AD_VK_BUFFER_H

#include "AdVKDevice.h"

namespace ve {

class AdVKBuffer {
public:

        AdVKBuffer(AdVKDevice* device, VkBufferUsageFlags usage, size_t size, bool bHostVisible=false, void* data=nullptr);//FALSE:cpu+shader,TRUE CPU+GPU
    ~AdVKBuffer();

    static void CreateBufferInternal(AdVKDevice* device,VkMemoryPropertyFlags memProps,VkBufferUsageFlags usage, size_t size,VkBuffer* outBuffer,VkDeviceMemory* outMemory);
    VkBuffer GetHandle() const { return mHandle; }


    VkResult WriteData(const void* data);

private:
    static void CopyToBuffer(AdVKDevice* device,VkBuffer srcBuffer,VkBuffer dstBuffer,size_t size);
    void CreateBuffer(VkBufferUsageFlags usage, void* data);
    AdVKDevice* mDevice;
    VkBuffer mHandle;
    VkDeviceMemory mMemory;

    bool bHostVisible;

    size_t mSize;
};

} // namespace ve

#endif // AD_VK_BUFFER_H