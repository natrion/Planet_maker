cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0175 OLD)
set(CMAKE_POLICY_DEFAULT_CMP0175 OLD)

project(Planet_Maker)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

FetchContent_GetProperties(glfw
        SOURCE_DIR GLFW_SOURCE_DIR
)

set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

FetchContent_Declare(
        glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG v0.1.36
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glad)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
        assimp
        GIT_REPOSITORY https://github.com/assimp/assimp.git
        GIT_TAG v5.2.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(assimp)
if(APPLE)
    target_compile_options(assimp PRIVATE
            -Wno-error=deprecated-declarations
    )

    target_compile_options(assimp PRIVATE
            -Wno-deprecated-declarations
    )
endif()
FetchContent_Declare(
        openal
        GIT_REPOSITORY https://github.com/kcat/openal-soft.git
        GIT_TAG 1.24.3
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(openal)

# RmlUi 6 already handles its FreeType dependency.
# Do NOT FetchContent_Declare FreeType separately here.

FetchContent_Declare(
        freetype
        GIT_REPOSITORY https://github.com/freetype/freetype.git
        GIT_TAG VER-2-13-3
        GIT_SHALLOW TRUE
)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)

set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(freetype)

if(TARGET freetype)
    add_library(Freetype::Freetype ALIAS freetype)
endif()

FetchContent_Declare(
        rmlui
        GIT_REPOSITORY https://github.com/mikke89/RmlUi.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE
)

set(RMLUI_FONT_ENGINE "freetype" CACHE STRING "" FORCE)

FetchContent_MakeAvailable(rmlui)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/App/*.cpp
        ${CMAKE_SOURCE_DIR}/App/*.h
)

if(NOT SOURCES)
    message(FATAL_ERROR
            "No .cpp files found under ${SOURCES} "
    )
endif()

add_executable(
        Planet_Maker
        ${SOURCES}
        ${rmlui_SOURCE_DIR}/Backends/RmlUi_Platform_GLFW.cpp
        ${rmlui_SOURCE_DIR}/Backends/RmlUi_Renderer_GL3.cpp
        App/Engine.h
        App/Engine.h
        App/Engine.cpp
        App/Planet.cpp
        App/Camera.cpp
)

target_include_directories(Planet_Maker PRIVATE
        ${CMAKE_SOURCE_DIR}/App
        ${rmlui_SOURCE_DIR}/Backends
        ${glfw_SOURCE_DIR}/deps
)

target_compile_definitions(Planet_Maker PRIVATE
        RMLUI_GL3_CUSTOM_LOADER=<glad/glad.h>
        RMLUI_STATIC_LIB
        RMLUI_FONT_ENGINE_FREETYPE
)

target_link_libraries(Planet_Maker PRIVATE
        glfw
        glad
        glm::glm
        nlohmann_json::nlohmann_json
        assimp::assimp
        OpenAL::OpenAL
        rmlui_core
)

add_custom_command(TARGET Planet_Maker POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo "Copying runtime files..."

        COMMAND ${CMAKE_COMMAND}
        "-DSRC_DIR=${CMAKE_SOURCE_DIR}/App"
        "-DDEST_DIR=$<TARGET_FILE_DIR:Planet_Maker>/App"
        -P "${CMAKE_SOURCE_DIR}/cmake/CopyNonCppFiles.cmake"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:OpenAL::OpenAL>
        $<TARGET_FILE_DIR:Planet_Maker>

        COMMAND ${CMAKE_COMMAND} -E echo "Runtime files copied."
        VERBATIM
)
