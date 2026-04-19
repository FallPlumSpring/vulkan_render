find_program(GLSLANGVALIDATOR_COMMAND glslangValidator)#查找 glslangValidator
if(NOT GLSLANGVALIDATOR_COMMAND)
	message(FATAL_ERROR "glslangValidator required - source maintained at https://github.com/KhronosGroup/glslang")
endif()

#
# Generate SPIR-V header files from the arguments. Returns a list of headers.
#
function(spirv_shaders ret)
# 简单说：这段代码让你的函数支持这种更清晰的调用方式：
# spirv_shaders(OUT_VAR
#   SPIRV_VERSION 1.0
#   SOURCES
#     shader/00_hello_triangle.vert
#     shader/00_hello_triangle.frag
# )


	set(options)
	set(oneValueArgs SPIRV_VERSION)
	set(multiValueArgs SOURCES)
	cmake_parse_arguments(_spirvshaders "${options}" "${oneValueArgs}"
	                      "${multiValueArgs}" ${ARGN})

	if(NOT _spirvshaders_SPIRV_VERSION)
		set(_spirvshaders_SPIRV_VERSION 1.0)
	endif()

	foreach(GLSL ${_spirvshaders_SOURCES})
		string(MAKE_C_IDENTIFIER ${GLSL} IDENTIFIER)
		set(GLSL_REL "${GLSL}")
		get_filename_component(GLSL "${CMAKE_CURRENT_SOURCE_DIR}/${GLSL_REL}" ABSOLUTE)
		set(HEADER "${GLSL}.spv")
		get_filename_component(HEADER_DIR "${HEADER}" DIRECTORY)
        
		message("GLSL Command: ${GLSLANGVALIDATOR_COMMAND} -V --target-env spirv${_spirvshaders_SPIRV_VERSION} ${GLSL} -o ${HEADER}")

		add_custom_command(
			OUTPUT ${HEADER}
			COMMAND ${CMAKE_COMMAND} -E make_directory "${HEADER_DIR}"
			COMMAND ${GLSLANGVALIDATOR_COMMAND} -V --target-env spirv${_spirvshaders_SPIRV_VERSION} "${GLSL}" -o "${HEADER}"
			DEPENDS ${GLSL})
		list(APPEND HEADERS ${HEADER})
	endforeach()

	set(${ret} "${HEADERS}" PARENT_SCOPE)
endfunction(spirv_shaders)
