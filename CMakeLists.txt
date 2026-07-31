# 1. Set the minimum version of CMake required for the project
cmake_minimum_required(VERSION 3.10)

# 2. Name your project and declare the programming language
project(nfh-tga-viewer LANGUAGES CXX)

find_package(SDL3 CONFIG REQUIRED)

# 3. Specify the C++ standard to use
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the path to your ImGui directory
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui)

# 1. Collect all the core ImGui source files
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
)

# 2. Add the specific backends you need from the 'backends' folder
# (Using SDL3 for the window, and SDLRenderer3 for the graphics)
list(APPEND IMGUI_SOURCES
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

# 4. Define the executable name and its source code files
add_executable(nfh-tga-viewer src/viewer.cpp ${IMGUI_SOURCES})

target_link_libraries(nfh-tga-viewer PRIVATE SDL3::SDL3)
target_compile_definitions(nfh-tga-viewer PRIVATE
    ROOT_DIR="${CMAKE_SOURCE_DIR}/"
)
target_include_directories(nfh-tga-viewer PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
