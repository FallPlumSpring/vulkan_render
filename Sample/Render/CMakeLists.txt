cmake_minimum_required(VERSION 3.22)

add_executable(Render
        ${SHADER_HEADERS}
        Main.cpp
)
target_link_libraries(Render PRIVATE  ve_core)

if (WIN32)
    add_custom_command(TARGET Render POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:Render>
            $<TARGET_FILE_DIR:Render>
            COMMAND_EXPAND_LISTS
    )
endif()