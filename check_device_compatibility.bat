@echo off
echo Checking Samsung device compatibility with Monado OpenXR runtime...

rem Verify ADB is installed and accessible
where adb >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ADB not found in PATH. Installing platform-tools...
    echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "platform-tools"
    set PATH=%PATH%;d:\android-sdk\platform-tools
)

rem Check for connected devices
adb devices
echo.
echo Checking for Samsung device...

rem Get device manufacturer and model
for /f "tokens=*" %%i in ('adb shell getprop ro.product.manufacturer') do set MANUFACTURER=%%i
for /f "tokens=*" %%i in ('adb shell getprop ro.product.model') do set MODEL=%%i

echo Device: %MANUFACTURER% %MODEL%
echo.

if /I "%MANUFACTURER%"=="samsung" (
    echo Samsung device detected.
) else (
    echo WARNING: This does not appear to be a Samsung device. Compatibility not guaranteed.
)

rem Check Android version
for /f "tokens=*" %%i in ('adb shell getprop ro.build.version.release') do set ANDROID_VERSION=%%i
for /f "tokens=*" %%i in ('adb shell getprop ro.build.version.sdk') do set API_LEVEL=%%i

echo Android version: %ANDROID_VERSION% (API level %API_LEVEL%)
if %API_LEVEL% LSS 26 (
    echo ERROR: Android API level is below the minimum required level (26). Monado may not work properly.
) else (
    echo Android version is compatible with Monado.
)
echo.

rem Check GPU/driver info
echo GPU information:
adb shell dumpsys SurfaceFlinger | findstr "GLES"
echo.

rem Check OpenXR app compatibility
echo Checking for OpenXR compatibility...
echo.
echo To verify complete compatibility:
echo 1. Install the Monado APK on your device using:
echo    adb install -r d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\openxr_android-outOfProcess-debug.apk
echo.
echo 2. Launch the Monado app on the device to complete the setup
echo.
echo 3. If the Monado app runs without errors, your device is compatible
echo.

rem Check memory
echo Device memory information:
adb shell cat /proc/meminfo | findstr "MemTotal"
echo.

echo Compatibility check completed.
echo Please refer to MONADO_INTEGRATION_GUIDE.md for next steps.
