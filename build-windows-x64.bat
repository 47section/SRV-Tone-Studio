@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>&1
if errorlevel 1 (
  echo CMake was not found. Install Visual Studio 2022 Desktop development with C++ and C++ CMake tools for Windows.
  goto fail
)
where git >nul 2>&1
if errorlevel 1 (
  echo Git was not found. Install Git for Windows and ensure it is on PATH.
  goto fail
)
echo Configuring Windows x64 VST3...
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_TESTS=ON -DSRV_BUILD_PLUGIN=ON -DSRV_BUILD_STANDALONE=OFF
if errorlevel 1 goto fail
echo Building Release...
cmake --build build --config Release --parallel
if errorlevel 1 goto fail
echo Running DSP tests...
ctest --test-dir build -C Release --output-on-failure
if errorlevel 1 goto fail
set "VST=build\SRVToneStudio_artefacts\Release\VST3\Vintage Blues Tone Studio.vst3"
if not exist "%VST%\Contents\x86_64-win\Vintage Blues Tone Studio.vst3" (
  echo Expected Windows x64 VST3 module was not found in the build directory.
  goto fail
)
cmake -E make_directory dist
cmake -E copy_directory "%VST%" "dist\Vintage Blues Tone Studio.vst3"
if errorlevel 1 goto fail
echo.
echo SUCCESS. Your VST3 bundle is in:
echo "%CD%\dist\Vintage Blues Tone Studio.vst3"
echo Copy the entire bundle to "C:\Program Files\Common Files\VST3", then rescan your DAW.
if /i not "%~1"=="--no-pause" pause
exit /b 0
:fail
echo.
echo Build failed. Read the error above, or send the full console output for help.
if /i not "%~1"=="--no-pause" pause
exit /b 1
