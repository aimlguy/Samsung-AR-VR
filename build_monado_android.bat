@echo off
echo Setting up Android SDK and building Monado for Android...

rem Create Android SDK directory if it doesn't exist
if not exist d:\android-sdk mkdir d:\android-sdk
set ANDROID_HOME=d:\android-sdk
set ANDROID_SDK_ROOT=d:\android-sdk

rem Create directories for cmdline-tools if they don't exist
if not exist d:\android-sdk\cmdline-tools mkdir d:\android-sdk\cmdline-tools
if not exist d:\android-sdk\cmdline-tools\latest mkdir d:\android-sdk\cmdline-tools\latest

rem Download Android SDK Command-line tools if not already downloaded
if not exist d:\cmdline-tools.zip (
    echo Downloading Android SDK command-line tools...
    powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://dl.google.com/android/repository/commandlinetools-win-11076708_latest.zip', 'd:\cmdline-tools.zip')"
)

rem Extract the command-line tools
echo Extracting command-line tools...
powershell -Command "Expand-Archive -Path 'd:\cmdline-tools.zip' -DestinationPath 'd:\temp-cmdline' -Force"

rem Move the files to the right location
echo Setting up command-line tools...
xcopy d:\temp-cmdline\cmdline-tools\* d:\android-sdk\cmdline-tools\latest\ /E /Y

rem Accept licenses and install required components
echo Installing Android SDK components...
echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "platform-tools"
echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "platforms;android-31"
echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "build-tools;34.0.0"
echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "ndk;26.3.11579264"

rem Download Eigen (required for building)
echo Downloading Eigen library...
if not exist d:\eigen mkdir d:\eigen
if not exist d:\eigen.zip (
    powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.zip', 'd:\eigen.zip')"
)
powershell -Command "Expand-Archive -Path 'd:\eigen.zip' -DestinationPath 'd:\eigen' -Force"

rem Create local.properties file for the Monado build
echo Creating local.properties file...
echo sdk.dir=d:/android-sdk > d:\monado\local.properties
echo ndk.dir=d:/android-sdk/ndk/26.3.11579264 >> d:\monado\local.properties
echo eigenIncludeDir=d:/eigen/eigen-3.4.0 >> d:\monado\local.properties

rem Install Gradle
echo Downloading and installing Gradle...
if not exist d:\gradle.zip (
    powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://services.gradle.org/distributions/gradle-8.7-bin.zip', 'd:\gradle.zip')"
)
powershell -Command "Expand-Archive -Path 'd:\gradle.zip' -DestinationPath 'd:\' -Force"

rem Add Gradle to PATH for this session
set PATH=%PATH%;d:\gradle-8.7\bin

rem Build Monado for Android (out-of-process version for Samsung devices)
echo Building Monado for Android...
cd d:\monado
call d:\gradle-8.7\bin\gradle assembleOutOfProcessDebug

echo Build completed. APK should be in d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\
