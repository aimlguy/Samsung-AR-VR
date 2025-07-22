#ifndef OPENXR_PLATFORM_DEFINES_H_
#define OPENXR_PLATFORM_DEFINES_H_ 1

/*
** Copyright (c) 2017-2024 The Khronos Group Inc.
**
** SPDX-License-Identifier: Apache-2.0 OR MIT
*/

/*
** This header is generated from the Khronos OpenXR XML API Registry.
*/

#ifdef __cplusplus
extern "C" {
#endif

// Platform detection
#if defined(__ANDROID__)
    #define XR_USE_PLATFORM_ANDROID 1
#endif

// Graphics API detection
#if defined(__ANDROID__)
    #define XR_USE_GRAPHICS_API_OPENGL_ES 1
#endif

// Calling convention and export defines
#if defined(_WIN32)
    #define XRAPI_ATTR
    #define XRAPI_CALL __stdcall
    #define XRAPI_PTR  XRAPI_CALL
#else
    #define XRAPI_ATTR
    #define XRAPI_CALL
    #define XRAPI_PTR
#endif

// Pointer size detection
#if defined(__LP64__) || defined(_WIN64) || (defined(__x86_64__) && !defined(__ILP32__)) || defined(_M_X64) || defined(__ia64) || defined(_M_IA64) || defined(__aarch64__) || defined(__powerpc64__)
    #define XR_PTR_SIZE 8
#else
    #define XR_PTR_SIZE 4
#endif

// Function pointer type
typedef void (XRAPI_PTR *PFN_xrVoidFunction)(void);

#ifdef __cplusplus
}
#endif

#endif
