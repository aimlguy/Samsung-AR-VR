#ifndef OPENXR_PLATFORM_H_
#define OPENXR_PLATFORM_H_ 1

/*
** Copyright (c) 2017-2024 The Khronos Group Inc.
**
** SPDX-License-Identifier: Apache-2.0 OR MIT
*/

/*
** This header is generated from the Khronos OpenXR XML API Registry.
*/

#include "openxr_platform_defines.h"

#ifdef XR_USE_PLATFORM_ANDROID
#include "openxr_platform_android.h"
#endif

#ifdef XR_USE_GRAPHICS_API_OPENGL_ES
#include <EGL/egl.h>
#include <GLES3/gl3.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef XR_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR_DEFINED
// OpenGL ES graphics binding
typedef struct XrGraphicsBindingOpenGLESAndroidKHR {
    XrStructureType             type;
    const void*                 next;
    EGLDisplay                  display;
    EGLConfig                   config;
    EGLContext                  context;
} XrGraphicsBindingOpenGLESAndroidKHR;

// OpenGL ES swapchain image
typedef struct XrSwapchainImageOpenGLESKHR {
    XrStructureType    type;
    void*              next;
    uint32_t           image;
} XrSwapchainImageOpenGLESKHR;

// OpenGL ES graphics requirements
typedef struct XrGraphicsRequirementsOpenGLESKHR {
    XrStructureType    type;
    void*              next;
    XrVersion          minApiVersionSupported;
    XrVersion          maxApiVersionSupported;
} XrGraphicsRequirementsOpenGLESKHR;
#endif // XR_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR_DEFINED

#ifdef __cplusplus
}
#endif

#endif /* XR_USE_GRAPHICS_API_OPENGL_ES */

#endif
