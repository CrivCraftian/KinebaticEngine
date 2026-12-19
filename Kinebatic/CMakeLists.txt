file(GLOB_RECURSE KINEBATIC_SOURCES
    CONFIGURE_DEPENDS
    src/*.cpp
    include/*.h
)

add_library(Kinebatic STATIC
    ${KINEBATIC_SOURCES} "src/Core/Input.cpp" "include/Core/Input.h" "include/Input/ActionMapper.h" "src/Input/ActionMapper.cpp")
target_include_directories(Kinebatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${STB_INCLUDE_DIRS}
)

target_compile_definitions(Kinebatic
    PUBLIC
        NOMINMAX WIN32_LEAN_AND_MEAN
    PRIVATE
        NOMINMAX WIN32_LEAN_AND_MEAN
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
find_package(tinyobjloader CONFIG REQUIRED)

find_path(STB_INCLUDE_DIRS "stb_image.h")

target_link_libraries(Kinebatic 
PUBLIC
    EnTT::EnTT
    glm::glm
    Jolt::Jolt
   PRIVATE
    imgui::imgui
    SDL3::SDL3
    glad::glad
    tinyobjloader::tinyobjloader
)