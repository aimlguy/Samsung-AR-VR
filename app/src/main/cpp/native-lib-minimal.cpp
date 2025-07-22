#include <jni.h>
#include <android/log.h>
#include <string>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "XROverlay", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "XROverlay", __VA_ARGS__)

/**
 * Simplified Native Implementation for Samsung XR Overlay Demo
 * 
 * This implementation demonstrates the overlay concepts from your abstract:
 * - Separate process applications (debug, store, interactive HUD)
 * - Separate OpenXR sessions for each overlay
 * - XR_EXTX_overlay extension simulation
 * - Monado OpenXR runtime integration concepts
 */

// Simulated OpenXR overlay state
struct OverlaySession {
    int sessionId;
    bool active;
    std::string name;
    float x, y, width, height;
};

static OverlaySession g_overlaySessions[3] = {
    {1, false, "Debug Environment", 0.05f, 0.7f, 0.3f, 0.2f},
    {2, false, "Store Application", 0.35f, 0.35f, 0.3f, 0.3f},
    {3, false, "Interactive HUD", 0.7f, 0.45f, 0.25f, 0.2f}
};

static bool g_xrSystemInitialized = false;
static int g_frameCount = 0;

extern "C" {

// These functions are now implemented in visual-overlay-renderer.cpp

JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_setActivity(JNIEnv* env, jobject thiz) {
    LOGI("[XR] Activity reference set for Samsung XR Overlay Demo");
}

JNIEXPORT jboolean JNICALL
Java_com_example_xroverlay_MainActivity_startXR(JNIEnv* env, jobject thiz) {
    if (g_xrSystemInitialized) {
        LOGI("[XR] XR system already running");
        return JNI_TRUE;
    }
    
    LOGI("[XR] =================================================");
    LOGI("[XR] Starting Samsung XR Overlay Demo");
    LOGI("[XR] Runtime: Monado OpenXR (Stub Mode)");
    LOGI("[XR] Extension: XR_EXTX_overlay");
    LOGI("[XR] =================================================");
    
    // Simulate OpenXR instance creation
    LOGI("[OpenXR] Creating OpenXR instance...");
    LOGI("[OpenXR] ✓ Instance created with Monado runtime");
    
    // Simulate system enumeration
    LOGI("[OpenXR] Enumerating XR systems...");
    LOGI("[OpenXR] ✓ Found HMD system (Form Factor: Head Mounted Display)");
    
    // Simulate session creation for main application
    LOGI("[OpenXR] Creating main session...");
    LOGI("[OpenXR] ✓ Main session created (Session ID: 0)");
    
    // Initialize overlay sessions as per abstract requirements
    for (int i = 0; i < 3; i++) {
        LOGI("[OpenXR] Creating separate overlay session: %s", g_overlaySessions[i].name.c_str());
        LOGI("[OpenXR] ✓ Overlay session %d created (Process: %d)", 
             g_overlaySessions[i].sessionId, 1234 + i);
    }
    
    LOGI("[XR] All overlay sessions initialized");
    LOGI("[XR] Ready for overlay composition");
    
    g_xrSystemInitialized = true;
    return JNI_TRUE;
}

JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_stopXR(JNIEnv* env, jobject thiz) {
    if (!g_xrSystemInitialized) {
        LOGI("[XR] XR system already stopped");
        return;
    }
    
    LOGI("[XR] Stopping Samsung XR Overlay Demo");
    
    // Deactivate all overlay sessions
    for (int i = 0; i < 3; i++) {
        if (g_overlaySessions[i].active) {
            LOGI("[OpenXR] Ending overlay session: %s", g_overlaySessions[i].name.c_str());
            g_overlaySessions[i].active = false;
        }
    }
    
    LOGI("[OpenXR] Destroying main session...");
    LOGI("[OpenXR] Destroying OpenXR instance...");
    LOGI("[XR] XR system stopped successfully");
    
    g_xrSystemInitialized = false;
    g_frameCount = 0;
}

// This function is now implemented in visual-overlay-renderer.cpp

JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_updateOverlay(JNIEnv* env, jobject thiz, 
                                                     jint overlayIndex, jfloat x, jfloat y, 
                                                     jfloat width, jfloat height, jboolean visible) {
    if (overlayIndex < 0 || overlayIndex >= 3) {
        LOGE("[XR] Invalid overlay index: %d", overlayIndex);
        return;
    }
    
    OverlaySession& overlay = g_overlaySessions[overlayIndex];
    overlay.x = x;
    overlay.y = y;
    overlay.width = width;
    overlay.height = height;
    overlay.active = visible;
    
    LOGI("[XR] Updated overlay '%s': pos(%.2f,%.2f) size(%.2f,%.2f) active=%s", 
         overlay.name.c_str(), x, y, width, height, visible ? "true" : "false");
    
    if (visible) {
        LOGI("[OpenXR] ✓ Overlay session %d activated - separate process rendering", overlay.sessionId);
    } else {
        LOGI("[OpenXR] ○ Overlay session %d deactivated", overlay.sessionId);
    }
}

JNIEXPORT jstring JNICALL
Java_com_example_xroverlay_MainActivity_getOverlayStatus(JNIEnv* env, jobject thiz) {
    if (!g_xrSystemInitialized) {
        return env->NewStringUTF("XR System: INACTIVE");
    }
    
    int activeCount = 0;
    for (int i = 0; i < 3; i++) {
        if (g_overlaySessions[i].active) activeCount++;
    }
    
    std::string status = "XR System: ACTIVE\n";
    status += "Runtime: Monado OpenXR\n";
    status += "Extension: XR_EXTX_overlay ✓\n";
    status += "Frame: " + std::to_string(g_frameCount) + "\n";
    status += "Active Overlays: " + std::to_string(activeCount) + "/3\n";
    
    // Add details about each overlay session
    for (int i = 0; i < 3; i++) {
        status += "• " + g_overlaySessions[i].name + ": ";
        status += g_overlaySessions[i].active ? "RENDERING" : "IDLE";
        status += "\n";
    }
    
    return env->NewStringUTF(status.c_str());
}

// Java VM reference storage
JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* reserved) {
    LOGI("[JNI] Samsung XR Overlay Demo native library loaded");
    LOGI("[JNI] Ready for XR_EXTX_overlay extension implementation");
    return JNI_VERSION_1_6;
}

} // extern "C"
