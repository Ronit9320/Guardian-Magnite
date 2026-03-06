cmake_minimum_required(VERSION 3.10)
project(main)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SOURCES
    src/main.cpp
    src/core/Application.cpp
    src/core/Renderer.cpp
    src/core/Input.cpp
    src/utils/Logger.cpp
    src/utils/Assert.cpp
)

include_directories(${CMAKE_SOURCE_DIR}/src)

add_executable(main ${SOURCES})

find_package(SDL3 REQUIRED)

target_link_libraries(main SDL3::SDL3)
