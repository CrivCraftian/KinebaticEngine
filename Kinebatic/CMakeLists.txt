file(GLOB_RECURSE KINEBATIC_SOURCES
    CONFIGURE_DEPENDS
    src/*.cpp
    include/*.h
)

add_library(Kinebatic STATIC
    ${KINEBATIC_SOURCES})
target_include_directories(Kinebatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_custom_command(TARGET Kinebatic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Kinebatic>/assets)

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
find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

target_link_libraries(Kinebatic 
PUBLIC
    EnTT::EnTT
   PRIVATE
    Jolt::Jolt
    imgui::imgui
    SDL3::SDL3
    glm::glm
    glad::glad
)