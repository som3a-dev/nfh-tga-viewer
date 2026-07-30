# 1. Set the minimum version of CMake required for the project
cmake_minimum_required(VERSION 3.10)

# 2. Name your project and declare the programming language
project(nfh-tga-viewer LANGUAGES CXX)

find_package(SDL3 CONFIG REQUIRED)

# 3. Specify the C++ standard to use
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Define the executable name and its source code files
add_executable(nfh-tga-viewer src/viewer.cpp)

target_link_libraries(nfh-tga-viewer PRIVATE SDL3::SDL3)
target_compile_definitions(nfh-tga-viewer PRIVATE
    ROOT_DIR="${CMAKE_SOURCE_DIR}/"
)
