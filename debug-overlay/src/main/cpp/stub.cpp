#include <jni.h>
#include <string>
#include <android/log.h>

#define LOG_TAG "DebugOverlay"

extern "C" JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* reserved) {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Debug Overlay Native Library Loaded");
    return JNI_VERSION_1_6;
}
