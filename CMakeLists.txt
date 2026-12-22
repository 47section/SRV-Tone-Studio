cmake_minimum_required(VERSION 3.22)
project(SRVToneStudio VERSION 0.21.10 LANGUAGES C CXX)
if(MSVC)
  add_compile_options(/utf-8)
endif()

option(SRV_BUILD_PLUGIN "Build JUCE VST3" OFF)
option(SRV_BUILD_STANDALONE "Build the native desktop guitar app" ON)
option(SRV_ENABLE_ASIO "Enable ASIO in the native Windows app (vendor driver required for use)" ON)
set(SRV_ASIO_SDK_DIR "" CACHE PATH "Optional local Steinberg ASIO SDK root")
option(SRV_BUILD_TESTS "Build independent DSP tests" ON)
set(SRV_JUCE_DIR "" CACHE PATH "Optional local JUCE checkout (standalone 8.0.11+, VST3 8.0.6)")

if(SRV_BUILD_TESTS)
  enable_testing()
  add_executable(srv_engine_tests Tests/test_engine.cpp)
  target_compile_features(srv_engine_tests PRIVATE cxx_std_17)
  add_test(NAME engine COMMAND srv_engine_tests)
  add_executable(srv_rig_tests Tests/test_rig.cpp)
  target_compile_features(srv_rig_tests PRIVATE cxx_std_17)
  add_test(NAME rig COMMAND srv_rig_tests)
  add_executable(srv_circuit_tests Tests/test_circuits.cpp)
  target_compile_features(srv_circuit_tests PRIVATE cxx_std_17)
  add_test(NAME circuits COMMAND srv_circuit_tests)
  add_executable(srv_v05_tests Tests/test_v05.cpp)
  target_compile_features(srv_v05_tests PRIVATE cxx_std_17)
  add_test(NAME v05 COMMAND srv_v05_tests)
  add_executable(srv_v06_tests Tests/test_v06.cpp)
  target_compile_features(srv_v06_tests PRIVATE cxx_std_17)
  add_test(NAME v06 COMMAND srv_v06_tests)
  add_executable(srv_v061_tests Tests/test_v061.cpp)
  target_compile_features(srv_v061_tests PRIVATE cxx_std_17)
  add_test(NAME v061 COMMAND srv_v061_tests)
  add_executable(srv_v07_tests Tests/test_v07.cpp)
  target_compile_features(srv_v07_tests PRIVATE cxx_std_17)
  add_test(NAME v07 COMMAND srv_v07_tests)
  add_executable(srv_v08_tests Tests/test_v08.cpp)
  target_compile_features(srv_v08_tests PRIVATE cxx_std_17)
  add_test(NAME v08 COMMAND srv_v08_tests)
  add_executable(srv_v09_tests Tests/test_v09.cpp)
  target_compile_features(srv_v09_tests PRIVATE cxx_std_17)
  add_test(NAME v09 COMMAND srv_v09_tests)
  add_executable(srv_v091_tests Tests/test_v091.cpp)
  target_compile_features(srv_v091_tests PRIVATE cxx_std_17)
  add_test(NAME v091 COMMAND srv_v091_tests)
  add_executable(srv_v010_tests Tests/test_v010.cpp)
  target_compile_features(srv_v010_tests PRIVATE cxx_std_17)
  add_test(NAME v010 COMMAND srv_v010_tests)
  add_executable(srv_amp_panel_tests Tests/test_amp_panel.cpp)
  target_compile_features(srv_amp_panel_tests PRIVATE cxx_std_17)
  add_test(NAME amp_panel COMMAND srv_amp_panel_tests)
  add_executable(srv_ui_layout_tests Tests/test_ui_layout.cpp)
  target_compile_features(srv_ui_layout_tests PRIVATE cxx_std_17)
  add_test(NAME ui_layout COMMAND srv_ui_layout_tests)
  add_executable(srv_cab_photo_tests Tests/test_cab_photo.cpp)
  target_compile_features(srv_cab_photo_tests PRIVATE cxx_std_17)
  add_test(NAME cab_photo COMMAND srv_cab_photo_tests)
  add_executable(srv_studio_room_tests Tests/test_studio_room.cpp)
  target_compile_features(srv_studio_room_tests PRIVATE cxx_std_17)
  add_test(NAME studio_room COMMAND srv_studio_room_tests)
  add_executable(srv_v0131_tests Tests/test_v0131.cpp)
  target_compile_features(srv_v0131_tests PRIVATE cxx_std_17)
  add_test(NAME v0131 COMMAND srv_v0131_tests)
  add_executable(srv_v014_tests Tests/test_v014.cpp)
  target_compile_features(srv_v014_tests PRIVATE cxx_std_17)
  add_test(NAME v014 COMMAND srv_v014_tests)
  add_executable(srv_v015_tests Tests/test_v015.cpp)
  target_compile_features(srv_v015_tests PRIVATE cxx_std_17)
  add_test(NAME v015 COMMAND srv_v015_tests)
  add_executable(srv_v016_tests Tests/test_v016.cpp)
  target_compile_features(srv_v016_tests PRIVATE cxx_std_17)
  add_test(NAME v016 COMMAND srv_v016_tests)
  add_executable(srv_v017_tests Tests/test_v017.cpp)
  target_compile_features(srv_v017_tests PRIVATE cxx_std_17)
  add_test(NAME v017 COMMAND srv_v017_tests)
  add_executable(srv_v0171_tests Tests/test_v0171.cpp)
  target_compile_features(srv_v0171_tests PRIVATE cxx_std_17)
  add_test(NAME v0171 COMMAND srv_v0171_tests)
  add_executable(srv_v018_tests Tests/test_v018.cpp)
  target_compile_features(srv_v018_tests PRIVATE cxx_std_17)
  add_test(NAME v018 COMMAND srv_v018_tests)
  add_executable(srv_v0181_tests Tests/test_v0181.cpp)
  target_compile_features(srv_v0181_tests PRIVATE cxx_std_17)
  add_test(NAME v0181 COMMAND srv_v0181_tests)
  add_executable(srv_v019_tests Tests/test_v019.cpp)
  target_compile_features(srv_v019_tests PRIVATE cxx_std_17)
  add_test(NAME v019 COMMAND srv_v019_tests)
  add_executable(srv_pedal_migration_v019 Tests/audit_pedal_migration_v019.cpp)
  target_compile_features(srv_pedal_migration_v019 PRIVATE cxx_std_17)
  add_test(NAME pedal_migration_v019 COMMAND srv_pedal_migration_v019)
  add_executable(srv_v020_tests Tests/test_v020.cpp)
  target_compile_features(srv_v020_tests PRIVATE cxx_std_17)
  add_test(NAME v020 COMMAND srv_v020_tests)
  add_executable(srv_v0202_tests Tests/test_v0202.cpp)
  target_compile_features(srv_v0202_tests PRIVATE cxx_std_17)
  add_test(NAME v0202 COMMAND srv_v0202_tests)
  add_executable(srv_v0203_tests Tests/test_v0203.cpp)
  target_compile_features(srv_v0203_tests PRIVATE cxx_std_17)
  add_test(NAME v0203 COMMAND srv_v0203_tests)
  add_executable(srv_v0204_tests Tests/test_v0204.cpp)
  target_compile_features(srv_v0204_tests PRIVATE cxx_std_17)
  add_test(NAME v0204 COMMAND srv_v0204_tests)
  add_executable(srv_v021_tests Tests/test_v021.cpp)
  target_compile_features(srv_v021_tests PRIVATE cxx_std_17)
  add_test(NAME v021 COMMAND srv_v021_tests)
  add_executable(srv_v0211_tests Tests/test_v0211.cpp)
  target_compile_features(srv_v0211_tests PRIVATE cxx_std_17)
  add_test(NAME v0211 COMMAND srv_v0211_tests)
  add_executable(srv_v0212_tests Tests/test_v0212.cpp)
  target_compile_features(srv_v0212_tests PRIVATE cxx_std_17)
  add_test(NAME v0212 COMMAND srv_v0212_tests)
  add_executable(srv_v0213_tests Tests/test_v0213.cpp)
  target_compile_features(srv_v0213_tests PRIVATE cxx_std_17)
  add_test(NAME v0213 COMMAND srv_v0213_tests)
  add_executable(srv_v0214_tests Tests/test_v0214.cpp)
  target_compile_features(srv_v0214_tests PRIVATE cxx_std_17)
  add_test(NAME v0214 COMMAND srv_v0214_tests)
  add_executable(srv_v0215_tests Tests/test_v0215.cpp)
  target_compile_features(srv_v0215_tests PRIVATE cxx_std_17)
  add_test(NAME v0215 COMMAND srv_v0215_tests)
  add_executable(srv_signal_flow_tests Tests/test_signal_flow.cpp)
  target_compile_features(srv_signal_flow_tests PRIVATE cxx_std_17)
  add_test(NAME signal_flow COMMAND srv_signal_flow_tests)
  add_executable(srv_v0218_tests Tests/test_v0218.cpp)
  target_compile_features(srv_v0218_tests PRIVATE cxx_std_17)
  add_test(NAME v0218 COMMAND srv_v0218_tests)
  add_executable(srv_v0219_tests Tests/test_v0219.cpp)
  target_compile_features(srv_v0219_tests PRIVATE cxx_std_17)
  add_test(NAME v0219 COMMAND srv_v0219_tests)
  add_executable(srv_v02110_tests Tests/test_v02110.cpp)
  target_compile_features(srv_v02110_tests PRIVATE cxx_std_17)
  add_test(NAME v02110 COMMAND srv_v02110_tests)
  add_executable(srv_native_tests Tests/test_native.cpp)
  target_compile_features(srv_native_tests PRIVATE cxx_std_17)
  add_test(NAME native_audio_route COMMAND srv_native_tests)
  # Optional profiling utility; not required by plugin build or CTest.
  # Use an explicit DSP include directory: the source deliberately uses
  # a bare include so it can also profile older DSP directories via -I.
  add_executable(srv_bench_v091 EXCLUDE_FROM_ALL Tests/bench_v091.cpp)
  target_include_directories(srv_bench_v091 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/DSP")
  target_compile_features(srv_bench_v091 PRIVATE cxx_std_17)
  add_executable(srv_calibrate Calibration/calibrate.cpp)
  target_compile_features(srv_calibrate PRIVATE cxx_std_17)
  # These standalone tests use assert; keep checks alive in the Windows
  # Release build as well as in Debug. Do not change plugin compile flags.
  foreach(t srv_engine_tests srv_rig_tests srv_circuit_tests srv_v05_tests srv_v06_tests
            srv_v061_tests srv_v07_tests srv_v08_tests srv_v09_tests srv_v091_tests srv_v010_tests srv_ui_layout_tests srv_amp_panel_tests srv_cab_photo_tests srv_studio_room_tests srv_v0131_tests srv_v014_tests srv_v015_tests srv_v016_tests srv_v017_tests srv_v0171_tests srv_v018_tests srv_v0181_tests srv_v019_tests srv_pedal_migration_v019 srv_v020_tests srv_v0202_tests srv_v0203_tests srv_v0204_tests srv_v021_tests srv_v0211_tests srv_v0212_tests srv_v0213_tests srv_v0214_tests srv_v0215_tests srv_v0218_tests srv_v0219_tests srv_v02110_tests srv_signal_flow_tests srv_native_tests)
    if(MSVC)
      target_compile_options(${t} PRIVATE /UNDEBUG)
    else()
      target_compile_options(${t} PRIVATE -UNDEBUG)
    endif()
  endforeach()
endif()

if(SRV_BUILD_PLUGIN OR SRV_BUILD_STANDALONE)
  if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Use an x64 toolchain for Vintage Blues Tone Studio.")
  endif()
  if(SRV_JUCE_DIR)
    add_subdirectory("${SRV_JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")
    set(SRV_JUCE_ROOT "${SRV_JUCE_DIR}")
  else()
    include(FetchContent)
    # JUCE 8.0.11 first bundles the ASIO SDK. Keep the VST3-only
    # build pinned to the prior version; combined builds use native pin.
    set(SRV_JUCE_TAG 8.0.6)
    if(SRV_BUILD_STANDALONE AND SRV_ENABLE_ASIO AND WIN32)
      set(SRV_JUCE_TAG 8.0.11)
    endif()
    FetchContent_Declare(JUCE
      GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
      GIT_TAG ${SRV_JUCE_TAG} GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
    set(SRV_JUCE_ROOT "${juce_SOURCE_DIR}")
  endif()

  if(SRV_BUILD_PLUGIN)
    juce_add_plugin(SRVToneStudio
      COMPANY_NAME "Blues Tone Studio"
      BUNDLE_ID "com.srvtonestudio.plugin"
      PLUGIN_MANUFACTURER_CODE SRVT
      PLUGIN_CODE SRV1
      FORMATS VST3
      PRODUCT_NAME "Vintage Blues Tone Studio"
      DESCRIPTION "Vintage blues and blues rock guitar tone processor"
      VST3_CATEGORIES Fx Distortion
      IS_SYNTH FALSE
      NEEDS_MIDI_INPUT TRUE
      NEEDS_MIDI_OUTPUT FALSE
      IS_MIDI_EFFECT FALSE
      EDITOR_WANTS_KEYBOARD_FOCUS FALSE
      COPY_PLUGIN_AFTER_BUILD FALSE)
  endif()
  # Embed decoded lossless PNG versions of the user's eight WEBP photographs.
  # JUCE's standard ImageFileFormat works on PNG without a WebP dependency.
  juce_add_binary_data(SRVAmpImageData
    HEADER_NAME AmpImages.h NAMESPACE SRVAmpImages
    SOURCES
      Assets/Amp/blackface_super.png Assets/Amp/vibroverb15.png
      Assets/Amp/tweed4x.png Assets/Amp/dumbo_triple_s.png
      Assets/Amp/marsmajor.png Assets/Amp/twinverb.png
      Assets/Amp/marscub.png Assets/Amp/generic.png
      Assets/Amp/ac30.png Assets/Amp/dual_showman.png Assets/Amp/hd130.png Assets/Amp/filmosound385.png Assets/Amp/silvertone1484.png)
  juce_add_binary_data(SRVHeadShellImageData
    HEADER_NAME HeadShellImages.h NAMESPACE SRVHeadShellImages
    SOURCES
      Assets/Amp/HeadShells/Registered/ac30_head.png
      Assets/Amp/HeadShells/Registered/black_champ_head.png
      Assets/Amp/HeadShells/Registered/bluesbreaker_head.png
      Assets/Amp/HeadShells/Registered/boutique_head.png
      Assets/Amp/HeadShells/Registered/champ_head.png
      Assets/Amp/HeadShells/Registered/club_head.png
      Assets/Amp/HeadShells/Registered/hd130_head.png
      Assets/Amp/HeadShells/Registered/major_head.png
      Assets/Amp/HeadShells/Registered/nam_head.png
      Assets/Amp/HeadShells/Registered/plexi_head.png
      Assets/Amp/HeadShells/Registered/showman_reverb_head.png
      Assets/Amp/HeadShells/Registered/singer_head.png
      Assets/Amp/HeadShells/Registered/super_head.png
      Assets/Amp/HeadShells/Registered/tweed_head.png
      Assets/Amp/HeadShells/Registered/twin_head.png
      Assets/Amp/HeadShells/filmosound385_shell.png Assets/Amp/HeadShells/silvertone1484_shell.png)
  juce_add_binary_data(SRVPanelImageData
    HEADER_NAME PanelImages.h NAMESPACE SRVPanelImages
    SOURCES Assets/Panels/super.png Assets/Panels/vibro.png
      Assets/Panels/twin.png Assets/Panels/dumbo.png Assets/Panels/major.png
      Assets/Panels/club.png Assets/Panels/bluesbreaker.png
      Assets/Panels/jtm100.png Assets/Panels/champ5f1.png Assets/Panels/hd130.png
      Assets/Panels/ac30.png Assets/Panels/dual_showman.png Assets/Panels/super_lead.png
      Assets/Panels/silver_champ.png Assets/Panels/filmosound385_panel.png Assets/Panels/silvertone1484_panel.png)
  juce_add_binary_data(SRVStudioRoomImageData
    HEADER_NAME StudioRoomImages.h NAMESPACE SRVStudioRoomImages
    SOURCES Assets/Backgrounds/amp_background_1.jpg Assets/Backgrounds/amp_background_3.jpg Assets/Backgrounds/studio_mirrored.jpg Assets/Backgrounds/studio_original.jpg Assets/Studio/studio_background.png Assets/Studio/stand_base.png
      Assets/Studio/cab_american_4x10.png Assets/Studio/cab_american_1x15.png
      Assets/Studio/cab_american_2x12.png Assets/Studio/cab_rotary_1x10.png
      Assets/Studio/cab_boutique_4x12.png Assets/Studio/cab_british_4x12.png
      Assets/Studio/cab_greenback_4x12.png
      Assets/Studio/cab_g12h_slant_4x12.png
      Assets/Studio/cab_tweed_1x8.png
      Assets/Studio/cab_jbl_2x12.png
      Assets/Studio/cab_alnico_2x12.png
      Assets/Studio/cab_jbl_2x15.png
      Assets/Studio/cab_blackface_1x8.png
      Assets/Studio/mic_dynamic.png Assets/Studio/mic_ribbon.png Assets/Studio/condense.png)
  juce_add_binary_data(SRVPedalImageData
    HEADER_NAME PedalImages.h NAMESPACE SRVPedalImages
    SOURCES Assets/Pedals/Historical/classic_0.png Assets/Pedals/Historical/classic_1.png Assets/Pedals/Historical/classic_2.png Assets/Pedals/Historical/classic_3.png Assets/Pedals/Historical/classic_4.png Assets/Pedals/Historical/classic_5.png Assets/Pedals/Historical/drive_0.png Assets/Pedals/Historical/drive_1.png Assets/Pedals/Historical/drive_2.png Assets/Pedals/Historical/drive_3.png Assets/Pedals/Historical/drive_4.png Assets/Pedals/Historical/drive_5.png Assets/Pedals/Historical/rack_0.png Assets/Pedals/Historical/rack_1.png Assets/Pedals/Historical/rack_2.png Assets/Pedals/Historical/rack_3.png Assets/Pedals/Historical/rack_4.png Assets/Pedals/Historical/vibe_pair.png Assets/Pedals/enclosure_sheet.png Assets/Pedals/metal_enclosure.png Assets/Pedals/pedal_reference.png)
  juce_add_binary_data(SRVRotaryImageData
    HEADER_NAME RotaryImages.h NAMESPACE SRVRotaryImages
    SOURCES Assets/Rotary/dual_rotor.png Assets/Rotary/single_rotor.png
      Assets/Rotary/animated_cabinet.png Assets/Rotary/horn_atlas.png Assets/Rotary/drum_atlas.png
      Assets/Rotary/gemini_photo_base.png Assets/Rotary/gemini_photo_horn.png Assets/Rotary/gemini_photo_drum.png)
  function(srv_configure_shared target)
    juce_generate_juce_header(${target})
    target_sources(${target} PRIVATE
      Source/PluginProcessor.cpp Source/PluginProcessor.h
      Source/PluginEditor.cpp Source/PluginEditor.h Source/SignalFlowLayout.h Source/SignalFlowArt.h Source/RotaryViewLayout.h Source/RotaryPhotoArt.h Source/DeviceArt.h Source/EditorLayout.h Source/AmpPanelLayout.h Source/AmpPhotoArt.h Source/LanePanelLayout.h Source/LanePanelArt.h Source/CabPhotoLayout.h Source/CabPhotoArt.h Source/StudioRoomLayout.h Source/StudioRoomArt.h Source/PedalPhotoLayout.h Source/PedalPhotoArt.h Source/PresetBrowserLayout.h Source/LocalModels.h
      DSP/Engine.h DSP/NamTone.h DSP/Parameters.h DSP/RigParameters.h DSP/RigEngine.h DSP/Rotary.h DSP/CircuitModels.h DSP/SteelString002.h DSP/Bluesbreaker.h DSP/Board.h DSP/ExternalModels.h DSP/ExternalAudio.h DSP/Effects.h DSP/Studio.h)
    target_compile_features(${target} PRIVATE cxx_std_17)
    if(MSVC)
      target_compile_options(${target} PRIVATE /utf-8)
    endif()
    target_compile_definitions(${target} PUBLIC
      JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(${target} PRIVATE
      SRVAmpImageData SRVHeadShellImageData SRVStudioRoomImageData SRVPedalImageData SRVPanelImageData SRVRotaryImageData juce::juce_audio_utils juce::juce_dsp
      juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
  endfunction()
  if(SRV_BUILD_PLUGIN)
    srv_configure_shared(SRVToneStudio)
  endif()
  if(SRV_BUILD_STANDALONE)
    juce_add_gui_app(SRVToneStudioNative
      PRODUCT_NAME "Vintage Blues Tone Studio Standalone"
      COMPANY_NAME "Blues Tone Studio"
      BUNDLE_ID "com.srvtonestudio.standalone")
    srv_configure_shared(SRVToneStudioNative)
    target_sources(SRVToneStudioNative PRIVATE Source/Native/StandaloneApp.cpp Source/Native/NativeAudioRoute.h)
    target_compile_definitions(SRVToneStudioNative PRIVATE SRV_NATIVE_APP=1)
    target_link_libraries(SRVToneStudioNative PRIVATE juce::juce_audio_devices juce::juce_gui_extra)
    if(WIN32)
      target_compile_definitions(SRVToneStudioNative PRIVATE JUCE_WASAPI=1)
      if(SRV_ENABLE_ASIO)
        target_compile_definitions(SRVToneStudioNative PRIVATE JUCE_ASIO=1)
        # Some JUCE versions include ASIO headers, earlier versions require
        # an explicitly supplied SDK. Never assume a driver is installed.
        if(SRV_ASIO_SDK_DIR)
          find_path(SRV_ASIO_DRIVER_HEADER iasiodrv.h PATHS "${SRV_ASIO_SDK_DIR}" "${SRV_ASIO_SDK_DIR}/common" "${SRV_ASIO_SDK_DIR}/host" "${SRV_ASIO_SDK_DIR}/host/pc" NO_DEFAULT_PATH)
          find_path(SRV_ASIO_COMMON_HEADER asio.h PATHS "${SRV_ASIO_SDK_DIR}" "${SRV_ASIO_SDK_DIR}/common" NO_DEFAULT_PATH)
          if(NOT SRV_ASIO_DRIVER_HEADER OR NOT SRV_ASIO_COMMON_HEADER)
            message(FATAL_ERROR "ASIO SDK is incomplete: supply a root containing iasiodrv.h and asio.h.")
          endif()
          target_include_directories(SRVToneStudioNative PRIVATE "${SRV_ASIO_DRIVER_HEADER}" "${SRV_ASIO_COMMON_HEADER}")
          target_compile_definitions(SRVToneStudioNative PRIVATE JUCE_ASIO_USE_EXTERNAL_SDK=1)
        elseif(NOT EXISTS "${SRV_JUCE_ROOT}/modules/juce_audio_devices/native/asio/iasiodrv.h")
          message(FATAL_ERROR "Selected JUCE has no bundled ASIO SDK. Use JUCE 8.0.11+ or set SRV_ASIO_SDK_DIR to your local SDK root (or explicitly disable SRV_ENABLE_ASIO).")
        endif()
      else()
        target_compile_definitions(SRVToneStudioNative PRIVATE JUCE_ASIO=0)
      endif()
    endif()
  endif()
endif()
