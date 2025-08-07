## Alternative Build Method for Monado on Samsung Devices

While the automated script approach encountered some file locking issues with Gradle, here's a manual step-by-step process to build Monado for Android that should work reliably:

### Prerequisites

1. Download and install Android Studio from https://developer.android.com/studio
2. During installation, ensure you include:
   - Android SDK
   - Android NDK
   - CMake

### Setting Up the Build Environment

1. Launch Android Studio
2. Open the Monado repository by selecting "Open an Existing Project" and navigating to the `d:\monado` directory
3. Android Studio will recognize it as a Gradle project and start indexing

### Configure the Project

1. Create a `local.properties` file in the root of the Monado project with the following content:
```
sdk.dir=<path to your Android SDK>
ndk.dir=<path to your Android NDK>
cmake.dir=<path to your CMake installation>
```

2. Download Eigen library (required dependency):
   - Go to https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.zip
   - Extract it to a location like `d:\eigen\eigen-3.4.0`
   - Add to your `local.properties`:
```
eigenIncludeDir=d:/eigen/eigen-3.4.0
```

### Building the Project

1. In Android Studio, open the Gradle panel (usually on the right side)
2. Expand "Tasks" > "android"
3. Double-click on "assembleOutOfProcessDebug" to build the out-of-process version of Monado

If you prefer command line:

```bash
cd d:\monado
gradlew.bat assembleOutOfProcessDebug
```

### Troubleshooting Common Issues

1. **Gradle Version Issues**:
   - Edit `gradle/wrapper/gradle-wrapper.properties` to use a compatible Gradle version:
```
distributionUrl=https\://services.gradle.org/distributions/gradle-8.7-bin.zip
```

2. **File Lock Issues**:
   - Restart your computer to clear any file locks
   - Use the Android Studio built-in Gradle instead of downloading a separate copy

3. **Android SDK Location Issues**:
   - Set `ANDROID_HOME` environment variable to your Android SDK location
   - In Android Studio, go to File > Settings > Appearance & Behavior > System Settings > Android SDK to confirm your SDK path

### Testing the Built APK

After successful build, the APK will be located at:
```
d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\openxr_android-outOfProcess-debug.apk
```

Install it on your Samsung device:
```bash
adb install -r d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\openxr_android-outOfProcess-debug.apk
```

### Integration Notes

Once Monado is built and installed, proceed with the integration steps outlined in the MONADO_INTEGRATION_GUIDE.md and SAMSUNG_SPECIFIC_INTEGRATION.md documents.

This manual approach gives you more control over the build process and allows you to troubleshoot issues more effectively than the automated script.
