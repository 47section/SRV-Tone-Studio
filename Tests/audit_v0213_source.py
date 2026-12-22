"""Verify new raster geometry, transparent PNG encoding, unchanged target wiring."""
import hashlib, json, struct
from pathlib import Path
p=Path(__file__).resolve().parents[1]
cm=(p/'CMakeLists.txt').read_text()
art=(p/'Source/AmpPhotoArt.h').read_text()
layout=(p/'Source/AmpPanelLayout.h').read_text()
editor=(p/'Source/PluginEditor.cpp').read_text()
assert 'project(SRVToneStudio VERSION 0.21.10' in cm
assert 'add_test(NAME v0213 COMMAND srv_v0213_tests)' in cm
assert 'g.reduceClipRegion(at(geo.plate,origin))' in art
assert 'juce::Image(juce::Image::ARGB,artRect.getWidth(),artRect.getHeight(),true)' in editor
assert 'srvAmp::knobGeometry(ampGeometry,displayModel' in editor
assert 'model==Filmosound385&&n==2' in layout
assert 'Sh_filmo,560,1718,916' in layout
m=json.loads((p/'Docs/CircuitReferenceManifest.json').read_text())
for f,wh in [('filmosound385',(1718,916)),('silvertone1484',(1540,519))]:
 name=f'Assets/Amp/HeadShells/{f}_shell.png'
 data=(p/name).read_bytes()
 assert name in cm and data[:8]==b'\x89PNG\r\n\x1a\n'
 assert struct.unpack('>II',data[16:24])==wh and data[25]==6
 row=next(x for x in m['artwork'] if x.get('shell_asset')==name)
 assert row['shell_sha256']==hashlib.sha256(data).hexdigest()
assert 'srv_configure_shared(SRVToneStudio)' in cm and 'srv_configure_shared(SRVToneStudioNative)' in cm
print('Shared image registration, RGBA shell encoding and SHA-256, live panel sizing, both build targets and v0.21.3 test wiring passed.')
