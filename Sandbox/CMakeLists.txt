
file(GLOB_RECURSE SANDBOX_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)

add_executable(Sandbox
    ${SANDBOX_SOURCES}
       ${CMAKE_SOURCE_DIR}/Kinebatic/src/EntryPoint.cpp)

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
