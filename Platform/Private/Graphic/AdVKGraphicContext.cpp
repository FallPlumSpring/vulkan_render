#include "Graphic/AdVKGraphicContext.h"
#include "Window/AdGLFWwindow.h"
#include "AdLog.h"
#include <unordered_set>
#include <vulkan/vulkan.h>
// enumerate不用传主人
// get...需要传主人
namespace ve
{
    //实例扩展和层的要求
    const DeviceFeature requestedLayers[] = {
        {"VK_LAYER_KHRONOS_validation", true}, // 验证层，调试阶段必选
        //{"ABC",true},
        {"EDF", false}};
    const DeviceFeature requestedExtension[] = {
        {VK_KHR_SURFACE_EXTENSION_NAME, true}, // 窗口系统扩展，必选，用于创建窗口表面（Surface），让 Vulkan 能渲染到窗口。
        {VK_EXT_DEBUG_REPORT_EXTENSION_NAME, true},
#ifdef AD_ENGINE_PLATFORM_WIN32
        {VK_KHR_WIN32_SURFACE_EXTENSION_NAME, true} // Windows平台的表面
#elif AD_ENGINE_PLATFORM_MACOS
        {VK_MVK_MACOS_SURFACE_EXTENSION_NAME, true} // MacOS平台的表面
#elif AD_ENGINE_PLATFORM_LINUX
        {VK_KHR_XCB_SURFACE_EXTENSION_NAME, true} // Linux平台的表面
#endif
    };
    AdVKGraphicContext::AdVKGraphicContext(AdWindow *window)
    {
        CreateInstance();
        CreateSurface(window);
        SelectPhyDev();
    }

    AdVKGraphicContext::~AdVKGraphicContext()
    {
        vkDestroySurfaceKHR(mInstance, mSurface, nullptr);
        vkDestroyInstance(mInstance, nullptr);
    }
    static VkBool32 debugReportCallback(
        VkDebugReportFlagsEXT flags, // 位掩码，表示消息的类型（错误、警告等）
        VkDebugReportObjectTypeEXT objectType,
        uint64_t object,
        size_t location,
        int32_t messageCode,
        const char *pLayerPrefix,
        const char *pMessage,
        void *pUserData)
    {

        if (flags & VK_DEBUG_REPORT_ERROR_BIT_EXT)
        {
            LOG_E("Vulkan Validation Error: {0} - {1}", pLayerPrefix, pMessage);
        }
        else if (flags & VK_DEBUG_REPORT_WARNING_BIT_EXT || VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT)
        {
            LOG_W("Vulkan Validation Warning: {0} - {1}", pLayerPrefix, pMessage);
        }
        return VK_TRUE; // 返回false表示不阻止 Vulkan 的进一步处理（比如不阻止错误的发生）
    }
    void AdVKGraphicContext::CreateInstance()
    {
        // 1.构建layers
        uint32_t availableLayerCount;
        CALL_VK(vkEnumerateInstanceLayerProperties(&availableLayerCount, nullptr));
        VkLayerProperties availableLayers[availableLayerCount];
        CALL_VK(vkEnumerateInstanceLayerProperties(&availableLayerCount, availableLayers)); // 把层放入availableLayers数组

        uint32_t enabledLayerCount = 0;
        const char *enabledLayers[ARRAY_SIZE(requestedLayers) + 1];
        if (bShouldVaildate)
        {
            if (!checkDeviceFeature("Instance Layer", false, availableLayerCount, availableLayers,
                                    ARRAY_SIZE(requestedLayers), requestedLayers, &enabledLayerCount, enabledLayers))
            {
                return; // 缺少必选层，无法继续创建实例
            }
        }
        // 2.构建extension
        uint32_t availableExtensionCount;
        CALL_VK(vkEnumerateInstanceExtensionProperties("", &availableExtensionCount, nullptr));
        VkExtensionProperties availableExtensions[availableExtensionCount];
        CALL_VK(vkEnumerateInstanceExtensionProperties("", &availableExtensionCount, availableExtensions)); // 把扩展放入availableExtensions数组

        // glfw本身也有依赖的扩展
        uint32_t glfwRequiredInstanceExtensionsCount = 0;
        const char **glfwRequiredInstanceExtensions = glfwGetRequiredInstanceExtensions(&glfwRequiredInstanceExtensionsCount);
        std::unordered_set<const char *> allRequiredExtensionsSet; // 用于使用名字进行查找
        std::vector<DeviceFeature> allRequiredExtensions;
        for (const auto &item : requestedExtension)
        {
            if (allRequiredExtensionsSet.find(item.featureName) == allRequiredExtensionsSet.end())
            {
                allRequiredExtensions.push_back(item);
                allRequiredExtensionsSet.insert(item.featureName);
            }
        }
        for (int i = 0; i < glfwRequiredInstanceExtensionsCount; i++)
        {
            const char *item = glfwRequiredInstanceExtensions[i];
            if (allRequiredExtensionsSet.find(item) == allRequiredExtensionsSet.end())
            {
                allRequiredExtensions.push_back({item, true});
                allRequiredExtensionsSet.insert(item);
            }
        }
        uint32_t enabledExtensionCount = 0;
        const char *enabledExtensions[ARRAY_SIZE(requestedExtension) + 1];
        if (!checkDeviceFeature("Instance Extension", true, availableExtensionCount, availableExtensions,
                                allRequiredExtensions.size(), allRequiredExtensions.data(), &enabledExtensionCount, enabledExtensions))
        {
            return; // 缺少必选扩展，无法继续创建实例
        }
        // 3.创建实例
        VkApplicationInfo applicationInfo = {
            .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .pNext = NULL,
            .pApplicationName = "vulkan engine",
            .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
            .pEngineName = "vulkan engine",
            .engineVersion = VK_MAKE_VERSION(1, 0, 0),
            .apiVersion = VK_API_VERSION_1_3};
        // typedef enum VkDebugReportFlagBitsEXT {
        //     VK_DEBUG_REPORT_INFORMATION_BIT_EXT = 0x00000001,
        //     VK_DEBUG_REPORT_WARNING_BIT_EXT = 0x00000002,
        //     VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT = 0x00000004,
        //     VK_DEBUG_REPORT_ERROR_BIT_EXT = 0x00000008,
        //     VK_DEBUG_REPORT_DEBUG_BIT_EXT = 0x00000010,
        //     VK_DEBUG_REPORT_FLAG_BITS_MAX_ENUM_EXT = 0x7FFFFFFF
        // } VkDebugReportFlagBitsEXT;

        VkDebugReportCallbackCreateInfoEXT debugReportCallBackCreateInfoEXT = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_REPORT_CALLBACK_CREATE_INFO_EXT,
            .pNext = nullptr,
            .flags = VK_DEBUG_REPORT_WARNING_BIT_EXT | VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT | VK_DEBUG_REPORT_ERROR_BIT_EXT, // 位或运算 → 把多个开关 合并成一个
            .pfnCallback = debugReportCallback};
        VkInstanceCreateInfo instanceInfo = {
            .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pNext = bShouldVaildate ? &debugReportCallBackCreateInfoEXT : nullptr,

            .flags = 0,
            .pApplicationInfo = &applicationInfo,
            .enabledLayerCount = enabledLayerCount,
            .ppEnabledLayerNames = enabledLayerCount > 0 ? enabledLayers : nullptr,
            .enabledExtensionCount = enabledExtensionCount,
            .ppEnabledExtensionNames = enabledExtensionCount > 0 ? enabledExtensions : nullptr,

        };
        CALL_VK(vkCreateInstance(&instanceInfo, nullptr, &mInstance));
        LOG_T("{0}:Vulkan instance{1} created successfully", __FUNCTION__, (void *)mInstance);
        // uint32_t availableLayerCount;
        // vkEnumerateInstanceLayerProperties(&availableLayerCount, nullptr);
        // VkLayerProperties availableLayers[availableLayerCount];
        // vkEnumerateInstanceLayerProperties(&availableLayerCount, availableLayers);

        // LOG_D("---------------------------");
        // LOG_D("Instance Layers: ");
        // for(int i = 0; i < availableLayerCount; i++){
        //     LOG_D("\t {0}", availableLayers[i].layerName);
        // }
        // LOG_D("---------------------------");
    }
    void AdVKGraphicContext::CreateSurface(AdWindow *window)
    {
        if (!window)
        {
            LOG_E("Window is null, cannot create surface");
            return;
        }
        auto glfwWindow = dynamic_cast<AdGLFWwindow *>(window);
        if (!glfwWindow)
        {
            LOG_E("Window is not a AdGLFWwindow, cannot create surface");
            return;
        }
        CALL_VK(glfwCreateWindowSurface(mInstance, static_cast<GLFWwindow *>(glfwWindow->GetImplWindow()), nullptr, &mSurface));
        LOG_T("{0}:Vulkan surface{1} created successfully", __FUNCTION__, (void *)mSurface);
    }

    uint32_t AdVKGraphicContext::GetPhysicalDeviceScore(VkPhysicalDeviceProperties &physicalDeviceproperties)
    {                                                                                              // 查看物理设备好坏
        return physicalDeviceproperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 100 : // 离散显卡打100分，集成显卡打0分，其他类型的设备打0分
                   VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 80
               : VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU      ? 60
               : VK_PHYSICAL_DEVICE_TYPE_CPU              ? 40
               : VK_PHYSICAL_DEVICE_TYPE_MAX_ENUM         ? 0
               : VK_PHYSICAL_DEVICE_TYPE_OTHER            ? 0
                                                          : 0;
    }
    void AdVKGraphicContext::SelectPhyDev()
    {
        uint32_t physicalDeviceCount;
        CALL_VK(vkEnumeratePhysicalDevices(mInstance, &physicalDeviceCount, nullptr));
        VkPhysicalDevice physicalDevices[physicalDeviceCount];
        CALL_VK(vkEnumeratePhysicalDevices(mInstance, &physicalDeviceCount, physicalDevices));
        uint32_t maxScore = 0;
        uint32_t maxScorePhysicalDeviceIndex = -1;
        for (int i = 0; i < physicalDeviceCount; i++)
        {
            VkPhysicalDeviceProperties phyDevProperties;
            vkGetPhysicalDeviceProperties(physicalDevices[i], &phyDevProperties);
            // 设备类型加分
            uint32_t score = GetPhysicalDeviceScore(phyDevProperties);
            // 物理设备支持像素格式考察
            uint32_t formatCount;
            CALL_VK(vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevices[i], mSurface, &formatCount, nullptr)); // 查询显卡支持的【像素格式】有多少种
            VkSurfaceFormatKHR formats[formatCount];
            CALL_VK(vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevices[i], mSurface, &formatCount, formats)); // 查询显卡支持的【像素格式】具体有哪些
            for (int j = 0; j < formatCount; j++)
            {
                if (formats[j].format == VK_FORMAT_B8G8R8A8_UNORM && formats[j].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
                { // 如果支持我们需要的像素格式，分数加10分
                    score += 10;
                    break;
                }
            }

            LOG_D("Physical Device {0} score: {1}", i, score);
            // 记录分数最高的物理设备
            if (score >= maxScore)
            {

                // 查询物理设备队列族
                uint32_t queueFamilyPropertyCount;
                vkGetPhysicalDeviceQueueFamilyProperties(physicalDevices[i], &queueFamilyPropertyCount, nullptr);
                VkQueueFamilyProperties queueFamilyProperties[queueFamilyPropertyCount];
                vkGetPhysicalDeviceQueueFamilyProperties(physicalDevices[i], &queueFamilyPropertyCount, queueFamilyProperties);

                for (int k = 0; k < queueFamilyPropertyCount; k++)
                {

                    uint32_t curGraphicsFamilyIndex = -1; // 判断这个队列族是否支持图形操作

                    uint32_t curPresentFamilyIndex = -1;
                    if (queueFamilyProperties[k].queueCount == 0)
                    {
                        continue;
                    }
                    //                  typedef enum VkQueueFlagBits {
                    //     VK_QUEUE_GRAPHICS_BIT = 0x00000001,
                    //     VK_QUEUE_COMPUTE_BIT = 0x00000002,
                    //     VK_QUEUE_TRANSFER_BIT = 0x00000004,
                    //     VK_QUEUE_SPARSE_BINDING_BIT = 0x00000008,
                    //     VK_QUEUE_PROTECTED_BIT = 0x00000010,
                    //     VK_QUEUE_VIDEO_DECODE_BIT_KHR = 0x00000020,
                    //     VK_QUEUE_VIDEO_ENCODE_BIT_KHR = 0x00000040,
                    //     VK_QUEUE_OPTICAL_FLOW_BIT_NV = 0x00000100,
                    //     VK_QUEUE_DATA_GRAPH_BIT_ARM = 0x00000400,
                    //     VK_QUEUE_FLAG_BITS_MAX_ENUM = 0x7FFFFFFF
                    // } VkQueueFlagBits;
                    // 1.图形family
                    // uint32_t bIsGraphicsFamily = false; // 判断这个队列族是否支持图形操作
                    if (queueFamilyProperties[k].queueFlags & VK_QUEUE_GRAPHICS_BIT)
                    {
                        // mGraphicsQueueFamily.queueFamilyIndex = k;
                        // mGraphicsQueueFamily.queueCount = queueFamilyProperties[k].queueCount;
                        curGraphicsFamilyIndex = k;
                    }
                    // 2.显示family
                    VkBool32 bSupportSurface = false;
                    vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevices[i], k, mSurface, &bSupportSurface); // 查询这个队列族是否支持显示
                    if (bSupportSurface)
                    {
                        // mPresentQueueFamily.queueFamilyIndex = k;
                        // mPresentQueueFamily.queueCount = queueFamilyProperties[k].queueCount;
                        curPresentFamilyIndex = k;
                    }
                    // 3.都找到了才更新分数和物理设备索引
                    // if(mGraphicsQueueFamily.queueFamilyIndex!=-1 && mPresentQueueFamily.queueFamilyIndex!=-1){
                    if (curGraphicsFamilyIndex != -1 && curPresentFamilyIndex != -1 && curGraphicsFamilyIndex == curPresentFamilyIndex)
                    { // 最好图形队列和显示队列是同一个队列族，这样性能最好

                        if (score > maxScore)
                        {

                            mGraphicsQueueFamily.queueFamilyIndex = k;
                        mGraphicsQueueFamily.queueCount = queueFamilyProperties[k].queueCount;
                        mPresentQueueFamily.queueFamilyIndex = k;
                        mPresentQueueFamily.queueCount = queueFamilyProperties[k].queueCount;
                            maxScore = score;
                            maxScorePhysicalDeviceIndex = i;

                        }
                        break;
                    }
                }
            }
        }
        if (maxScorePhysicalDeviceIndex < 0)
        {
            LOG_E("Failed to find a suitable physical device,will use the first physical device");
            maxScorePhysicalDeviceIndex = 0; // 没有找到合适的物理设备，默认使用第一个物理设备
        }
        mPhysicalDevice = physicalDevices[maxScorePhysicalDeviceIndex];
        LOG_T("{0}:Selected physical device index: {1},score: {2},graphics queue family index: {3}:count: {4},present queue family index:{5}:count:{6}", __FUNCTION__, maxScorePhysicalDeviceIndex, maxScore, mGraphicsQueueFamily.queueFamilyIndex, mGraphicsQueueFamily.queueCount,mPresentQueueFamily.queueFamilyIndex,mPresentQueueFamily.queueCount);
        vkGetPhysicalDeviceMemoryProperties(mPhysicalDevice, &mPhysicalDeviceMemoryProperties);
    }
}