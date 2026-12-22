@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>&1
if errorlevel 1 (
  echo CMake was not found. Install Visual Studio 2022 Desktop development with C++ and C++ CMake tools for Windows.
  goto fail
)
if not defined SRV_JUCE_DIR (
  where git >nul 2>&1
  if errorlevel 1 (
    echo Git for Windows is required to fetch JUCE, or set SRV_JUCE_DIR to your local JUCE 8.0.11+ checkout.
    goto fail
  )
)
if not defined SRV_ENABLE_ASIO set "SRV_ENABLE_ASIO=ON"
echo Configuring native Windows x64 app (ASIO: %SRV_ENABLE_ASIO%)...
cmake -S . -B build-native -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_PLUGIN=OFF -DSRV_BUILD_STANDALONE=ON -DSRV_BUILD_TESTS=ON "-DSRV_JUCE_DIR=%SRV_JUCE_DIR%" "-DSRV_ENABLE_ASIO=%SRV_ENABLE_ASIO%" "-DSRV_ASIO_SDK_DIR=%SRV_ASIO_SDK_DIR%"
if errorlevel 1 goto fail
echo Building Release...
cmake --build build-native --config Release --parallel
if errorlevel 1 goto fail
echo Running portable tests...
ctest --test-dir build-native -C Release --output-on-failure
if errorlevel 1 goto fail
set "APP=build-native\SRVToneStudioNative_artefacts\Release\Vintage Blues Tone Studio Standalone.exe"
if not exist "%APP%" (
  echo Expected native executable not found.
  goto fail
)
echo Running native processor and routing smoke test (no audio device needed)...
start "" /wait "%APP%" --self-test
if errorlevel 1 goto fail
cmake -E make_directory dist-native
if errorlevel 1 goto fail
cmake -E copy_if_different "%APP%" "dist-native\Vintage Blues Tone Studio Standalone.exe"
if errorlevel 1 goto fail
echo.
echo SUCCESS. Your native Windows x64 app is in:
echo "%CD%\dist-native\Vintage Blues Tone Studio Standalone.exe"
echo Start it directly. Choose your guitar audio interface and enable the monitor at a low listening level.
if /i not "%~1"=="--no-pause" pause
exit /b 0
:fail
echo.
echo Build or test failed. Read the errors above, or send the full console output for help.
echo Close any running copy of Vintage Blues Tone Studio Standalone before retrying.
if /i not "%~1"=="--no-pause" pause
exit /b 1
