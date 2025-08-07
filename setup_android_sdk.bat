@echo off
echo Setting up Android SDK and building Monado for Android...

rem Create Android SDK directory
mkdir d:\android-sdk
set ANDROID_HOME=d:\android-sdk
set ANDROID_SDK_ROOT=d:\android-sdk

rem Download Android SDK Command-line tools
powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://dl.google.com/android/repository/commandlinetools-win-11076708_latest.zip', 'd:\cmdline-tools.zip')"
powershell -Command "Expand-Archive -Path 'd:\cmdline-tools.zip' -DestinationPath 'd:\android-sdk' -Force"

rem Create the expected directory structure for cmdline-tools
mkdir d:\android-sdk\cmdline-tools
move d:\android-sdk\cmdline-tools d:\android-sdk\cmdline-tools\latest

rem Accept licenses and install required components
echo y | d:\android-sdk\cmdline-tools\latest\bin\sdkmanager.bat --sdk_root=%ANDROID_SDK_ROOT% "platform-tools" "platforms;android-31" "build-tools;34.0.0" "ndk;26.3.11579264"

rem Download Eigen (required for building)
mkdir d:\eigen
powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.zip', 'd:\eigen.zip')"
powershell -Command "Expand-Archive -Path 'd:\eigen.zip' -DestinationPath 'd:\eigen' -Force"

rem Create local.properties file for the Monado build
echo sdk.dir=d:/android-sdk > d:\monado\local.properties
echo ndk.dir=d:/android-sdk/ndk/26.3.11579264 >> d:\monado\local.properties
echo eigenIncludeDir=d:/eigen/eigen-3.4.0 >> d:\monado\local.properties

rem Install Gradle
powershell -Command "$webClient = New-Object System.Net.WebClient; $webClient.DownloadFile('https://services.gradle.org/distributions/gradle-8.5-bin.zip', 'd:\gradle.zip')"
powershell -Command "Expand-Archive -Path 'd:\gradle.zip' -DestinationPath 'd:\' -Force"

rem Add Gradle to PATH for this session
set PATH=%PATH%;d:\gradle-8.5\bin

rem Build Monado for Android (out-of-process version for Samsung devices)
cd d:\monado
d:\gradle-8.5\bin\gradle assembleOutOfProcessDebug

echo Build completed. APK should be in d:\monado\src\xrt\targets\openxr_android\build\outputs\apk\outOfProcess\debug\
