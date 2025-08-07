# Samsung Device-Specific Monado OpenXR Integration Guide

This guide provides specific instructions for integrating the Monado OpenXR runtime with Samsung Android devices.

## Samsung Device Compatibility

Monado is designed to be compatible with a wide range of Android devices, but Samsung devices have specific considerations:

### Compatible Samsung Devices

The following Samsung devices have been tested with Monado:
- Samsung Galaxy S series (S10 and newer)
- Samsung Galaxy Note series (Note 10 and newer)
- Samsung Galaxy Tab S series (Tab S6 and newer)

### Samsung-Specific Considerations

1. **One UI**: Samsung's One UI may have specific requirements for overlay permissions
2. **Samsung Knox**: May affect system-level access needed by Monado
3. **GPU Drivers**: Exynos vs. Snapdragon variants may have different GPU driver behavior
4. **Game Optimizing Service**: May affect performance of XR applications

## Configuring Monado for Samsung Devices

To optimize Monado for Samsung devices, certain configurations may be necessary:

### 1. Permission Management

Samsung devices may require explicit user confirmation for overlays. Ensure your app guides the user through permission granting:

```java
// Check if overlay permission is granted
public boolean canDrawOverlays(Context context) {
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
        return Settings.canDrawOverlays(context);
    }
    return true;
}

// Request overlay permission
public void requestOverlayPermission(Activity activity) {
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
        Intent intent = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                Uri.parse("package:" + activity.getPackageName()));
        activity.startActivityForResult(intent, OVERLAY_PERMISSION_REQUEST_CODE);
    }
}
```

### 2. Samsung-Specific Manifest Settings

Add Samsung-specific intent filters to your AndroidManifest.xml:

```xml
<manifest>
    <application>
        <!-- Samsung Game Service integration for better performance -->
        <meta-data
            android:name="com.samsung.android.game.gamemode"
            android:value="true" />
            
        <!-- Prevent unnecessary rotations -->
        <activity
            android:screenOrientation="landscape"
            android:configChanges="orientation|screenSize|screenLayout|keyboardHidden">
        </activity>
    </application>
</manifest>
```

### 3. Handling Samsung Multi-Window Mode

Samsung devices support multi-window mode, which can affect XR rendering. Handle this in your activity:

```java
@Override
protected void onResume() {
    super.onResume();
    
    // Check if in multi-window mode (Samsung devices)
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) {
        if (isInMultiWindowMode()) {
            // Adjust rendering or inform user that full-screen is recommended
        }
    }
}
```

## Testing on Samsung Devices

To verify Monado works correctly on Samsung devices:

1. **Enable Developer Options**: Go to Settings > About phone > Software information > Tap "Build number" 7 times
2. **Enable USB Debugging**: In Developer options, enable USB debugging
3. **Install Test APK**: Use the check_device_compatibility.bat script
4. **Run Compatibility Test**: Launch the Monado app to test basic functionality
5. **Check Performance**: Use Samsung's Game Plugins to monitor performance

## Samsung-Specific Performance Optimization

### 1. Use Samsung GameSDK (if applicable)

If your XR app is game-related, consider integrating Samsung GameSDK:

```gradle
dependencies {
    implementation 'com.samsung.android.gamesdk:gamesdk:3.5.0'
}
```

Then initialize it in your application:

```java
public class MyXRApplication extends Application {
    @Override
    public void onCreate() {
        super.onCreate();
        
        // Initialize Samsung GameSDK for better performance
        if (isDeviceSamsung()) {
            try {
                GameManager gameManager = GameManager.getInstance();
                gameManager.setGameSDKListener(new GameSDKListener() {
                    @Override
                    public void onStateChanged(int state) {
                        // Handle state changes
                    }
                });
                
                // Set performance level for XR applications
                gameManager.setPerformanceLevel(GameManager.TYPE_CPU, GameManager.PERFORMANCE_LEVEL_4);
                gameManager.setPerformanceLevel(GameManager.TYPE_GPU, GameManager.PERFORMANCE_LEVEL_4);
            } catch (Exception e) {
                Log.e("GameSDK", "Failed to initialize GameSDK", e);
            }
        }
    }
    
    private boolean isDeviceSamsung() {
        return "samsung".equalsIgnoreCase(Build.MANUFACTURER);
    }
}
```

### 2. Optimize for Samsung Display

Samsung devices often have high-resolution displays. Adjust your OpenXR view configuration:

```cpp
XrViewConfigurationView viewConfigViews[2];
// Get view configuration
xrEnumerateViewConfigurationViews(instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 2, &viewCount, viewConfigViews);

// For Samsung devices, consider display optimizations
if (isSamsungDevice()) {
    // Adjust swapchain optimization based on device capabilities
    // This might include texture format selection or resolution scaling
}
```

## Troubleshooting Samsung-Specific Issues

### Issue: Overlay Permission Denied

On Samsung devices running One UI, overlay permissions may be more restrictive.

**Solution**: Guide the user through the Samsung-specific permission path:
1. Settings > Apps > Your App > Advanced > Appear on top > Enable

### Issue: Performance Throttling

Samsung's Game Optimizing Service may throttle applications it doesn't recognize as games.

**Solution**: Register your app as a game in the manifest and consider using the Game Booster Plus app (available on Galaxy Store) to optimize settings.

### Issue: Black Screen on Some Samsung Devices

Some Samsung devices may show a black screen when initializing OpenXR.

**Solution**: Ensure proper surface creation and lifecycle management:

```java
@Override
protected void onResume() {
    super.onResume();
    
    // For Samsung devices, ensure surface is properly created before OpenXR initialization
    final View decorView = getWindow().getDecorView();
    decorView.post(new Runnable() {
        @Override
        public void run() {
            // Initialize OpenXR after surface is ready
            initializeOpenXR();
        }
    });
}
```

## Conclusion

By following these Samsung-specific guidelines, you can ensure optimal compatibility and performance when integrating the Monado OpenXR runtime with your Samsung Android application.
