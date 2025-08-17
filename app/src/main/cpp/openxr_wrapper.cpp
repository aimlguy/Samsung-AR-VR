#include "openxr_wrapper.h"

extern "C" {

XrResult JNIEXPORT xrCreateInstance(const XrInstanceCreateInfo* createInfo, XrInstance* instance) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrCreateInstance called");
    *instance = (XrInstance)1;  // Dummy value
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrGetSystem called");
    *systemId = 1;  // Dummy value
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrCreateSession called");
    *session = (XrSession)1;  // Dummy value
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrCreateReferenceSpace called");
    *space = (XrSpace)1;  // Dummy value
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrBeginSession called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrEndSession(XrSession session) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrEndSession called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrDestroySpace(XrSpace space) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrDestroySpace called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrDestroySession(XrSession session) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrDestroySession called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrDestroyInstance(XrInstance instance) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrDestroyInstance called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrPollEvent called");
    return XR_EVENT_UNAVAILABLE;
}

XrResult JNIEXPORT xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrWaitFrame called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrBeginFrame called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrEndFrame called");
    return XR_SUCCESS;
}

XrResult JNIEXPORT xrDestroySwapchain(XrSwapchain swapchain) {
    __android_log_print(ANDROID_LOG_INFO, "OpenXRWrapper", "Stub xrDestroySwapchain called");
    return XR_SUCCESS;
}

bool JNIEXPORT isUsingRealOpenXRRuntime() {
    return false;  // Always return false since these are stubs
}

}
