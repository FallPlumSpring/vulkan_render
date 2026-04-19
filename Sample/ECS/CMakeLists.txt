cmake_minimum_required(VERSION 3.22)

add_executable(ECS
        ${SHADER_HEADERS}
        Main.cpp
)
target_link_libraries(ECS PRIVATE  ve_core)

if (WIN32)
    add_custom_command(TARGET ECS POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ECS>
            $<TARGET_FILE_DIR:ECS>
            COMMAND_EXPAND_LISTS
    )
endif()