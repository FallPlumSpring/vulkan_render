# 1. 要求CMake最低版本（和顶层CMake保持一致，保证语法兼容）
cmake_minimum_required(VERSION 3.22)

# 2. 编译静态库：库名是ve_platform，源文件列表如下
# add_library(库名 源文件) → 把这些.cpp编译成静态库（.lib/.a），供其他模块（Core/Editor）链接使用
add_library(ve_platform
    # 日志模块（对应你之前问的ADLog.h的实现）
    Private/AdLog.cpp
    # 窗口抽象层（基类）
    Private/AdWindow.cpp
    # GLFW窗口实现（具体的窗口创建逻辑，跨平台核心）
    Private/Window/AdGLFWwindow.cpp

    # 图形上下文抽象层（基类，可适配Vulkan/OpenGL）
    Private/AdGraphicContext.cpp
    # Vulkan图形上下文实现（Vulkan初始化核心：Instance/Device/SwapChain等）
    Private/Graphic/AdVKGraphicContext.cpp
    Private/Graphic/AdVKDevice.cpp
    Private/Graphic/AdVKQueue.cpp
    Private/Graphic/AdVKSwapChain.cpp
    Private/Graphic/AdVKRenderPass.cpp
    Private/Graphic/AdVKFrameBuffer.cpp
    Private/Graphic/AdVKImageView.cpp
    Private/Graphic/AdVKPipeline.cpp
    Private/Graphic/AdVKCommandBuffer.cpp
    Private/Graphic/AdVKImage.cpp
    Private/AdGeometryUtil.cpp
    Private/Graphic/AdVKBuffer.cpp
    Private/Graphic/AdDescriptorSet.cpp
    Private/Event/AdEventDispatcher.cpp
)

# 3. 配置头文件路径：让ve_platform库能访问External目录下的头文件（PUBLIC表示依赖该库的模块也能访问）
# 注意：这里库名写的是ve_platform，但上面定义的是ve_platform，是笔误（实际开发要改一致）
target_include_directories(ve_platform PUBLIC External)

########glfw
option(GLFW_BUILD_DOCS OFF)
option(GLFW_BUILD_TESTS OFF)
option(GLFW_BUILD_EXAMPLES OFF)
option(GLFW_BUILD_INSTALL OFF)
# 4. 引入并编译GLFW库（窗口库，用来创建跨平台窗口，Vulkan需要窗口作为渲染表面）
# External/glfw是GLFW源码目录，CMake会自动编译GLFW成库(External/spdlog 不需要像 GLFW 那样写 add_subdirectory + target_link_libraries，核心原因是：spdlog 是「仅头文件库（Header-Only Library）」，而 GLFW 是「编译型库（需要编译成二进制库）」 —— 两者的使用方式本质不同，这也是 C++ 开源库最常见的两种类型，我结合你的项目讲清楚：)
add_subdirectory(External/glfw)
# 把GLFW库链接到ve_platform库（PRIVATE表示GLFW只给当前库用，外部模块看不到）
target_link_libraries(ve_platform PRIVATE glfw)




######glm
add_subdirectory(External/glm)
target_link_libraries(ve_platform PRIVATE glm)


# 5. 查找并链接Vulkan SDK（核心！Vulkan渲染器的基础）
# 自动查找系统中的Vulkan SDK（优先找环境变量VULKAN_SDK）
find_package(Vulkan REQUIRED)
# 如果找到Vulkan，打印路径（方便调试，确认SDK路径是否正确）
if(Vulkan_FOUND)
    message("----> Find vulkan success: ${Vulkan_INCLUDE_DIRS}")
endif()
# 配置Vulkan头文件路径（当前库能包含Vulkan的头文件，比如vulkan/vulkan.h）
target_include_directories(ve_platform PUBLIC ${Vulkan_INCLUDE_DIRS})
# 链接Vulkan库（把Vulkan的核心库链接到当前库，才能调用Vulkan API）
target_link_libraries(ve_platform PUBLIC ${Vulkan_LIBRARY})
# spdlog是日志系统，public和private是创建类来管理log
