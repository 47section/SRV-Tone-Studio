"""Check that the shared geometry reaches the live controls and both targets."""
from pathlib import Path
p=Path(__file__).resolve().parents[1]
e=(p/'Source/PluginEditor.cpp').read_text()
a=(p/'Source/PedalPhotoArt.h').read_text()
f=(p/'Source/SignalFlowArt.h').read_text()
cm=(p/'CMakeLists.txt').read_text()
assert a.count('paintLamp(g,fRect(geo.led,p),on)')==3
assert 'const auto edge=srvUi::rackSourceEnd' in a or 'srvUi::rackSourceEnd(' in a
assert 'srvUi::photoRackEnd' in a
pad=e.split('if(photoPad){',1)[1].split('if(photoArt&&family>=0)',1)[0]
assert 'fillEllipse' not in pad and 'ON' in pad and 'STBY' in pad
assert 'srvPedal::cablePath' in e and 'if(!rack&&page==1)paintPedalFlow(g)' in e
assert '"FROM P"' in e and '"TO P"' in e and 'first+i+1' in e
assert 'pedalFlowBounds=body' in e and 'pedalFlowBounds={}' in e
assert 'srvVibeMode' in e and 'vibeCard(shell.w,shell.h)' in e
assert 'cream,2,treadle,treadle' in e
assert 'srvUi::auxRack(' in e and 'srvUi::midiCell(' in e
assert 'withSizeKeepingCentre(138,28)' in e
assert 'cabBackgroundMenu.setBounds(srvPedal::at(srvUi::appearanceSelector(' in e
assert 'ampBackgroundMenu.setBounds(srvPedal::at(srvUi::appearanceSelector(' in e
assert 'if(!standalone)arrow' in f and 'Main-routed, post-fader/pan' in f
assert 'Optional feedback returns the processed chain to its own input' in f
assert 'srv_v02110_tests' in cm and 'add_test(NAME v02110' in cm
print('v0.21.10 shared lamp, Uni-Vibe, rack margins, MIDI, cable order/page transitions, selector and signal flow wiring passed.')
