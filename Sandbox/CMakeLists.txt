add_executable(Sandbox
    src/Sandbox.cpp
       ${CMAKE_SOURCE_DIR}/Kinebatic/src/EntryPoint.cpp
)

target_link_libraries(Sandbox
    PRIVATE
        Kinebatic
)