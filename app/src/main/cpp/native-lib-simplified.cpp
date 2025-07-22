#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <EGL/egl.h>
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include <vector>
#include <cstring>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "XRDemo", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "XRDemo", __VA_ARGS__)

// Simplified globals
static bool running = false;

// Layer colors (RGBA)
struct Color { float r, g, b, a; };
const Color CYAN  = {0.0f, 1.0f, 1.0f, 1.0f};
const Color BLUE  = {0.0f, 0.0f, 1.0f, 0.7f};
const Color PINK  = {1.0f, 0.0f, 0.7f, 0.7f};
const Color GREEN = {0.0f, 1.0f, 0.0f, 0.7f};

// Overlay session info
struct OverlayLayer {
    Color color;
    float x, y, w, h; // Normalized position/size
    int order;        // Overlay order
};

std::vector<OverlayLayer> overlays = {
    {CYAN,  0.0f, 0.0f, 1.0f, 1.0f, 0}, // Base
    {BLUE,  0.05f, 0.7f, 0.3f, 0.2f, 1}, // Top-left
    {PINK,  0.35f, 0.35f, 0.3f, 0.3f, 2}, // Center
    {GREEN, 0.7f, 0.45f, 0.25f, 0.2f, 3}  // Right-center
};

// Simplified OpenXR initialization (just logs for now)
void initOpenXR() {
    LOGI("[OpenXR] Simplified initialization - headers available");
    LOGI("[OpenXR] XR_CURRENT_API_VERSION: %llu", (unsigned long long)XR_CURRENT_API_VERSION);
    LOGI("[OpenXR] Ready for full OpenXR implementation");
}

// Simplified rendering
void renderOverlays() {
    LOGI("[OpenXR] Rendering %zu overlay layers", overlays.size());
    // TODO: Implement actual OpenGL rendering when full OpenXR runtime is available
}

void cleanupOpenXR() {
    LOGI("[OpenXR] Cleanup complete");
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_startXR(JNIEnv*, jobject) {
    if (running) {
        LOGI("[XR] Already running");
        return;
    }
    running = true;
    LOGI("[XR] Starting XR system...");
    initOpenXR();
    renderOverlays();
    LOGI("[XR] XR system started successfully");
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_stopXR(JNIEnv*, jobject) {
    if (!running) {
        LOGI("[XR] Already stopped");
        return;
    }
    running = false;
    LOGI("[XR] Stopping XR system...");
    cleanupOpenXR();
    LOGI("[XR] XR system stopped successfully");
}
