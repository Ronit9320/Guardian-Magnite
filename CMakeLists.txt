cmake_minimum_required(VERSION 3.10)
project(main)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(main
    src/main.cpp
)

find_package(SDL3 REQUIRED)

# Optional includes and links
# include_directories({{INCLUDE_DIRS}})
target_link_libraries(main SDL3::SDL3)

