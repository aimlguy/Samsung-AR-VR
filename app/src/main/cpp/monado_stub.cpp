#include "monado_stub.h"
#include <android/log.h>
#include <dlfcn.h>
#include <stddef.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MonadoReal", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "MonadoReal", __VA_ARGS__)

// Real implementation that loads the Monado OpenXR runtime dynamically
static void* openxr_handle = NULL;
static bool runtime_initialized = false;

// Function to initialize the OpenXR runtime
static bool initialize_openxr_runtime() {
    if (runtime_initialized) {
        return true;
    }
    
    // Try to load the Monado OpenXR runtime
    openxr_handle = dlopen("libOpenXR.so", RTLD_NOW | RTLD_LOCAL);
    if (!openxr_handle) {
        LOGE("Failed to load Monado OpenXR runtime: %s", dlerror());
        return false;
    }
    
    LOGI("Successfully loaded Monado OpenXR runtime");
    runtime_initialized = true;
    return true;
}

// Generic function to get an OpenXR function pointer
template <typename T>
static T get_xr_function(const char* name) {
    if (!initialize_openxr_runtime()) {
        return NULL;
    }
    
    T func = reinterpret_cast<T>(dlsym(openxr_handle, name));
    if (!func) {
        LOGE("Failed to find OpenXR function %s: %s", name, dlerror());
    }
    return func;
}

extern "C" {

XrResult xrCreateInstance(const XrInstanceCreateInfo* createInfo, XrInstance* instance) {
    typedef XrResult (*PFN_xrCreateInstance)(const XrInstanceCreateInfo*, XrInstance*);
    static PFN_xrCreateInstance func = get_xr_function<PFN_xrCreateInstance>("xrCreateInstance");
    
    if (func) {
        LOGI("Calling real xrCreateInstance");
        return func(createInfo, instance);
    } else {
        LOGE("Falling back to stub xrCreateInstance");
        *instance = (XrInstance)0x12345678; // Fake handle
        return XR_SUCCESS;
    }
}

XrResult xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) {
    typedef XrResult (*PFN_xrGetSystem)(XrInstance, const XrSystemGetInfo*, XrSystemId*);
    static PFN_xrGetSystem func = get_xr_function<PFN_xrGetSystem>("xrGetSystem");
    
    if (func) {
        LOGI("Calling real xrGetSystem");
        return func(instance, getInfo, systemId);
    } else {
        LOGE("Falling back to stub xrGetSystem");
        *systemId = 1; // Fake system ID
        return XR_SUCCESS;
    }
}

XrResult xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) {
    typedef XrResult (*PFN_xrCreateSession)(XrInstance, const XrSessionCreateInfo*, XrSession*);
    static PFN_xrCreateSession func = get_xr_function<PFN_xrCreateSession>("xrCreateSession");
    
    if (func) {
        LOGI("Calling real xrCreateSession");
        return func(instance, createInfo, session);
    } else {
        LOGE("Falling back to stub xrCreateSession");
        *session = (XrSession)0x87654321; // Fake handle
        return XR_SUCCESS;
    }
}

XrResult xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space) {
    typedef XrResult (*PFN_xrCreateReferenceSpace)(XrSession, const XrReferenceSpaceCreateInfo*, XrSpace*);
    static PFN_xrCreateReferenceSpace func = get_xr_function<PFN_xrCreateReferenceSpace>("xrCreateReferenceSpace");
    
    if (func) {
        LOGI("Calling real xrCreateReferenceSpace");
        return func(session, createInfo, space);
    } else {
        LOGE("Falling back to stub xrCreateReferenceSpace");
        *space = (XrSpace)0x11223344; // Fake handle
        return XR_SUCCESS;
    }
}

XrResult xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData) {
    typedef XrResult (*PFN_xrPollEvent)(XrInstance, XrEventDataBuffer*);
    static PFN_xrPollEvent func = get_xr_function<PFN_xrPollEvent>("xrPollEvent");
    
    if (func) {
        return func(instance, eventData);
    } else {
        // Return no events available
        return XR_EVENT_UNAVAILABLE;
    }
}

XrResult xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) {
    typedef XrResult (*PFN_xrBeginSession)(XrSession, const XrSessionBeginInfo*);
    static PFN_xrBeginSession func = get_xr_function<PFN_xrBeginSession>("xrBeginSession");
    
    if (func) {
        LOGI("Calling real xrBeginSession");
        return func(session, beginInfo);
    } else {
        LOGE("Falling back to stub xrBeginSession");
        return XR_SUCCESS;
    }
}

XrResult xrEndSession(XrSession session) {
    typedef XrResult (*PFN_xrEndSession)(XrSession);
    static PFN_xrEndSession func = get_xr_function<PFN_xrEndSession>("xrEndSession");
    
    if (func) {
        LOGI("Calling real xrEndSession");
        return func(session);
    } else {
        LOGE("Falling back to stub xrEndSession");
        return XR_SUCCESS;
    }
}

XrResult xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState) {
    typedef XrResult (*PFN_xrWaitFrame)(XrSession, const XrFrameWaitInfo*, XrFrameState*);
    static PFN_xrWaitFrame func = get_xr_function<PFN_xrWaitFrame>("xrWaitFrame");
    
    if (func) {
        LOGI("Calling real xrWaitFrame");
        return func(session, frameWaitInfo, frameState);
    } else {
        LOGE("Falling back to stub xrWaitFrame");
        frameState->shouldRender = XR_TRUE;
        frameState->predictedDisplayTime = 16666666; // ~60fps
        return XR_SUCCESS;
    }
}

XrResult xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo) {
    typedef XrResult (*PFN_xrBeginFrame)(XrSession, const XrFrameBeginInfo*);
    static PFN_xrBeginFrame func = get_xr_function<PFN_xrBeginFrame>("xrBeginFrame");
    
    if (func) {
        LOGI("Calling real xrBeginFrame");
        return func(session, frameBeginInfo);
    } else {
        LOGE("Falling back to stub xrBeginFrame");
        return XR_SUCCESS;
    }
}

XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) {
    typedef XrResult (*PFN_xrEndFrame)(XrSession, const XrFrameEndInfo*);
    static PFN_xrEndFrame func = get_xr_function<PFN_xrEndFrame>("xrEndFrame");
    
    if (func) {
        LOGI("Calling real xrEndFrame");
        return func(session, frameEndInfo);
    } else {
        LOGE("Falling back to stub xrEndFrame - rendered %d layers", frameEndInfo->layerCount);
        return XR_SUCCESS;
    }
}

XrResult xrDestroySpace(XrSpace space) {
    typedef XrResult (*PFN_xrDestroySpace)(XrSpace);
    static PFN_xrDestroySpace func = get_xr_function<PFN_xrDestroySpace>("xrDestroySpace");
    
    if (func) {
        LOGI("Calling real xrDestroySpace");
        return func(space);
    } else {
        LOGE("Falling back to stub xrDestroySpace");
        return XR_SUCCESS;
    }
}

XrResult xrDestroySwapchain(XrSwapchain swapchain) {
    typedef XrResult (*PFN_xrDestroySwapchain)(XrSwapchain);
    static PFN_xrDestroySwapchain func = get_xr_function<PFN_xrDestroySwapchain>("xrDestroySwapchain");
    
    if (func) {
        LOGI("Calling real xrDestroySwapchain");
        return func(swapchain);
    } else {
        LOGE("Falling back to stub xrDestroySwapchain");
        return XR_SUCCESS;
    }
}

XrResult xrDestroySession(XrSession session) {
    typedef XrResult (*PFN_xrDestroySession)(XrSession);
    static PFN_xrDestroySession func = get_xr_function<PFN_xrDestroySession>("xrDestroySession");
    
    if (func) {
        LOGI("Calling real xrDestroySession");
        return func(session);
    } else {
        LOGE("Falling back to stub xrDestroySession");
        return XR_SUCCESS;
    }
}

XrResult xrDestroyInstance(XrInstance instance) {
    typedef XrResult (*PFN_xrDestroyInstance)(XrInstance);
    static PFN_xrDestroyInstance func = get_xr_function<PFN_xrDestroyInstance>("xrDestroyInstance");
    
    if (func) {
        LOGI("Calling real xrDestroyInstance");
        XrResult result = func(instance);
        
        // Clean up our dynamic library handle when we destroy the instance
        if (openxr_handle) {
            dlclose(openxr_handle);
            openxr_handle = NULL;
            runtime_initialized = false;
            LOGI("Unloaded Monado OpenXR runtime");
        }
        
        return result;
    } else {
        LOGE("Falling back to stub xrDestroyInstance");
        return XR_SUCCESS;
    }
}

} // extern "C"
