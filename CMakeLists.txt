cmake_minimum_required(VERSION 3.10)
project(GPU_ECS_PBR_Shadow)

set(CMAKE_CXX_STANDARD 17)

add_executable(GPU_ECS_PBR_Shadow WIN32
main.cpp
glad.c
ECS.h
Components.h
GPUPBRPass.h
RenderGraph.h
RenderPass.h
RenderSystem.h
Shader.h
ShadowPass.h
World.h
)
if (WIN32)
    set_target_properties(GPU_ECS_PBR_Shadow PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
    )
endif()

target_include_directories(GPU_ECS_PBR_Shadow PRIVATE .)
target_link_libraries(GPU_ECS_PBR_Shadow opengl32)

