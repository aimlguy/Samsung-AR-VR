#ifndef OPENXR_PLATFORM_ANDROID_H_
#define OPENXR_PLATFORM_ANDROID_H_

#ifdef __cplusplus
extern "C" {
#endif

// Android specific OpenXR platform definitions
#include <jni.h>
#include <android/native_activity.h>

#ifndef XR_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR_DEFINED
#define XR_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR_DEFINED

// Android specific structures
typedef struct XrGraphicsBindingOpenGLESAndroidKHR {
    XrStructureType    type;
    const void*        next;
    EGLDisplay         display;
    EGLConfig          config;
    EGLContext         context;
} XrGraphicsBindingOpenGLESAndroidKHR;

typedef struct XrSwapchainImageOpenGLESKHR {
    XrStructureType    type;
    void*              next;
    uint32_t           image;
} XrSwapchainImageOpenGLESKHR;

typedef struct XrGraphicsRequirementsOpenGLESKHR {
    XrStructureType    type;
    void*              next;
    XrVersion          minApiVersionSupported;
    XrVersion          maxApiVersionSupported;
} XrGraphicsRequirementsOpenGLESKHR;

#endif // XR_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR_DEFINED

// Android specific instance create info
typedef struct XrInstanceCreateInfoAndroidKHR {
    XrStructureType             type;
    const void*                 next;
    void*                       applicationVM;
    void*                       applicationActivity;
} XrInstanceCreateInfoAndroidKHR;

// Function prototypes for Android
typedef XrResult (XRAPI_PTR *PFN_xrGetOpenGLESGraphicsRequirementsKHR)(XrInstance instance, XrSystemId systemId, XrGraphicsRequirementsOpenGLESKHR* graphicsRequirements);

#ifndef XR_NO_PROTOTYPES
XrResult XRAPI_CALL xrGetOpenGLESGraphicsRequirementsKHR(
    XrInstance                        instance,
    XrSystemId                        systemId,
    XrGraphicsRequirementsOpenGLESKHR* graphicsRequirements);
#endif

#ifdef __cplusplus
}
#endif

#endif // OPENXR_PLATFORM_ANDROID_H_
