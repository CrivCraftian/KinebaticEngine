add_library(Kinebatic STATIC
    src/Kinebatic.cpp
 "include/Kinebatic.h" "src/Application.cpp" "include/Application.h" "include/Core.h" "src/Core/Core.cpp"  "include/Window.h" "src/Core/Window.cpp" "include/Renderer/D3DRenderer.h" "src/Renderer/DirectX11/D3DRenderer.cpp" "include/KBTpch.h" "include/Renderer/Renderer.h" "src/Renderer/Renderer.cpp" "include/Renderer/RendererFactory.h" "src/Renderer/RendererFactory.cpp" "include/Core/KinebaticMath.h" "src/Core/KinebaticMath.cpp" "include/ECS/Transform.h" "include/Scene/SceneManager.h" "include/Scene/Scene.h" "include/Scene/SystemManager.h"  "include/ECS/Systems/BaseSystem.h" "include/Core/TimeManager.h")

target_include_directories(Kinebatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(Kinebatic
    PUBLIC
        KBT_RENDERER_DRD11
    PRIVATE
        KBT_BUILDING_ENGINE
)

target_precompile_headers(Kinebatic PRIVATE
    include/KBTpch.h
)

find_package(EnTT CONFIG REQUIRED)
find_package(Jolt CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

target_link_libraries(Kinebatic PRIVATE
    EnTT::EnTT
    Jolt::Jolt
    imgui::imgui
    d3d11
    dxgi
)

if(KBT_RENDERER_API STREQUAL "D3D11")

    target_sources(Kinebatic PRIVATE
        src/Renderer/DirectX11/D3DRenderer.cpp
    )

    target_compile_definitions(Kinebatic PUBLIC
        KBT_RENDERER_D3D11
    )

    target_link_libraries(Kinebatic PRIVATE
        d3d11
        dxgi
    )
else()

    message(FATAL_ERROR
        "Unsupported renderer: ${KBT_RENDERER_API}")

endif()