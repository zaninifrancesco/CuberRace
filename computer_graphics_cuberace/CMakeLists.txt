cmake_minimum_required(VERSION 3.10)
project(CubeRace CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CubeRace
    src/main.cpp
    src/scene.cpp
    src/model.cpp
)

target_include_directories(CubeRace PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/glfw/include
)

add_subdirectory(glfw)

find_package(OpenGL REQUIRED)

target_link_libraries(CubeRace PRIVATE
    glfw
    OpenGL::GL
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(CubeRace PRIVATE gdi32)
elseif(APPLE)
    target_link_libraries(CubeRace PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()

# Set working directory for debugging
if(MSVC)
    set_target_properties(CubeRace PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    )
endif()