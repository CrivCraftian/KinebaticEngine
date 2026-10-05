add_library(Kinebatic STATIC
    src/Kinebatic.cpp
 "include/Kinebatic.h" "src/Application.cpp" "include/Application.h" "include/Core.h" "src/Core.cpp" "include/EntryPoint.h")

target_include_directories(Kinebatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(EnTT CONFIG REQUIRED)
find_package(Jolt CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

target_link_libraries(Kinebatic PRIVATE
    EnTT::EnTT
    Jolt::Jolt
    imgui::imgui
)