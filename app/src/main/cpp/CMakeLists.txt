cmake_minimum_required(VERSION 3.22.1)

project("native-lib")

# Configure NDK and compiler settings
set(CMAKE_SYSTEM_VERSION 26)
set(ANDROID_PLATFORM_LEVEL 26)
set(ANDROID_TOOLCHAIN clang)
set(ANDROID_STL c++_shared)
set(ANDROID_CPP_FEATURES exceptions rtti)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Essential definitions for C types
add_definitions(-D__STDC_LIMIT_MACROS)
add_definitions(-D__STDC_CONSTANT_MACROS)
add_definitions(-D__STDC_FORMAT_MACROS)

# System and Android definitions
add_definitions(-D_GNU_SOURCE)
add_definitions(-DANDROID)
add_definitions(-D__ANDROID_API__=${ANDROID_PLATFORM_LEVEL})
add_definitions(-D_LIBCPP_ENABLE_CXX17_REMOVED_FEATURES)
add_definitions(-D_LIBCPP_HAS_NO_VENDOR_AVAILABILITY_ANNOTATIONS)

# Include directories with proper order
include_directories(BEFORE SYSTEM
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/lib64/clang/14.0.7/include"
    "${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/sysroot/usr/include"
    "${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/sysroot/usr/include/${ANDROID_ABI}"
    "${ANDROID_NDK}/sources/cxx-stl/llvm-libc++/include"
    "${ANDROID_NDK}/sources/cxx-stl/llvm-libc++abi/include"
)

# Compiler flags 
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC -O2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
    -fPIC -O2 \
    -fexceptions -frtti \
    -fvisibility=hidden \
    -DANDROID \
    -D__STDC_LIMIT_MACROS \
    -D__STDC_CONSTANT_MACROS \
    -D__STDC_FORMAT_MACROS \
    -D_GNU_SOURCE \
    -D__ANDROID_API__=26 \
    -isystem ${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/lib64/clang/14.0.7/include \
    -isystem ${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/sysroot/usr/include")

# Samsung XR Overlay Demo - Complete Build Configuration

# Find required Android libraries
find_library(log-lib log)
find_library(android-lib android)
find_library(gles-lib GLESv3)
find_library(egl-lib EGL)
find_library(dl-lib dl)

# Set up OpenXR paths and configuration
set(OPENXR_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../include")
set(OPENXR_LIBRARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}")

# OpenXR related definitions
add_definitions(-DXR_USE_GRAPHICS_API_OPENGL_ES)
add_definitions(-DXR_USE_PLATFORM_ANDROID)
add_definitions(-DXRAPI_PROTECT_MEMBER_VARS)

# Create OpenXR loader library
add_library(openxr_loader SHARED IMPORTED)
set_target_properties(openxr_loader PROPERTIES
    IMPORTED_LOCATION "${OPENXR_LIBRARY_DIR}/libopenxr_monado.so"
    INTERFACE_INCLUDE_DIRECTORIES "${OPENXR_INCLUDE_DIR}")

# Create OpenXR wrapper library with symbol exporting
add_library(openxr_wrapper SHARED
    openxr_wrapper.cpp
)

# Add OpenXR and EGL headers path
target_include_directories(openxr_wrapper PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENXR_INCLUDE_DIR}
    "${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/sysroot/usr/include"
    "${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/lib64/clang/14.0.7/include"
    "${ANDROID_NDK}/sources/cxx-stl/llvm-libc++/include"
    "${ANDROID_NDK}/sources/cxx-stl/llvm-libc++abi/include")

target_link_libraries(openxr_wrapper
    ${log-lib}
    ${android-lib}
    ${dl-lib}
)

# Add overlay module subdirectories
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../../../chat-overlay/src/main/cpp" chat-overlay)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../../../debug-overlay/src/main/cpp" debug-overlay)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../../../store-overlay/src/main/cpp" store-overlay)

# Add the main native library
add_library(native-lib SHARED 
    visual-overlay-renderer.cpp)

target_include_directories(native-lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENXR_INCLUDE_DIR}
)

# Add JNI implementation library
add_library(native_library_jni SHARED
    native-lib.cpp
)

target_include_directories(native_library_jni PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENXR_INCLUDE_DIR}
)

# Link libraries
target_link_libraries(native-lib
    ${log-lib}
    ${android-lib}
    ${gles-lib}
    ${egl-lib}
    ${dl-lib}
    openxr_wrapper
)

target_link_libraries(native_library_jni
    ${log-lib}
    ${android-lib}
    ${dl-lib}
    native-lib
)

# Fix page size for Android compatibility
set_target_properties(native-lib PROPERTIES
    LINK_FLAGS "-Wl,-z,max-page-size=16384")
set_target_properties(native_library_jni PROPERTIES
    LINK_FLAGS "-Wl,-z,max-page-size=16384")
