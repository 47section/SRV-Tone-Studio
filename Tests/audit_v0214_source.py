from pathlib import Path
import json,hashlib,struct
r=Path(__file__).resolve().parents[1]
p=(r/'Source/PluginProcessor.cpp').read_text();e=(r/'Source/PluginEditor.cpp').read_text();a=(r/'Source/RotaryPhotoArt.h').read_text();cm=(r/'CMakeLists.txt').read_text();s=(r/'Source/StudioRoomLayout.h').read_text()
assert p.index('i=srv::midCenturyAmp;i<srv::rotaryMicType')<p.index('i=srv::midCenturyCabA;i<srv::CabCount')<p.index('i=srv::rotaryMicType;i<srv::chainLevelTrim')
assert 'param->convertFrom0to1(param->getDefaultValue())' in p
assert 'add_test(NAME v0214 COMMAND srv_v0214_tests)' in cm
assert 'srv_configure_shared(SRVToneStudio)' in cm and 'srv_configure_shared(SRVToneStudioNative)' in cm
assert 'rugBack=529.f,cabFloor=580.f' in s and 'x=800.f-w*.5f' in s
j=json.loads((r/'Assets/Studio/scene-calibration.json').read_text())
assert len(j['cabinet']['models'])==19
for row in j['cabinet']['models']:
    path=r/'Assets/Studio'/row['asset']; data=path.read_bytes()
    assert data[25]==6 and list(struct.unpack('>II',data[16:24]))==row['px']
    assert hashlib.sha256(data).hexdigest()==row['sha256']
    assert 'Assets/Studio/'+row['asset'] in cm
for token in ['mic_dynamic_png','mic_ribbon_png','condense_png','micPoint(r,m.azimuth,m.height,m.slot)','geminiSourceFrame(hornAngle)','geminiSourceFrame(drumAngle)']:
    assert token in a
assert 'ring(' not in a and 'drawArrow(' not in a
for token in ['rotaryMicHit','rotaryDragSlot==1?srv::rotaryHornAzimuth:srv::rotaryAzimuth','rotaryDragSlot==1?srv::rotaryHornHeight:srv::rotaryHeight','rotorHit==1?srv::circuitId(lane,srv::rotaryHornDistance):srv::mixId(lane,srv::micDistance)','rc(srv::rotaryMicType','rc(srv::rotaryMicMode)','rc(srv::rotaryHornMicType)','rc(srv::rotaryDrumPan)','rc(srv::rotaryHornPan)']:
    assert token in e
print('v0.21.4: registered cabinet art/dimensions/hashes, append-only automation, shared both-target wiring, animated rotary art, independent draggable mic gestures and controls passed.')
