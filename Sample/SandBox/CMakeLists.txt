# # # 1. 要求CMake最低版本（和顶层/模块CMake保持一致，避免语法兼容问题）
# # cmake_minimum_required(VERSION 3.22)

# # # Main.cpp是程序入口（里面有int main()函数），是你Vulkan渲染器的“启动文件”
# # set(SANDBOX_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/Main.cpp")
# # add_executable(SandBox ${SHADER_HEADERS} ${SANDBOX_MAIN})

# # target_link_libraries(SandBox PRIVATE ve_core)
# cmake_minimum_required(VERSION 3.22)

# # shader files
# set(SHADERS
#         ../../Resource/shader/00_hello_triangle.vert
#         ../../Resource/shader/00_hello_triangle.frag
#         ../../Resource/shader/01_hello_buffer.vert
#         ../../Resource/shader/01_hello_buffer.frag

# )
# spirv_shaders(
#         SHADER_HEADERS
#         SPIRV_VERSION
#         1.0 # Currently targeting Vulkan 1.0
#         SOURCES
#         ${SHADERS}
# )

# add_executable(SandBox
#         ${SHADER_HEADERS}
#         Main.cpp

# )
# target_link_libraries(SandBox PRIVATE ve_core)
cmake_minimum_required(VERSION 3.22)

# shader files
set(SHADERS
        ../../Resource/Shader/00_hello_triangle.vert
        ../../Resource/Shader/00_hello_triangle.frag
        ../../Resource/Shader/01_hello_buffer.vert
        ../../Resource/Shader/01_hello_buffer.frag
        ../../Resource/Shader/02_description_set.vert
        ../../Resource/Shader/02_description_set.frag
        ../../Resource/Shader/03_unlit_material.frag
    
        ../../Resource/Shader/03_unlit_material.vert
        
)
spirv_shaders(
        SHADER_HEADERS
        SPIRV_VERSION
        1.0 # Currently targeting Vulkan 1.0
        SOURCES
        ${SHADERS}
)

add_executable(SandBox
        ${SHADER_HEADERS}
        Main.cpp
        AdEventTesting.cpp

)
target_link_libraries(SandBox PRIVATE ve_core)

if (WIN32)
    add_custom_command(TARGET SandBox POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:SandBox>
            $<TARGET_FILE_DIR:SandBox>
            COMMAND_EXPAND_LISTS
    )
endif()

