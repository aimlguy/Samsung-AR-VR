# Integrating Monado OpenXR Runtime with Samsung Android Application

This guide explains how to replace the simulated overlay system in the Samsung Android application with the real Monado OpenXR runtime.

## Building Monado for Android

1. Run the `setup_android_sdk.bat` script to:
   - Download and install Android SDK
   - Download and install Android NDK
   - Download Eigen library (required dependency)
   - Build Monado for Android

After running the script, the Monado APK will be located at:
`d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\`

## Integration Steps

### 1. Install the Monado APK on the Samsung device

```
adb install -r d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\openxr_android-outOfProcess-debug.apk
```

### 2. Remove the simulated overlay code from your application

1. Locate and remove the simulated overlay code in your application, which is likely implemented in:
   - Java: `OverlayView.java` or similar
   - C++: `monado_stub.cpp` or similar

### 3. Add the OpenXR headers and Monado library dependency

1. Add the OpenXR headers to your project's include path
2. Add the Monado shared library as a dependency in your build.gradle file

```gradle
dependencies {
    // Other dependencies...
    implementation project(':monado-lib')  // Adjust path as needed
}
```

### 4. Initialize the OpenXR runtime in your application

Replace the simulated overlay code with proper OpenXR initialization:

```cpp
// Include OpenXR headers
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

// Initialize OpenXR
XrInstance instance = XR_NULL_HANDLE;
XrSystemId systemId = XR_NULL_SYSTEM_ID;
XrSession session = XR_NULL_HANDLE;

void initializeOpenXR() {
    // Create an XrInstance
    XrInstanceCreateInfo createInfo = {XR_TYPE_INSTANCE_CREATE_INFO};
    createInfo.applicationInfo.apiVersion = XR_CURRENT_API_VERSION;
    strcpy(createInfo.applicationInfo.applicationName, "Samsung XR App");
    
    XrResult result = xrCreateInstance(&createInfo, &instance);
    if (XR_FAILED(result)) {
        // Handle error
        return;
    }
    
    // Get system ID
    XrSystemGetInfo systemInfo = {XR_TYPE_SYSTEM_GET_INFO};
    systemInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    result = xrGetSystem(instance, &systemInfo, &systemId);
    if (XR_FAILED(result)) {
        // Handle error
        return;
    }
    
    // Create session
    XrSessionCreateInfo sessionInfo = {XR_TYPE_SESSION_CREATE_INFO};
    sessionInfo.systemId = systemId;
    // Add Android-specific session creation info
    
    result = xrCreateSession(instance, &sessionInfo, &session);
    if (XR_FAILED(result)) {
        // Handle error
        return;
    }
}

// Use the overlay extension
void createOverlay() {
    // Use XR_KHR_composition_layer_overlay extension
    // Create overlay layers for your application
}
```

### 5. Update your AndroidManifest.xml

Add the necessary permissions and features for OpenXR:

```xml
<manifest>
    <!-- Add OpenXR intent filters to enable the Monado runtime -->
    <application>
        <activity>
            <intent-filter>
                <action android:name="org.khronos.openxr.OpenXRRuntimeActivity" />
                <category android:name="android.intent.category.DEFAULT" />
            </intent-filter>
        </activity>
    </application>
    
    <!-- Required permissions -->
    <uses-permission android:name="android.permission.CAMERA" />
    <uses-permission android:name="android.permission.READ_EXTERNAL_STORAGE" />
    <uses-permission android:name="android.permission.WRITE_EXTERNAL_STORAGE" />
</manifest>
```

## Testing the Integration

1. Build and install your application with the Monado integration
2. Ensure the Monado APK is installed on the device
3. Run your application and verify that the OpenXR initialization is successful
4. Test the overlay functionality using the real Monado runtime

## Troubleshooting

If you encounter issues with the integration:

1. Check that the Monado APK is properly installed and running
2. Verify that your application is correctly initializing OpenXR
3. Check the logcat output for any OpenXR-related errors
4. Ensure that your application has the necessary permissions

For more information, refer to the Monado documentation or the OpenXR specification.
