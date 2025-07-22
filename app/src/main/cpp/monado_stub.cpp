#include "monado_stub.h"
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MonadoStub", __VA_ARGS__)

// Stub implementations for OpenXR functions when Monado isn't available
extern "C" {

XrResult xrCreateInstance(const XrInstanceCreateInfo* createInfo, XrInstance* instance) {
    LOGI("STUB: xrCreateInstance called");
    *instance = (XrInstance)0x12345678; // Fake handle
    return XR_SUCCESS;
}

XrResult xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) {
    LOGI("STUB: xrGetSystem called");
    *systemId = 1; // Fake system ID
    return XR_SUCCESS;
}

XrResult xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) {
    LOGI("STUB: xrCreateSession called");
    *session = (XrSession)0x87654321; // Fake handle
    return XR_SUCCESS;
}

XrResult xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space) {
    LOGI("STUB: xrCreateReferenceSpace called");
    *space = (XrSpace)0x11223344; // Fake handle
    return XR_SUCCESS;
}

XrResult xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData) {
    // Return no events available
    return XR_EVENT_UNAVAILABLE;
}

XrResult xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) {
    LOGI("STUB: xrBeginSession called");
    return XR_SUCCESS;
}

XrResult xrEndSession(XrSession session) {
    LOGI("STUB: xrEndSession called");
    return XR_SUCCESS;
}

XrResult xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState) {
    LOGI("STUB: xrWaitFrame called");
    frameState->shouldRender = XR_TRUE;
    frameState->predictedDisplayTime = 16666666; // ~60fps
    return XR_SUCCESS;
}

XrResult xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo) {
    LOGI("STUB: xrBeginFrame called");
    return XR_SUCCESS;
}

XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) {
    LOGI("STUB: xrEndFrame called - rendered %d layers", frameEndInfo->layerCount);
    return XR_SUCCESS;
}

XrResult xrDestroySpace(XrSpace space) {
    LOGI("STUB: xrDestroySpace called");
    return XR_SUCCESS;
}

XrResult xrDestroySwapchain(XrSwapchain swapchain) {
    LOGI("STUB: xrDestroySwapchain called");
    return XR_SUCCESS;
}

XrResult xrDestroySession(XrSession session) {
    LOGI("STUB: xrDestroySession called");
    return XR_SUCCESS;
}

XrResult xrDestroyInstance(XrInstance instance) {
    LOGI("STUB: xrDestroyInstance called");
    return XR_SUCCESS;
}

} // extern "C"
