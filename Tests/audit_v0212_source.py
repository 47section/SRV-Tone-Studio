"""Standalone and VST3 source checks; no claim of actual Windows GUI verification."""
from pathlib import Path
r=Path(__file__).resolve().parents[1]
e=(r/'Source/PluginEditor.cpp').read_text()
p=(r/'Source/PluginProcessor.cpp').read_text()
c=(r/'CMakeLists.txt').read_text()
art=(r/'Source/RotaryPhotoArt.h').read_text()
assert 'else if(c->group==2)ok=!legacy();' in e
assert 'if(srvAmp::blackfaceModel(ampUiModel()))' in e
assert 'c->button.onClick=[this,targetLane]' in e and 'proc.set(circuit,1.f)' in e
assert 'c->ba=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>' in e
assert 'ring(' not in art and 'drawArrow(' not in art and 'micPoint(r,m.azimuth,m.height,m.slot)' in art
assert 'geminiSourceFrame(hornAngle)' in art and 'geminiSourceFrame(drumAngle)' in art
assert p.index('srv::octCircuit,srv::vibeInstall')<p.index('i=srv::midCenturyAmp;i<srv::rotaryMicType')<p.index('i=srv::midCenturyCabA;i<srv::CabCount')
assert 'option(SRV_ENABLE_ASIO' in c and 'SRV_ENABLE_ASIO=ON' in (r/'build-native-windows-x64.bat').read_text()
assert 'standalone-only release' not in c
assert 'juce_add_plugin(SRVToneStudio' in c and 'FORMATS VST3' in c
assert 'srv_configure_shared(SRVToneStudio)' in c and 'srv_configure_shared(SRVToneStudioNative)' in c
assert '-DSRV_BUILD_PLUGIN=ON -DSRV_BUILD_STANDALONE=OFF' in (r/'build-windows-x64.bat').read_text()
assert '-DSRV_BUILD_PLUGIN=ON -DSRV_BUILD_STANDALONE=OFF' in (r/'.github/workflows/windows-vst3.yml').read_text()
for a in ['Assets/Amp/filmosound385.png','Assets/Amp/silvertone1484.png','Assets/Amp/HeadShells/filmosound385_shell.png','Assets/Amp/HeadShells/silvertone1484_shell.png','Assets/Panels/filmosound385_panel.png','Assets/Panels/silvertone1484_panel.png']:
    assert a in c and (r/a).read_bytes()[:8]==b'\x89PNG\r\n\x1a\n'
print('Standalone and VST3 packaging, AB763 activation, retained binding, mic-only rotary guides, embedded artwork and append-only IDs passed.')
