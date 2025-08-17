#pragma once

#define __BIONIC_CAST_PTHREAD_T 1
#include <cstddef>
#include <jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include "openxr/openxr.h"
#include "openxr/openxr_platform.h"

// Use std::size_t in place of size_t to avoid issues with android/log.h
using size_t = std::size_t;

// OpenXR function declarations
extern "C" {

XrResult JNIEXPORT xrCreateInstance(const XrInstanceCreateInfo* createInfo, XrInstance* instance);
XrResult JNIEXPORT xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId);
XrResult JNIEXPORT xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session);
XrResult JNIEXPORT xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space);
XrResult JNIEXPORT xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo);
XrResult JNIEXPORT xrEndSession(XrSession session);
XrResult JNIEXPORT xrDestroySpace(XrSpace space);
XrResult JNIEXPORT xrDestroySession(XrSession session);
XrResult JNIEXPORT xrDestroyInstance(XrInstance instance);
XrResult JNIEXPORT xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData);
XrResult JNIEXPORT xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState);
XrResult JNIEXPORT xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo);
XrResult JNIEXPORT xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo);
XrResult JNIEXPORT xrDestroySwapchain(XrSwapchain swapchain);
bool JNIEXPORT isUsingRealOpenXRRuntime();

}
