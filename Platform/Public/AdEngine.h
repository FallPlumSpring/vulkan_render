#ifndef AD_ENGINE_H
#define AD_ENGINE_H

#include <iostream>
#include <cassert>
#include <memory>
#include <algorithm>
#include <functional>

#include <string>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <stack>
#include <queue>
#include <deque>
#include <set>
#include <unordered_map>


#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof(arr[0]))//数组元素个数
#define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)//获取当前文件名，去掉路径
#define ENUM_TO_STR(r)                  case r: return #r
// 1. 判断是否是Windows平台（AD_ENGINE_PLATFORM_WIN32是CMake里定义的跨平台宏），可以针对wins平台做些处理
#ifdef AD_ENGINE_PLATFORM_WIN32
//Windows
// 定义Vulkan的Windows平台宏：让Vulkan能对接Windows的窗口系统（Win32 API）
#define VK_USE_PLATFORM_WIN32_KHR

// 2. 否则判断是否是MacOS平台
#elif AD_ENGINE_PLATFORM_MACOS
//Macos
// 定义Vulkan的MacOS平台宏：对接MacOS的Metal/Vulkan兼容层（MoltenVK）
#define VK_USE_PLATFORM_MACOS_MVK

// 3. 否则判断是否是Linux平台
#elif AD_ENGINE_PLATFORM_LINUX
// Linux
// 定义Vulkan的Linux平台宏：对接Linux的XCB窗口系统（X11的现代替代）
#define VK_USE_PLATFORM_XCB_KHR


#endif

// 5. 全局定义：指定项目使用Vulkan作为图形API（而非OpenGL/DirectX）
#define AD_ENGINE_GRAPHIC_API_VULKAN

#endif
//公共头做差异化处理，用到c++标准库