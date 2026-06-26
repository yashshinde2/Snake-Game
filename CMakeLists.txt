cmake_minimum_required(VERSION 3.11)
project(SnakeGame)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find Raylib package
find_package(raylib 4.0 QUIET)

# If Raylib not found via find_package, try to build from source
if (NOT raylib_FOUND)
    message(STATUS "Raylib not found. Attempting to clone and build from source...")
    
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 4.5.0
    )
    FetchContent_MakeAvailable(raylib)
else()
    message(STATUS "Raylib found: ${raylib_INCLUDE_DIRS}")
endif()

# Add executable
add_executable(snake_game snake_game.cpp)

# Link Raylib
target_link_libraries(snake_game raylib)

# Platform-specific settings
if(WIN32)
    target_link_libraries(snake_game winmm gdi32 ws2_32)
elseif(APPLE)
    target_link_libraries(snake_game "-framework CoreVideo" "-framework IOKit" "-framework Cocoa" "-framework GLFW" "-framework OpenGL")
elseif(LINUX)
    target_link_libraries(snake_game GL m pthread dl rt X11)
endif()

# Print build info
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Output: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/snake_game")
