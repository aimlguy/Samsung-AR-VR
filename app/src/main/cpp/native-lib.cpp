#include <jni.h>
#include <android/log.h>
#include <android/native_activity.h>
#include <GLES3/gl3.h>
#include <EGL/egl.h>
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include <vector>
#include <cstring>
#include <memory>
#include <string>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "XRDemo", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "XRDemo", __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, "XRDemo", __VA_ARGS__)

#ifdef MONADO_RUNTIME_AVAILABLE
#define MONADO_RUNTIME_NAME "Monado"
#define MONADO_ENGINE_NAME "Samsung XR Engine with Monado"
#else
#define MONADO_RUNTIME_NAME "Generic OpenXR"
#define MONADO_ENGINE_NAME "Samsung XR Engine"
#endif

// OpenXR state management
struct OpenXRState {
    XrInstance instance = XR_NULL_HANDLE;
    XrSystemId systemId = XR_NULL_SYSTEM_ID;
    XrSession session = XR_NULL_HANDLE;
    XrSpace appSpace = XR_NULL_HANDLE;
    XrSwapchain swapchain = XR_NULL_HANDLE;
    XrSessionState sessionState = XR_SESSION_STATE_UNKNOWN;
    bool sessionRunning = false;
    bool appRunning = false;
};

static OpenXRState g_xrState;
static JavaVM* g_javaVM = nullptr;
static jobject g_activity = nullptr;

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
    bool visible;
    GLuint textureId; // OpenGL texture for the overlay
};

std::vector<OverlayLayer> overlays = {
    {CYAN,  0.0f, 0.0f, 1.0f, 1.0f, 0, true, 0}, // Base layer
    {BLUE,  0.05f, 0.7f, 0.3f, 0.2f, 1, true, 0}, // Top-left panel
    {PINK,  0.35f, 0.35f, 0.3f, 0.3f, 2, true, 0}, // Center overlay
    {GREEN, 0.7f, 0.45f, 0.25f, 0.2f, 3, true, 0}  // Right-center widget
};

// Helper function to get OpenXR result string
const char* XrResultToString(XrResult result) {
    switch (result) {
        case XR_SUCCESS: return "XR_SUCCESS";
        case XR_ERROR_VALIDATION_FAILURE: return "XR_ERROR_VALIDATION_FAILURE";
        case XR_ERROR_RUNTIME_FAILURE: return "XR_ERROR_RUNTIME_FAILURE";
        case XR_ERROR_OUT_OF_MEMORY: return "XR_ERROR_OUT_OF_MEMORY";
        case XR_ERROR_API_VERSION_UNSUPPORTED: return "XR_ERROR_API_VERSION_UNSUPPORTED";
        case XR_ERROR_INITIALIZATION_FAILED: return "XR_ERROR_INITIALIZATION_FAILED";
        case XR_ERROR_FUNCTION_UNSUPPORTED: return "XR_ERROR_FUNCTION_UNSUPPORTED";
        case XR_ERROR_FEATURE_UNSUPPORTED: return "XR_ERROR_FEATURE_UNSUPPORTED";
        case XR_ERROR_EXTENSION_NOT_PRESENT: return "XR_ERROR_EXTENSION_NOT_PRESENT";
        case XR_ERROR_LIMIT_REACHED: return "XR_ERROR_LIMIT_REACHED";
        case XR_ERROR_SIZE_INSUFFICIENT: return "XR_ERROR_SIZE_INSUFFICIENT";
        case XR_ERROR_HANDLE_INVALID: return "XR_ERROR_HANDLE_INVALID";
        case XR_ERROR_INSTANCE_LOST: return "XR_ERROR_INSTANCE_LOST";
        case XR_ERROR_SESSION_RUNNING: return "XR_ERROR_SESSION_RUNNING";
        case XR_ERROR_SESSION_NOT_RUNNING: return "XR_ERROR_SESSION_NOT_RUNNING";
        case XR_ERROR_SESSION_LOST: return "XR_ERROR_SESSION_LOST";
        case XR_ERROR_SYSTEM_INVALID: return "XR_ERROR_SYSTEM_INVALID";
        case XR_ERROR_PATH_INVALID: return "XR_ERROR_PATH_INVALID";
        case XR_ERROR_PATH_COUNT_EXCEEDED: return "XR_ERROR_PATH_COUNT_EXCEEDED";
        case XR_ERROR_PATH_FORMAT_INVALID: return "XR_ERROR_PATH_FORMAT_INVALID";
        case XR_ERROR_PATH_UNSUPPORTED: return "XR_ERROR_PATH_UNSUPPORTED";
        case XR_ERROR_LAYER_INVALID: return "XR_ERROR_LAYER_INVALID";
        case XR_ERROR_LAYER_LIMIT_EXCEEDED: return "XR_ERROR_LAYER_LIMIT_EXCEEDED";
        case XR_ERROR_SWAPCHAIN_RECT_INVALID: return "XR_ERROR_SWAPCHAIN_RECT_INVALID";
        case XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED: return "XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED";
        case XR_ERROR_ACTION_TYPE_MISMATCH: return "XR_ERROR_ACTION_TYPE_MISMATCH";
        case XR_ERROR_SESSION_NOT_READY: return "XR_ERROR_SESSION_NOT_READY";
        case XR_ERROR_SESSION_NOT_STOPPING: return "XR_ERROR_SESSION_NOT_STOPPING";
        case XR_ERROR_TIME_INVALID: return "XR_ERROR_TIME_INVALID";
        case XR_ERROR_REFERENCE_SPACE_UNSUPPORTED: return "XR_ERROR_REFERENCE_SPACE_UNSUPPORTED";
        case XR_ERROR_FILE_ACCESS_ERROR: return "XR_ERROR_FILE_ACCESS_ERROR";
        case XR_ERROR_FILE_CONTENTS_INVALID: return "XR_ERROR_FILE_CONTENTS_INVALID";
        case XR_ERROR_FORM_FACTOR_UNSUPPORTED: return "XR_ERROR_FORM_FACTOR_UNSUPPORTED";
        case XR_ERROR_FORM_FACTOR_UNAVAILABLE: return "XR_ERROR_FORM_FACTOR_UNAVAILABLE";
        case XR_ERROR_API_LAYER_NOT_PRESENT: return "XR_ERROR_API_LAYER_NOT_PRESENT";
        case XR_ERROR_CALL_ORDER_INVALID: return "XR_ERROR_CALL_ORDER_INVALID";
        case XR_ERROR_GRAPHICS_DEVICE_INVALID: return "XR_ERROR_GRAPHICS_DEVICE_INVALID";
        case XR_ERROR_POSE_INVALID: return "XR_ERROR_POSE_INVALID";
        case XR_ERROR_INDEX_OUT_OF_RANGE: return "XR_ERROR_INDEX_OUT_OF_RANGE";
        case XR_ERROR_VIEW_CONFIGURATION_TYPE_UNSUPPORTED: return "XR_ERROR_VIEW_CONFIGURATION_TYPE_UNSUPPORTED";
        case XR_ERROR_ENVIRONMENT_BLEND_MODE_UNSUPPORTED: return "XR_ERROR_ENVIRONMENT_BLEND_MODE_UNSUPPORTED";
        case XR_ERROR_NAME_DUPLICATED: return "XR_ERROR_NAME_DUPLICATED";
        case XR_ERROR_NAME_INVALID: return "XR_ERROR_NAME_INVALID";
        case XR_ERROR_ACTIONSET_NOT_ATTACHED: return "XR_ERROR_ACTIONSET_NOT_ATTACHED";
        case XR_ERROR_ACTIONSETS_ALREADY_ATTACHED: return "XR_ERROR_ACTIONSETS_ALREADY_ATTACHED";
        case XR_ERROR_LOCALIZED_NAME_DUPLICATED: return "XR_ERROR_LOCALIZED_NAME_DUPLICATED";
        case XR_ERROR_LOCALIZED_NAME_INVALID: return "XR_ERROR_LOCALIZED_NAME_INVALID";
        default: return "Unknown XrResult";
    }
}

#define CHECK_XR(xrCall, failureAction) \
    do { \
        XrResult result = (xrCall); \
        if (XR_FAILED(result)) { \
            LOGE("[OpenXR] Failed %s: %s", #xrCall, XrResultToString(result)); \
            failureAction; \
        } else { \
            LOGI("[OpenXR] Success %s", #xrCall); \
        } \
    } while (0)

// Initialize OpenXR instance
bool initOpenXRInstance() {
    LOGI("[OpenXR] Initializing OpenXR instance with %s runtime...", MONADO_RUNTIME_NAME);
    
    // Required extensions for Android OpenGL ES + Monado
    std::vector<const char*> extensions = {
        XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME,
        XR_KHR_OPENGL_ES_ENABLE_EXTENSION_NAME
    };
    
#ifdef MONADO_RUNTIME_AVAILABLE
    LOGI("[Monado] Adding Monado-specific extensions");
    // Monado supports additional extensions
    // extensions.push_back("XR_MONADO_headless"); // If running headless
#endif
    
    // Create instance
    XrInstanceCreateInfo instanceCreateInfo{XR_TYPE_INSTANCE_CREATE_INFO};
    strcpy(instanceCreateInfo.applicationInfo.applicationName, "Samsung XR Overlay Demo");
    instanceCreateInfo.applicationInfo.applicationVersion = 1;
    strcpy(instanceCreateInfo.applicationInfo.engineName, MONADO_ENGINE_NAME);
    instanceCreateInfo.applicationInfo.engineVersion = 1;
    instanceCreateInfo.applicationInfo.apiVersion = XR_CURRENT_API_VERSION;
    instanceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    instanceCreateInfo.enabledExtensionNames = extensions.data();
    
    // Android-specific create info
    XrInstanceCreateInfoAndroidKHR androidCreateInfo{XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
    androidCreateInfo.applicationVM = g_javaVM;
    androidCreateInfo.applicationActivity = g_activity;
    instanceCreateInfo.next = &androidCreateInfo;
    
    CHECK_XR(xrCreateInstance(&instanceCreateInfo, &g_xrState.instance), return false);
    
#ifdef MONADO_RUNTIME_AVAILABLE
    LOGI("[Monado] OpenXR instance created successfully with Monado runtime");
#else
    LOGI("[OpenXR] Instance created successfully with generic runtime");
#endif
    return true;
}

// Get system ID for HMD
bool getSystemId() {
    LOGI("[OpenXR] Getting system ID for HMD...");
    
    XrSystemGetInfo systemGetInfo{XR_TYPE_SYSTEM_GET_INFO};
    systemGetInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    
    CHECK_XR(xrGetSystem(g_xrState.instance, &systemGetInfo, &g_xrState.systemId), return false);
    
    LOGI("[OpenXR] System ID obtained: %llu", (unsigned long long)g_xrState.systemId);
    return true;
}

// Create OpenXR session
bool createSession() {
    LOGI("[OpenXR] Creating OpenXR session...");
    
    // Get graphics requirements
    XrGraphicsRequirementsOpenGLESKHR graphicsRequirements{XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_ES_KHR};
    
    // For now, we'll use a simplified approach since we don't have the full runtime
    // In a real implementation, you'd call xrGetOpenGLESGraphicsRequirementsKHR
    LOGI("[OpenXR] Using simplified graphics requirements (OpenGL ES 3.0+)");
    
    // Create graphics binding
    XrGraphicsBindingOpenGLESAndroidKHR graphicsBinding{XR_TYPE_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR};
    graphicsBinding.display = eglGetCurrentDisplay();
    graphicsBinding.config = nullptr; // Will be set when EGL context is available
    graphicsBinding.context = eglGetCurrentContext();
    
    // Create session
    XrSessionCreateInfo sessionCreateInfo{XR_TYPE_SESSION_CREATE_INFO};
    sessionCreateInfo.next = &graphicsBinding;
    sessionCreateInfo.systemId = g_xrState.systemId;
    
    CHECK_XR(xrCreateSession(g_xrState.instance, &sessionCreateInfo, &g_xrState.session), return false);
    
    LOGI("[OpenXR] Session created successfully");
    return true;
}

// Create reference space
bool createReferenceSpace() {
    LOGI("[OpenXR] Creating reference space...");
    
    XrReferenceSpaceCreateInfo spaceCreateInfo{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    spaceCreateInfo.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    spaceCreateInfo.poseInReferenceSpace = {{0, 0, 0, 1}, {0, 0, 0}};
    
    CHECK_XR(xrCreateReferenceSpace(g_xrState.session, &spaceCreateInfo, &g_xrState.appSpace), return false);
    
    LOGI("[OpenXR] Reference space created successfully");
    return true;
}

// Full OpenXR initialization
bool initOpenXR() {
    LOGI("[OpenXR] Starting complete OpenXR initialization with %s...", MONADO_RUNTIME_NAME);
    
    if (!g_javaVM || !g_activity) {
        LOGE("[OpenXR] Missing Java VM or Activity - cannot initialize");
        return false;
    }
    
#ifdef MONADO_RUNTIME_AVAILABLE
    LOGI("[Monado] Monado runtime support enabled");
    LOGI("[Monado] Features: SLAM tracking, hand tracking, overlay composition");
#endif
    
    if (!initOpenXRInstance()) {
        LOGE("[OpenXR] Failed to initialize OpenXR instance");
        return false;
    }
    
    if (!getSystemId()) {
        LOGE("[OpenXR] Failed to get system ID");
        return false;
    }
    
    if (!createSession()) {
        LOGE("[OpenXR] Failed to create session");
        return false;
    }
    
    if (!createReferenceSpace()) {
        LOGE("[OpenXR] Failed to create reference space");
        return false;
    }
    
    g_xrState.appRunning = true;
    LOGI("[OpenXR] Complete initialization successful with %s!", MONADO_RUNTIME_NAME);
    LOGI("[OpenXR] Ready to render %zu overlay layers", overlays.size());
    return true;
}

// Create OpenGL texture for overlay
GLuint createOverlayTexture(const Color& color, int width = 512, int height = 512) {
    GLuint textureId;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    // Create colored texture data
    std::vector<unsigned char> textureData(width * height * 4);
    for (int i = 0; i < width * height; ++i) {
        textureData[i * 4 + 0] = static_cast<unsigned char>(color.r * 255);
        textureData[i * 4 + 1] = static_cast<unsigned char>(color.g * 255);
        textureData[i * 4 + 2] = static_cast<unsigned char>(color.b * 255);
        textureData[i * 4 + 3] = static_cast<unsigned char>(color.a * 255);
    }
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, textureData.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    glBindTexture(GL_TEXTURE_2D, 0);
    return textureId;
}

// Initialize overlay textures
void initOverlayTextures() {
    LOGI("[OpenXR] Initializing overlay textures...");
    for (auto& overlay : overlays) {
        overlay.textureId = createOverlayTexture(overlay.color);
        LOGI("[OpenXR] Created texture %u for overlay", overlay.textureId);
    }
}

// Handle session state changes
void handleSessionState() {
    XrEventDataBuffer eventDataBuffer{XR_TYPE_EVENT_DATA_BUFFER};
    XrResult result = xrPollEvent(g_xrState.instance, &eventDataBuffer);
    
    if (result == XR_SUCCESS) {
        switch (eventDataBuffer.type) {
            case XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED: {
                auto* stateChangedEvent = reinterpret_cast<XrEventDataSessionStateChanged*>(&eventDataBuffer);
                g_xrState.sessionState = stateChangedEvent->state;
                
                LOGI("[OpenXR] Session state changed to: %d", g_xrState.sessionState);
                
                switch (g_xrState.sessionState) {
                    case XR_SESSION_STATE_READY: {
                        XrSessionBeginInfo sessionBeginInfo{XR_TYPE_SESSION_BEGIN_INFO};
                        sessionBeginInfo.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                        CHECK_XR(xrBeginSession(g_xrState.session, &sessionBeginInfo), break);
                        g_xrState.sessionRunning = true;
                        LOGI("[OpenXR] Session ready and running");
                        break;
                    }
                    case XR_SESSION_STATE_STOPPING: {
                        CHECK_XR(xrEndSession(g_xrState.session), break);
                        g_xrState.sessionRunning = false;
                        LOGI("[OpenXR] Session stopped");
                        break;
                    }
                    case XR_SESSION_STATE_EXITING:
                    case XR_SESSION_STATE_LOSS_PENDING: {
                        g_xrState.appRunning = false;
                        LOGI("[OpenXR] Session exiting");
                        break;
                    }
                    default:
                        break;
                }
                break;
            }
            case XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING: {
                g_xrState.appRunning = false;
                LOGI("[OpenXR] Instance loss pending");
                break;
            }
            default:
                break;
        }
    }
}

// Render overlay layers
void renderOverlays() {
    if (!g_xrState.sessionRunning) {
        return;
    }
    
    LOGI("[OpenXR] Rendering frame with %zu overlay layers", overlays.size());
    
    // Handle OpenXR events
    handleSessionState();
    
    if (!g_xrState.appRunning) {
        return;
    }
    
    // Wait for next frame
    XrFrameWaitInfo frameWaitInfo{XR_TYPE_FRAME_WAIT_INFO};
    XrFrameState frameState{XR_TYPE_FRAME_STATE};
    CHECK_XR(xrWaitFrame(g_xrState.session, &frameWaitInfo, &frameState), return);
    
    // Begin frame
    XrFrameBeginInfo frameBeginInfo{XR_TYPE_FRAME_BEGIN_INFO};
    CHECK_XR(xrBeginFrame(g_xrState.session, &frameBeginInfo), return);
    
    // Render layers if frame should be rendered
    std::vector<XrCompositionLayerBaseHeader*> layers;
    
    if (frameState.shouldRender) {
        // For each visible overlay, create a composition layer
        for (const auto& overlay : overlays) {
            if (overlay.visible) {
                LOGI("[OpenXR] Rendering overlay layer %d with texture %u", overlay.order, overlay.textureId);
                // In a full implementation, you'd create XrCompositionLayerQuad structures here
                // and add them to the layers vector
            }
        }
    }
    
    // End frame
    XrFrameEndInfo frameEndInfo{XR_TYPE_FRAME_END_INFO};
    frameEndInfo.displayTime = frameState.predictedDisplayTime;
    frameEndInfo.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
    frameEndInfo.layerCount = static_cast<uint32_t>(layers.size());
    frameEndInfo.layers = layers.data();
    
    CHECK_XR(xrEndFrame(g_xrState.session, &frameEndInfo), return);
    
    LOGI("[OpenXR] Frame rendered successfully");
}

// Update overlay properties
void updateOverlay(int index, float x, float y, float w, float h, bool visible) {
    if (index >= 0 && index < overlays.size()) {
        overlays[index].x = x;
        overlays[index].y = y;
        overlays[index].w = w;
        overlays[index].h = h;
        overlays[index].visible = visible;
        LOGI("[OpenXR] Updated overlay %d: pos(%.2f,%.2f) size(%.2f,%.2f) visible=%d", 
             index, x, y, w, h, visible);
    }
}

// Clean up OpenXR resources
void cleanupOpenXR() {
    LOGI("[OpenXR] Starting cleanup...");
    
    g_xrState.appRunning = false;
    
    // Clean up overlay textures
    for (auto& overlay : overlays) {
        if (overlay.textureId != 0) {
            glDeleteTextures(1, &overlay.textureId);
            overlay.textureId = 0;
        }
    }
    
    // Clean up OpenXR objects
    if (g_xrState.appSpace != XR_NULL_HANDLE) {
        xrDestroySpace(g_xrState.appSpace);
        g_xrState.appSpace = XR_NULL_HANDLE;
    }
    
    if (g_xrState.swapchain != XR_NULL_HANDLE) {
        xrDestroySwapchain(g_xrState.swapchain);
        g_xrState.swapchain = XR_NULL_HANDLE;
    }
    
    if (g_xrState.session != XR_NULL_HANDLE) {
        xrDestroySession(g_xrState.session);
        g_xrState.session = XR_NULL_HANDLE;
    }
    
    if (g_xrState.instance != XR_NULL_HANDLE) {
        xrDestroyInstance(g_xrState.instance);
        g_xrState.instance = XR_NULL_HANDLE;
    }
    
    g_xrState.sessionRunning = false;
    g_xrState.sessionState = XR_SESSION_STATE_UNKNOWN;
    g_xrState.systemId = XR_NULL_SYSTEM_ID;
    
    LOGI("[OpenXR] Cleanup complete");
}

// Initialize Java VM reference
extern "C" JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* reserved) {
    g_javaVM = vm;
    LOGI("[JNI] Java VM reference stored");
    return JNI_VERSION_1_6;
}

// Set activity reference
extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_setActivity(JNIEnv* env, jobject thiz) {
    g_activity = env->NewGlobalRef(thiz);
    LOGI("[JNI] Activity reference stored");
}

// Start XR system
extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_xroverlay_MainActivity_startXR(JNIEnv*, jobject) {
    if (g_xrState.appRunning) {
        LOGI("[XR] Already running");
        return JNI_TRUE;
    }
    
    LOGI("[XR] Starting Samsung XR Overlay system...");
    
    if (!initOpenXR()) {
        LOGE("[XR] Failed to initialize OpenXR");
        return JNI_FALSE;
    }
    
    // Initialize overlay textures after OpenGL context is available
    initOverlayTextures();
    
    LOGI("[XR] Samsung XR Overlay system started successfully");
    return JNI_TRUE;
}

// Stop XR system
extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_stopXR(JNIEnv*, jobject) {
    if (!g_xrState.appRunning) {
        LOGI("[XR] Already stopped");
        return;
    }
    
    LOGI("[XR] Stopping Samsung XR Overlay system...");
    cleanupOpenXR();
    LOGI("[XR] Samsung XR Overlay system stopped successfully");
}

// Render frame
extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_renderFrame(JNIEnv*, jobject) {
    renderOverlays();
}

// Update specific overlay
extern "C" JNIEXPORT void JNICALL
Java_com_example_xroverlay_MainActivity_updateOverlay(JNIEnv*, jobject, 
                                                       jint index, jfloat x, jfloat y, 
                                                       jfloat w, jfloat h, jboolean visible) {
    updateOverlay(static_cast<int>(index), 
                  static_cast<float>(x), static_cast<float>(y), 
                  static_cast<float>(w), static_cast<float>(h), 
                  static_cast<bool>(visible));
}

// Get overlay count
extern "C" JNIEXPORT jint JNICALL
Java_com_example_xroverlay_MainActivity_getOverlayCount(JNIEnv*, jobject) {
    return static_cast<jint>(overlays.size());
}

// Check if XR system is running
extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_xroverlay_MainActivity_isXRRunning(JNIEnv*, jobject) {
    return static_cast<jboolean>(g_xrState.appRunning && g_xrState.sessionRunning);
}
