cmake_minimum_required(VERSION 4.1)
project(CGProject)

include(FetchContent)
set(GLM_VERSION 1.0.3)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG ${GLM_VERSION}
        SYSTEM
        EXCLUDE_FROM_ALL
        FIND_PACKAGE_ARGS ${GLM_VERSION}
)
set(GLFW_VERSION 3.4)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG ${GLFW_VERSION}
        SYSTEM
        EXCLUDE_FROM_ALL
        FIND_PACKAGE_ARGS ${GLFW_VERSION}
)
set(ASSIMP_VERSION 6.0.4)
set(ASSIMP_VERSION_TAG "v${ASSIMP_VERSION}")
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_VIEW OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        assimp
        GIT_REPOSITORY https://github.com/assimp/assimp.git
        GIT_TAG ${ASSIMP_VERSION_TAG}
        SYSTEM
        EXCLUDE_FROM_ALL
        FIND_PACKAGE_ARGS ${ASSIMP_VERSION}
)
FetchContent_MakeAvailable(glm)
add_subdirectory(extern/glad)
add_subdirectory(extern/stb_image)
set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw assimp)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(extern/imgui)

add_executable(AmbientOcclusion src/main.cpp
        src/sceneGraph.h
        src/mesh.h
        src/resourceManager.cpp
        src/resourceManager.h
        src/loader.cpp
        src/loader.h
        src/vertexData.h
        src/window.cpp
        src/window.h
        src/shader.cpp
        src/shader.h
        src/sceneGraph.cpp
        src/camera.cpp
        src/camera.h
        src/cameraData.h
        src/gtaoParameters.h
        src/bilateralFilterParameters.h
        src/settings.h
        src/menu.cpp
        src/menu.h
        src/temporalReprojectionParameters.h)
target_compile_features(AmbientOcclusion PRIVATE cxx_std_20)
target_link_libraries(AmbientOcclusion PRIVATE
        glm::glm
        glfw
        glad
        assimp::assimp
        stb_image
        imgui
)

add_custom_command(TARGET AmbientOcclusion POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:AmbientOcclusion>/shaders
)
if (WIN32)
    add_custom_command(TARGET AmbientOcclusion POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:glfw> $<TARGET_FILE_DIR:AmbientOcclusion>
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:assimp::assimp> $<TARGET_FILE_DIR:AmbientOcclusion>
    )
endif()