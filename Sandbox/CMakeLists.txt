add_executable(Sandbox
    src/Sandbox.cpp
       ${CMAKE_SOURCE_DIR}/Kinebatic/src/EntryPoint.cpp
 "include/MainScene.h" "src/MainScene.cpp")

 add_custom_command(TARGET Sandbox POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/Resources
        $<TARGET_FILE_DIR:Sandbox>/Resources)

target_link_libraries(Sandbox
    PRIVATE
        Kinebatic
)

target_include_directories(Sandbox
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
