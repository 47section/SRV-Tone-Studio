from pathlib import Path
import json
r=Path(__file__).resolve().parents[1]
p=(r/'Source/PluginProcessor.cpp').read_text()
e=(r/'Source/PluginEditor.cpp').read_text()
n=(r/'Source/Native/StandaloneApp.cpp').read_text()
cm=(r/'CMakeLists.txt').read_text()
assert p.index('i=srv::rotaryMicType;i<srv::chainLevelTrim')<p.index('i=srv::chainLevelTrim;i<srv::CircuitCount')<p.index('for(const auto& spec:srv::midiSpecs)')
assert 'NEEDS_MIDI_INPUT TRUE' in cm
assert 'addMidiInputDeviceCallback(juce::String{},this)' in n and 'selector(host.devices,1,1,1,2,true' in n
assert 'applyMidi(p,midi);midi.clear()' in p
assert 'cb.addItem("User IR from PC",8)' not in e and 'menu.syncModel(irSelected(i)?0:' in e
assert 'namPresetFolder()' in e and 'userKey(f)' in e and 'root->addSubMenu("NAM Captures",namUser)' in e
assert 'getClippedImage({62,163,1367,416})' in (r/'Source/LanePanelArt.h').read_text()
cal=json.loads((r/'Assets/Studio/scene-calibration.json').read_text())
models={x['id']:x for x in cal['cabinet']['models']}
assert models[13]['asset']!=models[14]['asset'] and models[14]['asset']=='cab_g12h_slant_4x12.png'
assert 'cabinets[14]=juce::ImageCache::getFromMemory(cab_g12h_slant_4x12_png' in (r/'Source/StudioRoomArt.h').read_text()
assert 'studioRoom.paintCabinet(g,r.toNearestInt(),model)' in e
assert 'add_test(NAME v0215 COMMAND srv_v0215_tests)' in cm
print('v0.21.5: shared sources, append-only parameter layout, IR loader, NAM bank, slant sprite, MIDI and test wiring passed.')
