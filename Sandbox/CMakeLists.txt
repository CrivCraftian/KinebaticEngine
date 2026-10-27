add_executable(Sandbox
    src/Sandbox.cpp
       ${CMAKE_SOURCE_DIR}/Kinebatic/src/EntryPoint.cpp
 "include/MainScene.h" "src/MainScene.cpp")

target_link_libraries(Sandbox
    PRIVATE
        Kinebatic
)

target_include_directories(Sandbox
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
