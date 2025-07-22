#ifndef MONADO_STUB_H
#define MONADO_STUB_H

// Use relative path for better IntelliSense support
#include "openxr/openxr.h"

// Missing XrResult value for event polling
#ifndef XR_EVENT_UNAVAILABLE  
#define XR_EVENT_UNAVAILABLE ((XrResult)1)
#endif

// Stub function declarations
extern "C" {

XrResult xrCreateInstance(const XrInstanceCreateInfo* createInfo, XrInstance* instance);
XrResult xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId);
XrResult xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session);
XrResult xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space);
XrResult xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData);
XrResult xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo);
XrResult xrEndSession(XrSession session);
XrResult xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState);
XrResult xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo);
XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo);
XrResult xrDestroySpace(XrSpace space);
XrResult xrDestroySwapchain(XrSwapchain swapchain);
XrResult xrDestroySession(XrSession session);
XrResult xrDestroyInstance(XrInstance instance);

} // extern "C"

#endif // MONADO_STUB_H
