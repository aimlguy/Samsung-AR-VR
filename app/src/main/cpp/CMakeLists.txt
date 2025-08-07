cmake_minimum_required(VERSION 3.10.2)

project("native-lib")

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)

# Samsung XR Overlay Demo - Minimal Build Configuration
# This builds a simplified version that demonstrates overlay concepts
# without complex OpenXR dependencies that cause build issues

# Include directories for OpenXR headers
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
add_compile_options(-DXRAPI_USE_PLATFORM_ANDROID)
add_compile_options(-DXRAPI_PROTECT_MEMBER_VARS)

add_library(native-lib SHARED 
    native-lib-minimal.cpp
    visual-overlay-renderer.cpp
    monado_stub.cpp
)

# Find required Android libraries
find_library(log-lib log)
find_library(android-lib android)
find_library(gles-lib GLESv3)
find_library(egl-lib EGL)
find_library(dl-lib dl)  # For dynamic loading of Monado runtime

# Link libraries
target_link_libraries(native-lib
    ${log-lib}
    ${android-lib}
    ${gles-lib}
    ${egl-lib}
    ${dl-lib}  # For dynamic loading of Monado runtime
) 

# Fix 16 KB page size compatibility for Android 15+
set_target_properties(native-lib PROPERTIES
    LINK_FLAGS "-Wl,-z,max-page-size=16384") 