cmake_minimum_required(VERSION 3.22)

add_executable(Texture
        ${SHADER_HEADERS}
        Main.cpp
)
target_link_libraries(Texture PRIVATE  ve_core)

if (WIN32)
    add_custom_command(TARGET Texture POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:Texture>
            $<TARGET_FILE_DIR:Texture>
            COMMAND_EXPAND_LISTS
    )
endif()