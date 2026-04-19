
# 1. 要求CMake的最低版本（3.22及以上，保证语法兼容）
cmake_minimum_required(VERSION 3.22)

# 2. 定义项目名称为AdiosyEngine（编译时的根项目名）
project(VulkanEngine)

# 3. 设置C++标准为17，且强制要求（引擎项目常用C++17/20，兼容现代特性）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#这两行的意思是：给 Release 配置追加编译选项。

# set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -Os -Wall")
# 给 C 代码的 Release 编译参数加上：
# -Os：优先优化体积（让生成的二进制更小）
# -Wall：开启常见警告
# 给 C++ 代码做同样的事。
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -Os -Wall") 
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Os -Wall") 

# 4. 配置输出路径（编译产物的存放位置，避免文件混乱）
# 可执行文件（如Sample里的测试程序）输出到 build/bin 目录
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
# 静态库/动态库（如Core/Platform编译出的库）输出到 build/lib 目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 5. 定义全局宏：资源根目录（代码里可直接用AD_DEFINE_RES_ROOT_DIR获取资源路径）
# 比如你加载纹理/模型时，不用写绝对路径，直接拼这个宏即可
add_definitions(-DAD_DEFINE_RES_ROOT_DIR=\"${CMAKE_SOURCE_DIR}/Resource/\")
set(AD_DEFINE_RES_ROOT_DIR "${CMAKE_SOURCE_DIR}/Resource/") # 这行是给CMake自己用的，前面那行才是给代码用的
# 6. 跨平台宏定义（核心！适配Windows/Mac/Linux）
if(WIN32)
    message("Platform: Windows") # 编译时打印当前平台
    add_definitions(-DAD_ENGINE_PLATFORM_WIN32) # 定义Windows专属宏
elseif(UNIX)
    if(APPLE)
        message("Platform: Macos")
        add_definitions(-DAD_ENGINE_PLATFORM_MACOS) # Mac专属宏
    else()
        message("Platform: Linux")
        add_definitions(-DAD_ENGINE_PLATFORM_LINUX) # Linux专属宏
    endif()
else()
    message("Platform: Unsupported") # 不支持的平台（如安卓，后续可加）
endif()



list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(SPIR-V)
# 7. 配置全局头文件路径（所有子模块都能直接包含这些目录下的头文件）
# 比如Core/Public下的Render/VulkanRenderer.h，其他模块直接#include <VulkanRenderer.h>即可
include_directories(Platform/Public)
include_directories(Core/Public)

# 8. 启动子模块的编译（每个子目录都有自己的CMakeLists.txt）
add_subdirectory(Platform)  # 平台层（Windows/Mac/Linux的差异化实现）
add_subdirectory(Core)      # 核心层（Vulkan渲染、资源管理、ECS等）
add_subdirectory(Editor)    # 编辑器层（场景编辑器UI）
add_subdirectory(Sample)    # 示例层（测试程序，比如跑Vulkan渲染demo）
# add_subdirectory(SandBox)

# add_subdirectory(FirstCube)

