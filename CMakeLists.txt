cmake_minimum_required(VERSION 3.27)
project(myopengl LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_CLANG_TIDY "clang-tidy")

# Gather all source files
file(GLOB_RECURSE SOURCES src/*.cc src/*.cpp src/*.c)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Add include directories
target_include_directories(${PROJECT_NAME} PUBLIC include/)

find_package(OpenGL REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenGL::GL)

find_package(GLEW REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE GLEW::GLEW)

find_package(glfw3 REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

# Copy shaders direcory to build target folder
set(SHADERS_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/shaders")
set(SHADERS_BINARY_DIR "${CMAKE_BINARY_DIR}/shaders")

add_custom_command(
    TARGET ${PROJECT_NAME} PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SHADERS_SOURCE_DIR}" "${SHADERS_BINARY_DIR}"
)
