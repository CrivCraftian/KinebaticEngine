file(GLOB_RECURSE KINEBATIC_SOURCES
    CONFIGURE_DEPENDS
    src/*.cpp
    include/*.h
)

add_library(Kinebatic STATIC
    ${KINEBATIC_SOURCES}
)
target_include_directories(Kinebatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(Kinebatic
    PUBLIC
        KBT_RENDERER_D3D11
    PRIVATE
        KBT_BUILDING_ENGINE
)

target_precompile_headers(Kinebatic PRIVATE
    include/KBTpch.h
)

find_package(EnTT CONFIG REQUIRED)
find_package(Jolt CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

target_link_libraries(Kinebatic 
PUBLIC
    EnTT::EnTT
   PRIVATE
    Jolt::Jolt
    imgui::imgui
    d3d11
    dxgi
)

if(KBT_RENDERER_API STREQUAL "D3D11")

    target_sources(Kinebatic PRIVATE
        src/Renderer/DirectX11/D3DGraphicsContext.cpp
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