#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <EGL/egl.h>
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include <string>
#include <memory>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "DebugOverlay", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "DebugOverlay", __VA_ARGS__)

/**
 * Debug Overlay Native Implementation
 * 
 * This implements a separate OpenXR session for the debug overlay application
 * as per the abstract requirements: "execute in a separate process, create a 
 * separate session, generate separate content"
 */

// OpenXR state for debug overlay session
struct DebugOverlayState {
    XrInstance instance = XR_NULL_HANDLE;
    XrSession session = XR_NULL_HANDLE;
    XrSpace appSpace = XR_NULL_HANDLE;
    XrSystemId systemId = XR_NULL_SYSTEM_ID;
    bool sessionRunning = false;
    
    // Debug overlay specific data
    uint64_t frameCount = 0;
    float debugData[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};

static std::unique_ptr<DebugOverlayState> g_debugState;

// Helper function to convert XrResult to string
const char* XrResultToString(XrResult result) {
    switch (result) {
        case XR_SUCCESS: return "XR_SUCCESS";
        case XR_ERROR_VALIDATION_FAILURE: return "XR_ERROR_VALIDATION_FAILURE";
        case XR_ERROR_RUNTIME_FAILURE: return "XR_ERROR_RUNTIME_FAILURE";
        case XR_ERROR_OUT_OF_MEMORY: return "XR_ERROR_OUT_OF_MEMORY";
        case XR_ERROR_API_VERSION_UNSUPPORTED: return "XR_ERROR_API_VERSION_UNSUPPORTED";
        case XR_ERROR_INITIALIZATION_FAILED: return "XR_ERROR_INITIALIZATION_FAILED";
        default: return "UNKNOWN_XR_RESULT";
    }
}

// Check OpenXR result macro
#define CHECK_XR(xrCall, failureAction) \
    do { \
        XrResult result = (xrCall); \
        if (XR_FAILED(result)) { \
            LOGE("[DebugOverlay] Failed %s: %s", #xrCall, XrResultToString(result)); \
            failureAction; \
        } else { \
            LOGI("[DebugOverlay] Success %s", #xrCall); \
        } \
    } while (0)

extern "C" {

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_initializeDebugOverlay(JNIEnv *env, jobject thiz) {
    LOGI("Initializing Debug Overlay - Separate OpenXR Session");
    
    g_debugState = std::make_unique<DebugOverlayState>();
    
    // Create OpenXR instance for debug overlay
    XrInstanceCreateInfo createInfo{XR_TYPE_INSTANCE_CREATE_INFO};
    strcpy(createInfo.applicationInfo.applicationName, "Debug Overlay");
    createInfo.applicationInfo.applicationVersion = 1;
    strcpy(createInfo.applicationInfo.engineName, "Samsung XR Overlay Engine");
    createInfo.applicationInfo.engineVersion = 1;
    createInfo.applicationInfo.apiVersion = XR_CURRENT_API_VERSION;
    
    // Enable overlay extension
    const char* extensions[] = {"XR_EXTX_overlay"};
    createInfo.enabledExtensionCount = 1;
    createInfo.enabledExtensionNames = extensions;
    
    CHECK_XR(xrCreateInstance(&createInfo, &g_debugState->instance), return);
    
    // Get system ID
    XrSystemGetInfo systemInfo{XR_TYPE_SYSTEM_GET_INFO};
    systemInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    CHECK_XR(xrGetSystem(g_debugState->instance, &systemInfo, &g_debugState->systemId), return);
    
    LOGI("Debug Overlay initialized successfully - Separate process session created");
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_startDebugOverlaySession(JNIEnv *env, jobject thiz) {
    if (!g_debugState || g_debugState->instance == XR_NULL_HANDLE) {
        LOGE("Debug overlay not initialized");
        return;
    }
    
    LOGI("Starting Debug Overlay Session");
    
    // Create session for debug overlay
    XrSessionCreateInfo sessionInfo{XR_TYPE_SESSION_CREATE_INFO};
    sessionInfo.systemId = g_debugState->systemId;
    
    CHECK_XR(xrCreateSession(g_debugState->instance, &sessionInfo, &g_debugState->session), return);
    
    // Create reference space
    XrReferenceSpaceCreateInfo spaceInfo{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    spaceInfo.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    spaceInfo.poseInReferenceSpace = {{0,0,0,1}, {0,0,0}};
    
    CHECK_XR(xrCreateReferenceSpace(g_debugState->session, &spaceInfo, &g_debugState->appSpace), return);
    
    // Begin session
    XrSessionBeginInfo beginInfo{XR_TYPE_SESSION_BEGIN_INFO};
    beginInfo.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
    
    CHECK_XR(xrBeginSession(g_debugState->session, &beginInfo), return);
    
    g_debugState->sessionRunning = true;
    LOGI("Debug Overlay Session started successfully");
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_pauseDebugOverlaySession(JNIEnv *env, jobject thiz) {
    if (!g_debugState || !g_debugState->sessionRunning) {
        return;
    }
    
    LOGI("Pausing Debug Overlay Session");
    CHECK_XR(xrEndSession(g_debugState->session), /* continue */);
    g_debugState->sessionRunning = false;
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_destroyDebugOverlaySession(JNIEnv *env, jobject thiz) {
    if (!g_debugState) {
        return;
    }
    
    LOGI("Destroying Debug Overlay Session");
    
    if (g_debugState->sessionRunning) {
        xrEndSession(g_debugState->session);
    }
    
    if (g_debugState->appSpace != XR_NULL_HANDLE) {
        xrDestroySpace(g_debugState->appSpace);
    }
    
    if (g_debugState->session != XR_NULL_HANDLE) {
        xrDestroySession(g_debugState->session);
    }
    
    if (g_debugState->instance != XR_NULL_HANDLE) {
        xrDestroyInstance(g_debugState->instance);
    }
    
    g_debugState.reset();
    LOGI("Debug Overlay destroyed");
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_enableDebugOverlay(JNIEnv *env, jobject thiz) {
    if (!g_debugState || !g_debugState->sessionRunning) {
        LOGE("Debug overlay session not running");
        return;
    }
    
    LOGI("Enabling Debug Overlay Rendering");
    
    // Start rendering debug overlay content
    // This would typically involve:
    // 1. Creating overlay swapchains
    // 2. Setting up debug data collection
    // 3. Beginning frame loop for overlay content
    
    g_debugState->frameCount = 0;
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_disableDebugOverlay(JNIEnv *env, jobject thiz) {
    LOGI("Disabling Debug Overlay Rendering");
    
    // Stop rendering overlay content while keeping session alive
}

JNIEXPORT jstring JNICALL
Java_com_example_xroverlay_debug_DebugOverlayActivity_getDebugInfo(JNIEnv *env, jobject thiz) {
    if (!g_debugState) {
        return env->NewStringUTF("Debug overlay not initialized");
    }
    
    std::string info = "Debug Overlay Status:\n";
    info += "Process: Separate Process (PID: " + std::to_string(getpid()) + ")\n";
    info += "Session: " + std::string(g_debugState->sessionRunning ? "RUNNING" : "STOPPED") + "\n";
    info += "Frames: " + std::to_string(g_debugState->frameCount++) + "\n";
    info += "Instance: " + std::string(g_debugState->instance != XR_NULL_HANDLE ? "VALID" : "INVALID") + "\n";
    
    return env->NewStringUTF(info.c_str());
}

} // extern "C"
