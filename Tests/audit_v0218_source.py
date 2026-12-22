"""Verify wiring and asset inclusion, not a live Windows GUI test."""
from pathlib import Path
from PIL import Image
p=Path(__file__).resolve().parents[1]
e=(p/'Source/PluginEditor.cpp').read_text()
d=(p/'DSP/Board.h').read_text()
proc=(p/'Source/PluginProcessor.cpp').read_text()
cm=(p/'CMakeLists.txt').read_text()
assert 'vibeMode,vibeInstall,vibePos,vibeVolume,BoardCount' in d
assert proc.index('srv::octCircuit,srv::vibeInstall')<proc.index('for(const auto& spec:srv::midiSpecs)add(')<proc.index('srv::vibeInstall,srv::BoardCount')
assert 'oldInstall.isValid()' in proc and 'vibeInstalled(p.lanes[l].board)' in proc
assert 'studioPedalOrder(v)' in e and 'setStudioPedalOrder(v,o)' in e
assert 'srv::freePedalSlot(mask,family,page==1)' in e and '" #2"' not in e
assert 'proc.set(srv::boardId(bl,srv::vibeInstall),2)' in e
assert 'c->combo.addItem(channel?"Omni":"Off",1)' in e and 'c.combo.setBounds(cell.removeFromTop(30).withSizeKeepingCentre(138,28))' in e
assert 'amp.getRootMenu()->addSubMenu' in e and 'cb.getRootMenu()->addSubMenu' in e
assert 'ampBackgroundMenu.onChange=apply;cabBackgroundMenu.onChange=apply' in e
assert 'paintRegisteredBackground' in e and 'paintRegisteredBackground' in (p/'Source/StudioRoomArt.h').read_text()
assert 'paintVibe' in e and 'paintHistorical' in e and e.count('skin.pedalArt.paintRack')==3
assert {f.name for f in (p/'Assets/Backgrounds').glob('*.jpg')}=={'amp_background_1.jpg','amp_background_3.jpg','studio_original.jpg','studio_mirrored.jpg'}
for f in (p/'Assets/Backgrounds').glob('*.jpg'):
    assert str(f.relative_to(p)) in cm
    with Image.open(f) as im: assert im.width>1000 and im.height>500
for f in (p/'Assets/Pedals/Historical').glob('*.png'):
    assert str(f.relative_to(p)) in cm
    with Image.open(f) as im:
        assert im.mode=='RGBA' and im.getchannel('A').getextrema()==(0,255)
assert len(list((p/'Assets/Pedals/Historical').glob('*.png')))==18
assert 'srv_v0218_tests' in cm and 'add_test(NAME v0218' in cm
print('v0.21.8 append-only parameters, migration, real treadle, rack/pedal assets, asset grouping, MIDI dropdowns and retained background asset bindings passed.')
assert 'backgrounds[1]=juce::ImageCache::getFromMemory(amp_background_1_jpg' in e
assert 'backgrounds[3]=juce::ImageCache::getFromMemory(amp_background_3_jpg' in e
assert 'backgrounds[7]=juce::ImageCache::getFromMemory(studio_original_jpg' in e
assert 'backgrounds[8]=juce::ImageCache::getFromMemory(studio_mirrored_jpg' in e
assert 'ampOrigin.y+=srvRoom::ampFloorOffset' in e
assert 'srvRoom::ampFloorSeam' in e
assert 'c.slider.setColour(juce::Slider::textBoxBackgroundColourId,juce::Colours::transparentBlack)' in e
assert 'layoutEquipmentControl' in e and 'srvUi::photoRackCell' in e
assert 'srv_v0219_tests' in cm and 'add_test(NAME v0219' in cm
print('v0.21.9 sparse background IDs, grounded amp and bounded editable equipment control wiring passed.')
