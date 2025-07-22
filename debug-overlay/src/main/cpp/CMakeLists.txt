cmake_minimum_required(VERSION 3.22.1)
project("debug-overlay")

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)

# Include directories for OpenXR headers (shared from main app)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../app/src/main/cpp/openxr/include)

# Debug overlay specific definitions
add_definitions(-DOVERLAY_TYPE=DEBUG)
add_definitions(-DXR_USE_GRAPHICS_API_OPENGL_ES)
add_definitions(-DXR_USE_PLATFORM_ANDROID)

# Monado OpenXR runtime support
add_definitions(-DMONADO_ENABLED)

# Find required packages
find_library(log-lib log)
find_library(android-lib android)
find_library(EGL-lib EGL)
find_library(GLESv3-lib GLESv3)

# Add the native library
add_library(debug-overlay SHARED
    debug_overlay_native.cpp
    ../../../app/src/main/cpp/monado_stub.cpp
)

# Link libraries
target_link_libraries(debug-overlay
    ${log-lib}
    ${android-lib}
    ${EGL-lib}
    ${GLESv3-lib}
)
