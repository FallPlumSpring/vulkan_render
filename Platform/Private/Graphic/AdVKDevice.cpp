#include "Graphic/AdVKDevice.h"
#include "AdLog.h"


namespace ve
{

    // 逻辑设备扩展和层的要求

    const DeviceFeature requestedExtension[] = {
        {VK_KHR_SWAPCHAIN_EXTENSION_NAME, true}, // 交换链扩展，必选，用于在窗口表面上创建交换链（Swapchain），管理图像的呈现和显示。

#ifdef AD_ENGINE_PLATFORM_WIN32
    //  {VK_KHR_WIN32_SURFACE_EXTENSION_NAME, true} // Windows平台的表面
#elif AD_ENGINE_PLATFORM_MACOS
        {"VK_KHR_portability_subset", true} // MacOS平台的表面
#elif AD_ENGINE_PLATFORM_LINUX
    //  {VK_KHR_XCB_SURFACE_EXTENSION_NAME, true} // Linux平台的表面
#endif
    };

    AdVKDevice::AdVKDevice(AdVKGraphicContext *graphicContext, uint32_t graphicQueueCount, uint32_t presentQueueCount, const AdVKSettings &settings) : mSettings(settings), mGraphicContext(graphicContext) // 所需要的队列数量
    {

        if (!graphicContext)
        {
            LOG_E("AdVKDevice constructor failed: graphicContext is null");
            return;
        }
        QueueFamilyInfo graphicsQueueFamily = graphicContext->GetGraphicsQueueFamily();
        QueueFamilyInfo presentQueueFamily = graphicContext->GetPresentQueueFamily();

        if (graphicQueueCount > graphicsQueueFamily.queueCount)
        {

            LOG_E("has{0},but request{1}", graphicsQueueFamily.queueCount, graphicQueueCount);
            return;
        }
        if (presentQueueCount > presentQueueFamily.queueCount)
        {

            LOG_E("has{0},but request{1}", presentQueueFamily.queueCount, presentQueueCount);
            return;
        }
        std::vector<float> graphicQueuePriorities(graphicQueueCount, 0.0f); // 为每一个队列分配优先级

        std::vector<float> presentQueuePriorities(presentQueueCount, 1.0f);
        bool bSameQueueFamilyIndex = graphicContext->IsSameGraphicPresentQueueFamily();
        uint32_t sameQueueCount = graphicQueueCount;
        if (bSameQueueFamilyIndex)
        {
            sameQueueCount += presentQueueCount;
            if (sameQueueCount > graphicsQueueFamily.queueCount)
            { // 不够
                sameQueueCount = graphicsQueueFamily.queueCount;
            }
            // 这行代码的意思是：把 presentQueuePriorities 这个数组里的所有元素，追加到 graphicQueuePriorities 的末尾。多了不用
            graphicQueuePriorities.insert(graphicQueuePriorities.end(), presentQueuePriorities.begin(), presentQueuePriorities.end());
        }

        //         typedef struct VkDeviceQueueCreateInfo {
        //     VkStructureType             sType;
        //     const void*                 pNext;
        //     VkDeviceQueueCreateFlags    flags;
        //     uint32_t                    queueFamilyIndex;
        //     uint32_t                    queueCount;
        //     const float*                pQueuePriorities;
        // } VkDeviceQueueCreateInfo;
        VkDeviceQueueCreateInfo queueCreateInfo[2] = {
            // 根据是否是同一个队列族来决定创建一个还是两个队列创建信息结构体,相同则是修正后的数量和优先级
            {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
             .pNext = NULL,
             .flags = 0,
             .queueFamilyIndex = static_cast<uint32_t>(graphicsQueueFamily.queueFamilyIndex),
             .queueCount = sameQueueCount, // 不同则是图形队队列，相同则max(图形+显示，最多队列)
             .pQueuePriorities = graphicQueuePriorities.data()},

        };
        if (!bSameQueueFamilyIndex)
        {
            queueCreateInfo[1] = {
                .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .pNext = NULL,
                .flags = 0,
                .queueFamilyIndex = static_cast<uint32_t>(presentQueueFamily.queueFamilyIndex),
                .queueCount = presentQueueCount,
                .pQueuePriorities = presentQueuePriorities.data()};
        }

        // 1.查询物理设备支持的扩展，判断是否满足要求
        uint32_t availableExtensionCount;
        CALL_VK(vkEnumerateDeviceExtensionProperties(graphicContext->GetPhysicalDevice(), nullptr, &availableExtensionCount, nullptr));
        VkExtensionProperties availableExtensions[availableExtensionCount];
        CALL_VK(vkEnumerateDeviceExtensionProperties(graphicContext->GetPhysicalDevice(), "", &availableExtensionCount, availableExtensions)); // 把扩展放入availableExtensions数组

        uint32_t enabledExtensionCount = 0;
        const char *enabledExtensions[ARRAY_SIZE(requestedExtension) + 1];
        if (!checkDeviceFeature("Device Extension", true, availableExtensionCount, availableExtensions,
                                ARRAY_SIZE(requestedExtension), requestedExtension, &enabledExtensionCount, enabledExtensions))
        {
            return; // 缺少必选扩展，无法继续创建实例
        }
        VkDeviceCreateInfo deviceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .queueCreateInfoCount = bSameQueueFamilyIndex ? 1 : 2, // 后续根据需要创建队列
            .pQueueCreateInfos = queueCreateInfo,
            .enabledLayerCount = 0, // 不再使用全局层，改为设备层
            .ppEnabledLayerNames = nullptr,
            .enabledExtensionCount = enabledExtensionCount, // 后续根据需要启用扩展
            .ppEnabledExtensionNames = enabledExtensionCount > 0 ? enabledExtensions : nullptr,

            .pEnabledFeatures = nullptr // 后续根据需要启用物理设备特性
        };
        CALL_VK(vkCreateDevice(graphicContext->GetPhysicalDevice(), &deviceCreateInfo, nullptr, &mHandle));
        LOG_T("{0}:Vulkan logical device{1} created successfully", __FUNCTION__, (void *)mHandle);
        for (int i = 0; i < graphicQueueCount; i++)
        {
            VkQueue queue;
            vkGetDeviceQueue(mHandle, graphicsQueueFamily.queueFamilyIndex, i, &queue);
            mGraphicQueues.push_back(std::make_shared<AdVKQueue>(graphicsQueueFamily.queueFamilyIndex, i, queue, false)); // 拿到队列后创建自己的·队列类
        }
        for (int i = 0; i < presentQueueCount; i++)
        {
            VkQueue queue;
            uint32_t queueIndex = bSameQueueFamilyIndex ? (graphicQueueCount + i) : i;
            if (bSameQueueFamilyIndex && queueIndex >= graphicsQueueFamily.queueCount)
            {
                break; // 如果是同一个队列族，且索引超过了图形队列的数量，说明没有多余的队列了
            }
            vkGetDeviceQueue(mHandle, presentQueueFamily.queueFamilyIndex, queueIndex, &queue);
            mPresentQueues.push_back(std::make_shared<AdVKQueue>(presentQueueFamily.queueFamilyIndex, queueIndex, queue, true)); // 拿到队列后创建自己的·队列类
        }
        // 创建管线缓存对象
        CreatePipelineCache();
        // 创建默认命令池，使用第一个图形队列的队列族索引
        CreateDefaultCommandPool();
    }
    int32_t AdVKDevice::GetMemoryTypeIndex(uint32_t typeBits, VkMemoryPropertyFlags properties) const
    {
        VkPhysicalDeviceMemoryProperties memoryProperties = mGraphicContext->GetPhysicalDeviceMemoryProperties();
        if (memoryProperties.memoryTypeCount == 0)
        {
            LOG_E("Physical device has no memory types");
            return -1;
        }
        for (int i = 0; i < memoryProperties.memoryTypeCount; i++)
        {
            // typeBits 是位掩码，某一位为 1 表示这个类型可选。
            // 检查第 i 个内存类型是否包含你要求的属性
            //(1 << i) 就是把数字 1 的二进制左移 i 位，得到“第 i 位为 1，其它位为 0”的掩码。
            if ((typeBits & (1 << i)) && (memoryProperties.memoryTypes[i].propertyFlags & properties) == properties)
            { // 如果typeBits的第i位是1，说明这个内存类型是可用的；如果这个内存类型的属性包含了我们需要的属性，那么就返回这个内存类型的索引
                return i;
            }
        }
        LOG_E("Failed to find suitable memory type for typeBits {0} and properties {1}", typeBits, properties);
        return 0;
    }
    VkCommandBuffer AdVKDevice::CreeateAndBeginOneDefaultCmdBuffer()
    {
        VkCommandBuffer commandBuffer = mDefaultCommandPool->AllocateCommandBuffer();
        mDefaultCommandPool->BeginCommandBuffer(commandBuffer);

        return commandBuffer;
    }
    void AdVKDevice::SubmitOneDefaultCmdBuffer(VkCommandBuffer commandBuffer)
    {
        mDefaultCommandPool->EndCommandBuffer(commandBuffer);
        AdVKQueue *queue = GetFirstGraphicQueue();
        queue->Submit({commandBuffer}, {}, {});
        queue->WaitIdle();
    }

    VkResult AdVKDevice::CreateSimpleSampler(VkFilter filter, VkSamplerAddressMode addressMode, VkSampler *outSampler) 
    {



        VkSamplerCreateInfo samplerInfo={



            .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .magFilter = filter,
            .minFilter = filter,
            .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR, // 线性过滤
            .addressModeU = addressMode,
            .addressModeV = addressMode,
            .addressModeW = addressMode,
            .mipLodBias = 0.0f,
            .anisotropyEnable = VK_FALSE,
            .maxAnisotropy =0.0f,
            .compareEnable = VK_FALSE,
            .compareOp = VK_COMPARE_OP_NEVER,
            .minLod = 0.0f,
            .maxLod = 1.0f, // 如果用户没有指定maxLod，就默认设置为1.0f
            .borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK, // 边界颜色，只有在地址模式为VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER时才有意义
            .unnormalizedCoordinates = VK_FALSE // 使用归一化坐标（[0,1]范围内），如果为VK_TRUE则使用非归一化坐标（[0, width)范围内）
        };

        return vkCreateSampler(mHandle, &samplerInfo, nullptr, outSampler);
    }
    void AdVKDevice::CreatePipelineCache()
    {

        VkPipelineCacheCreateInfo pipelineCacheInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO,
            .pNext = nullptr,
            // .flags = 0,
            // .initialDataSize = 0,
            // .pInitialData = nullptr
        };
        CALL_VK(vkCreatePipelineCache(mHandle, &pipelineCacheInfo, nullptr, &mPipelineCache));
    }
    void AdVKDevice::CreateDefaultCommandPool()
    {
        mDefaultCommandPool = std::make_shared<AdVKCommandPool>(this, mGraphicContext->GetGraphicsQueueFamily().queueFamilyIndex);
    }
    AdVKDevice::~AdVKDevice()
    {
        if (mHandle == VK_NULL_HANDLE)
        {
            return;
        }

        vkDeviceWaitIdle(mHandle); // 确保设备空闲后再销毁
        mDefaultCommandPool=nullptr;//先销毁命令池，后续如果需要销毁其他资源，也应该在销毁设备之前销毁
        VK_D(PipelineCache, mHandle, mPipelineCache);
        mPipelineCache = VK_NULL_HANDLE;

        vkDestroyDevice(mHandle, nullptr);
        LOG_T("{0}:Vulkan logical device{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
        mHandle = VK_NULL_HANDLE;
    }
}
