@echo off
setlocal
cd /d "%~dp0"
if not defined GEODE_SDK (
    echo Set GEODE_SDK to Geode SDK 6.1.0.
    exit /b 1
)
if not exist "%ANDROID_NDK_ROOT%\build\cmake\android.toolchain.cmake" (
    echo Set ANDROID_NDK_ROOT to Android NDK r29.
    exit /b 1
)
if not exist "%GEODE_SDK%\bin\6.1.0\Geode.lib" (
    geode sdk install-binaries || exit /b 1
)
if not exist "%GEODE_SDK%\bin\6.1.0\Geode.android32.so" (
    geode sdk install-binaries -p android32 -v 6.1.0 || exit /b 1
)
if not exist "%GEODE_SDK%\bin\6.1.0\Geode.android64.so" (
    geode sdk install-binaries -p android64 || exit /b 1
)
if not defined CPM_SOURCE_CACHE set "CPM_SOURCE_CACHE=%CD%\build\cpm"
if not defined CMAKE_BUILD_PARALLEL_LEVEL set CMAKE_BUILD_PARALLEL_LEVEL=6

setlocal
if /i not "%VSCMD_ARG_TGT_ARCH%"=="x64" (
    for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat"
)
where cl >nul 2>nul || (echo Run from an x64 Developer Command Prompt. & exit /b 1)
rem Prefer clang-cl: MSVC 19.52 crashes while optimizing the SDK's arc::Pollable.
if exist "%VCINSTALLDIR%Tools\Llvm\x64\bin\clang-cl.exe" set "PATH=%VCINSTALLDIR%Tools\Llvm\x64\bin;%PATH%"
where clang-cl >nul 2>nul && (
    set "CC=clang-cl"
    set "CXX=clang-cl"
)
cmake -S . -B build/Windows-x64 -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build/Windows-x64 --target RuEditor || exit /b 1
endlocal

call :android Android-ARM64 arm64-v8a || exit /b 1
call :android Android-ARM32 armeabi-v7a || exit /b 1
python assemble.py --win build/Windows-x64/rueditor.localization.dll ^
    --android32 build/Android-ARM32/rueditor.localization.android32.so ^
    --android64 build/Android-ARM64/rueditor.localization.android64.so || exit /b 1
exit /b 0

:android
cmake -S . -B build/%1 -G Ninja -DCMAKE_BUILD_TYPE=Release ^
    "-DCMAKE_TOOLCHAIN_FILE=%ANDROID_NDK_ROOT%/build/cmake/android.toolchain.cmake" ^
    -DANDROID_ABI=%2 -DANDROID_PLATFORM=23 -DANDROID_STL=c++_shared || exit /b 1
cmake --build build/%1 --target RuEditor || exit /b 1
exit /b 0
