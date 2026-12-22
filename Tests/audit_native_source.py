"""Static checks for native entry, device lifecycle and retained plugin identity."""
from pathlib import Path
r = Path(__file__).resolve().parents[1]
cmake=(r/'CMakeLists.txt').read_text()
app=(r/'Source/Native/StandaloneApp.cpp').read_text()
route=(r/'Source/Native/NativeAudioRoute.h').read_text()
editor=(r/'Source/PluginEditor.cpp').read_text()
processor=(r/'Source/PluginProcessor.cpp').read_text()
build=(r/'build-native-windows-x64.bat').read_text()
for path in (r/'Source/Native').glob('*'):
    for b in path.read_bytes():
        assert b in (9,10,13) or 32<=b<=126,path
assert 'if(SRV_BUILD_PLUGIN OR SRV_BUILD_STANDALONE)' in cmake
assert 'juce_add_gui_app(SRVToneStudioNative' in cmake
assert 'srv_configure_shared(SRVToneStudioNative)' in cmake and 'srv_configure_shared(SRVToneStudio)' in cmake
assert 'FORMATS VST3' in cmake and 'PLUGIN_CODE SRV1' in cmake
assert 'JUCE_WASAPI=1' in cmake and 'JUCE_ASIO=1' in cmake and 'SRV_ASIO_SDK_DIR' in cmake
assert 'START_JUCE_APPLICATION(StudioApplication)' in app
assert 'layout.outputBuses.set(i,juce::AudioChannelSet::disabled())' in app
assert 'devices.initialise(1,2' in app and 'selector(host.devices,1,1,1,2' in app
assert 'route.stop();' in app and 'route.mute();' in app and 'route.fail();' in app
assert 'route.render(input,ni,output,no,n' in app and 'processor->processBlock(block,midi)' in app
assert 'last-session.srvtone' in app and 'audio-device.xml' in app
assert 'processor->restoreState(data.getData()' in app and 'processor->getStateInformation(data)' in app
assert 'sessionFile.copyFileTo(backup)' in app
assert 'host.route.mute();' in app and 'settings.onClick' in app
assert 'setApplicationReturnValue(selfTest())' in app and 'getCommandLineParameterArray().contains("--self-test")' in app
assert 'ready_.store(false);armed_.store(false);' in route and 'armed_.store(false);level=0;' in route
assert 'getChildFile("SRV Tone Studio").getChildFile("Presets")' in editor
assert '#if defined(SRV_NATIVE_APP)' in editor and 'controls.back()->combo.setEnabled(false)' in editor
assert '#if !defined(SRV_NATIVE_APP)' in processor and 'createPluginFilter()' in processor
assert '-DSRV_BUILD_PLUGIN=OFF -DSRV_BUILD_STANDALONE=ON' in build and '--self-test' in build
assert 'add_test(NAME native_audio_route COMMAND srv_native_tests)' in cmake
print("Native entry, shared DSP/editor, device lifecycle, mute, session files, disabled DAW stems and Windows build wiring passed.")
