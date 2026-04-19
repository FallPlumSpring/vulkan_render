# # 1. 要求CMake最低版本（和顶层/模块CMake保持一致，避免语法兼容问题）
# cmake_minimum_required(VERSION 3.22)
# # 使用SHADERS暂存shader文件列表
# set(SHADERS
#         ../../Resource/shader/00_hello_triangle.frag
#         ../../Resource/shader/00_hello_triangle.vert
#         ../../Resource/shader/01_hello_buffer.frag
#         ../../Resource/shader/01_hello_buffer.vert
#         # shaders/demo002.frag
#         # shaders/demo002.vert
#         # ...
#         # ...
#         )
# # 编译为中间文件
# spirv_shaders(
#         SHADER_HEADERS
#         SPIRV_VERSION
#         1.0 # Currently targeting Vulkan 1.0
#         SOURCES
#         ${SHADERS}
# )


# # 2. 编译可执行程序：程序名是SandBox，入口源文件是Main.cpp
# # add_executable(程序名 源文件) → 和add_library的区别：
# # - add_library：生成静态库（.lib/.a），不能直接运行；
# # - add_executable：生成可执行程序（.exe），能直接双击运行；
# # Main.cpp是程序入口（里面有int main()函数），是你Vulkan渲染器的“启动文件”
# add_executable(FirstCube ${SHADER_HEADERS} Main.cpp)

# # 3. 链接静态库：把adiosy_core库（Core模块）链接到FirstCube.exe里
# # target_link_libraries(可执行程序名 PRIVATE 库名) → 核心作用：
# # 把adiosy_core.lib里的所有功能（比如Vulkan创建管线、PBR渲染）“整合”到FirstCube.exe里，
# # 这样Main.cpp里就能调用adiosy_core库中的函数（比如CreateVulkanRenderer()）
# target_link_libraries(FirstCube PRIVATE ve_core)

# # if (WIN32)
# # 	add_custom_command(TARGET FirstCube POST_BUILD
# # 		COMMAND ${CMAKE_COMMAND} -E copy_if_different
# # 				$<TARGET_RUNTIME_DLLS:FirstCube>
# # 				$<TARGET_FILE_DIR:SandBox>
# # 		COMMAND_EXPAND_LISTS
# # 	)
# # endif()
cmake_minimum_required(VERSION 3.22)

add_executable(FirstCube
        ${SHADER_HEADERS}
        Main.cpp
)
target_link_libraries(FirstCube PRIVATE  ve_core)

if (WIN32)
    add_custom_command(TARGET FirstCube POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:FirstCube>
            $<TARGET_FILE_DIR:FirstCube>
            COMMAND_EXPAND_LISTS
    )
endif()