"""Static source checks for built-in label encoding and navigation wiring.
Run with python Tests/audit_ui_text.py. User filenames are not modified.
This does not render JUCE or validate an actual DAW's font behavior.
"""
from pathlib import Path

root = Path(__file__).resolve().parents[1]
files = [p for directory in ("Source", "DSP") for p in (root / directory).iterdir()
         if p.suffix in (".cpp", ".h")]
for p in files:
    bad = [n for n, c in enumerate(p.read_bytes()) if c not in (9, 10, 13) and not 32 <= c <= 126]
    assert not bad, f"{p.name}: non-ASCII/control bytes at {bad[:8]}"
editor = (root / "Source/PluginEditor.cpp").read_text()
header = (root / "Source/PluginEditor.h").read_text()
assert "std::array<juce::TextButton,7> tabs" in header
assert "page==7" not in editor and "tabOrder[]{0,6,1,2,3,5,4}" in editor
assert editor.count("if(mixerView==3)") == 3  # create, layout, paint
assert "mixerRouting.onClick=[this]{setMixerView(3);};" in editor
assert "mixerRouting.setVisible(page==0)" in editor
assert "mixerRouting.setToggleState(mixerView==3" in editor
assert "mixerAux.setBounds(toolbar.removeFromLeft(123).reduced(2));mixerRouting.setBounds" in editor
assert "srv::cabId(l,srv::laneRoute),l,l" in editor
assert editor.count("srvArt::rackPowerBounds(") == 3
assert "0x2605" not in editor and "0x2606" not in editor
print(f"{len(files)} application C++ files: printable ASCII only; routing and rack layout wiring checks passed.")
# The photo view uses the same native-editability condition for pictures,
# mouse-drag and the numerical microphone controls, and masks disabled Cab B.
assert "srvCabUi::nativeEditable(cv(srv::cabMode)>.5f,cab" in editor
assert "if(srvCabUi::cabinetPreview(dual,i,fullRig(),irSelected(i),proc.localReady(lane,false,i),cab))" in editor
assert "studioRoom.paintCabinet(g,cabPicture[i],cab)" in editor
assert "micThumbs" not in editor and "drawMicrophone(g,cabPhotos" not in editor
assert "if(!nativeCabActive(dragCab)){endMicDrag();return;}" in editor
assert "cabPhotos.load();" not in editor
cmake=(root/"CMakeLists.txt").read_text()
assert "VERSION 0.21.10" in cmake and "SRVAmpImageData SRVHeadShellImageData SRVStudioRoomImageData SRVPedalImageData SRVPanelImageData SRVRotaryImageData juce::" in cmake
for name in ("fender_4x10","fender_1x15","fender_2x12","leslie_rotary","sm57","ribbon"):
    asset=root/"Assets/CabMic"/(name+".png")
    assert asset.exists() and asset.read_bytes()[:8]==b"\x89PNG\r\n\x1a\n"
    assert f"Assets/CabMic/{name}.png" not in cmake
print("Shared cabinet artwork, legacy asset retention, masking and mouse wiring checks passed.")

# The studio room uses the existing parameter gestures and IDs, not a second state.
assert "if(roomView){layoutStudio(body);return;}" in editor
assert "if(roomView){paintStudio(g);return;}" in editor
assert "roomCabByLane[lane]=0" in editor
assert "if(!nativeCabActive(cab))return;" in editor
assert "if(dragRoom&&(!nativeCabActive(dragCab)" in editor
assert "beginMicDrag(cab,m,base>=0||event.mods.isShiftDown());" in editor
assert "dragRoomInitial=roomMic(cab,m)" in editor
assert "proc.set(dragIds[0],m.z)" in editor
assert "proc.set(dragIds[1],m.x<0.f?0.f:1.f)" in editor
assert "const auto id=srv::cabId(lane,srv::micAxes[cab][m].distance);" in editor
assert "studioRoom.paint(g,roomRect,model,preview,native" in editor
assert "studioRoom.load();" in editor
assert "roomGuidesButton.onClick=[this]{repaint();}" in editor
assert "void mouseWheelMove(" in header
assert "roomView=true" in header
for name in ("studio_background","stand_base","cab_american_4x10","cab_american_1x15",
             "cab_american_2x12","cab_rotary_1x10","mic_dynamic","mic_ribbon","condense"):
    asset=root/"Assets/Studio"/(name+".png")
    assert asset.exists() and asset.read_bytes()[:8]==bytes((137,80,78,71,13,10,26,10))
    assert f"Assets/Studio/{name}.png" in cmake
print("Studio room asset, view, live mic gesture and state-mask wiring checks passed.")

assert "srv::studioPedalMask(board)" in editor and "ensureCustomBoard(bl,i);" in editor
assert "int(srv::fxValue(currentFX(),srv::fxMask))" in editor
assert 'on?"ON":"STBY"' in editor
assert 'mainMeters[ch]*.84f,proc.mainOutputPeaks[ch].exchange(0)' in editor
assert 'srvUi::mainStrip(masterW,area.getHeight(),!legacy())' in editor
processor=(root/"Source/PluginProcessor.cpp").read_text()
assert "for(size_t i=0;i<srv::mainLeft;++i)add" in processor
assert "for(size_t i=srv::mainLeft;i<srv::MainCount;++i)add" in processor
assert "schema!=11&&schema!=12" in processor
assert "hold(mainOutputPeaks[ch],lr[ch])" in processor
print("Standby, stereo meter/fader and append-only parameter wiring checks passed.")

# All existing lane devices use a single image-backed enclosure and actual
# on-state / parameter attachment; rack equipment keeps its previous UI.
assert 'skin.pedalArt.paintHistorical(g,pedalCards[size_t(i)],i%13,artVariant(i),srv::deviceDescription(i).count,switches[i]&&switches[i]->getToggleState(),name)' in editor
assert 'switches[i]->photoArt=&skin.pedalArt' in editor
assert 'c.slider.getProperties().set("srvPedalKnob",knob)' in editor and 'srvPedal::style(family).knob,treadle' in editor
assert 'if(photoArt&&family>=0){photoArt->paintSwitch(g,r,family,on,hover,down,photoInk);return;}' in editor
assert 'if(pedalStyle>0&&pedalArt.paintKnob' in editor
assert 'srv::boardId(bl,d.on)' in editor and 'ensureCustomBoard(bl,i)' in editor
art=(root/"Source/StudioRoomArt.h").read_text()
assert 'm.type==0?dynamic:m.type==1?ribbon:condenser' in art
assert 'condenserSprite(juce::ImageCache::getFromMemory(condense_png,condense_pngSize))' in art
assert 'cabinetMicType(cab,0)==2||cabinetMicType(cab,1)==2' not in editor
for name in ("enclosure_sheet","metal_enclosure","pedal_reference"):
    asset=root/"Assets/Pedals"/(name+".png")
    assert asset.exists() and asset.read_bytes()[:8]==bytes((137,80,78,71,13,10,26,10))
    assert f"Assets/Pedals/{name}.png" in cmake
print("Pedal photo asset/controls, live standby and shared condenser wiring passed.")

# All photo image draws must be independent of preceding translucent fills.
pedal = (root/"Source/PedalPhotoArt.h").read_text()
assert "CachedCase" not in pedal and "cache.image" not in pedal
assert "g.setOpacity(1.f);g.drawImageAt(src" in pedal
assert "g.setOpacity(1.f);\n    g.drawImage(im,area" in pedal
assert "g.setOpacity(1.f);g.drawImageTransformed(im,transform)" in pedal
assert "if(im.isValid())drawPhoto(g,im,outer)" in pedal
assert "if(im.isValid())drawPhoto(g,im,button)" in pedal
assert "mediumResamplingQuality" not in pedal
assert pedal.count("juce::Graphics::ScopedSaveState") == 6
# Hierarchy, non-mutating empty artist navigation and legacy user data path.
assert 'root->addSubMenu("Artists",artists)' in editor
assert editor.index('artists.addSubMenu(srvBrowser::artistName(srvBrowser::StevieRayVaughan)') < editor.index('artists.addSubMenu(srvBrowser::artistName(srvBrowser::EricClapton)')
assert "Legacy archive (original versions)" in editor and "Experiments (optional gear)" in editor
assert 'srvBrowser::factoryMenuId(i)' in editor
assert 'srv::stableProgramId(i)' in editor
assert 'getChildFile("SRV Tone Studio").getChildFile("Presets")' in editor
assert 'g.drawText("Vintage Blues Tone Studio"' in editor and 'v0.21.10  |' in editor
assert 'PRODUCT_NAME "Vintage Blues Tone Studio"' in cmake
for identity in ('BUNDLE_ID "com.srvtonestudio.plugin"', 'PLUGIN_MANUFACTURER_CODE SRVT', 'PLUGIN_CODE SRV1'):
    assert identity in cmake
assert 'Vintage Blues Tone Studio.vst3' in (root/"build-windows-x64.bat").read_text()
assert 'Vintage Blues Tone Studio.vst3/Contents/x86_64-win/Vintage Blues Tone Studio.vst3' in (root/".github/workflows/windows-vst3.yml").read_text()
print("Full-opacity direct photo rendering, artist hierarchy, legacy data path, product name and VST3 identity wiring passed.")

# New lane overview assets, selector and appended host IDs.
assert 'lanePanels.paint(g,head.toNearestInt(),summaryModel,on)' in editor
assert 'addAmp(11,1,"Bluesbreaker 1962 (KT66 circuit)")' in editor
assert 'bbSelected(lane)?11' in editor and 'srv::bbMode),1' in editor
assert 'i=srv::sss002Mode;i<srv::bbMode' in processor
assert processor.index('i=srv::mainLeft;i<srv::MainCount') < processor.index('i=srv::bbMode;i<srv::eraAmp')
assert 'schema!=12&&schema!=13' in processor
laneart=(root/"Source/LanePanelArt.h").read_text()
assert 'g.setOpacity(1.f);g.drawImage' in laneart
for panel in ("super","vibro","twin","dumbo","major","club","bluesbreaker"):
    f=root/"Assets/Panels"/(panel+".png")
    assert f.read_bytes()[:8]==bytes((137,80,78,71,13,10,26,10))
    assert f"Assets/Panels/{panel}.png" in cmake
print("Lane panel assets, full-opacity overview, Bluesbreaker selector and appended state wiring passed.")
assert 'if(isPopupActive()||id==lastModel)return;' in (root/'Source/PluginEditor.h').read_text()
assert 'if(changes&&!popup' in editor
assert 'menu.setEnabled(!fullRig())' in editor
assert 'invalidateModel();safe->rebuildControls()' in editor
for cabinet in ('cab_boutique_4x12','cab_british_4x12'):
    f=root/'Assets/Studio'/(cabinet+'.png')
    assert f.read_bytes()[:8]==b'\x89PNG\r\n\x1a\n' and (cabinet+'.png') in cmake
assert 'srv::baseBoardCount,srv::wahCircuit' in processor and '"schema",16' in processor
print('v0.17.1: changed-only model menu sync, popup guard, full-rig NAM guard, appended parameters and 4x12 artwork passed.')

# Vintage amp and cab menu bindings and embedded pictures.
assert "addAmp(11+m,vintageGroups[m],srv::vintage::name(m))" in editor
assert "menu[groups[m]].addItem(m<7?m+1:m+2,m<7?names[m]:juce::String(srv::cabNames[m]))" in editor
assert "srv::deviceDescription(i,page==1)" in editor
assert "srv::wahCircuit,srv::octCircuit" in processor
for cabinet in ("cab_greenback_4x12","cab_tweed_1x8","cab_jbl_2x12","cab_alnico_2x12","cab_jbl_2x15","cab_blackface_1x8"):
    assert (root/"Assets/Studio"/(cabinet+".png")).read_bytes()[:8] == b"\x89PNG\r\n\x1a\n"
    assert cabinet+".png" in cmake
print("v0.18: vintage amplifier and cabinet menus, append-only variant IDs and all six cabinet sprites verified.")

# All seven missing amplifier summaries now use their own image rather than
# a generated text-only badge. Each is embedded with an actual lamp mapping.
import struct
vintage_panels = ("jtm100","champ5f1","hd130","ac30","dual_showman","super_lead","silver_champ")
panel_sizes = (160,154,135,140,129,151,155)
for panel, height in zip(vintage_panels,panel_sizes):
    data=(root/"Assets/Panels"/(panel+".png")).read_bytes()
    assert data[:8]==b"\x89PNG\r\n\x1a\n"
    assert struct.unpack(">II",data[16:24])==(1536,height)
    assert f"Assets/Panels/{panel}.png" in cmake
    assert f"{panel}_png,{panel}_pngSize" in laneart
assert "if(model>srvAmp::Bluesbreaker)" not in laneart
assert "srv::archivedProgram(i)" in editor and "srvBrowser::factoryMetadata(i)" in editor
assert "srv::programSource(programIndex)" in (root/"Source/FactoryArtistCatalog.h").read_text()
assert "proc.setCurrentProgram(id-1)" in editor # do not redirect legacy selection
print("v0.19.0: seven distinct embedded panel assets, archive selection and original program IDs verified.")

assert "modeAttach" not in header and "mode.isPopupActive()" not in editor
assert "if(legacy()&&l!=0)return;" in editor
assert "compatibility.setVisible(legacy())" in editor
assert all("Tone Lane" not in p.read_text() for p in files)
assert "srvRoom::hitDepth" in editor and "srvRoom::dragBaseDepth" in editor
assert "depthMarker(g,poses[focus],true)" in art
assert "paintBoard(" not in editor and "pedalBoardRect" not in editor
assert "addControl(srv::boardSpecs[srv::modularBoard]" not in editor
assert "convertPedals.setVisible(true)" in editor
for asset in ("ac30","dual_showman","hd130","dumbo_triple_s"):
    assert (root/"Assets/Amp"/(asset+".png")).read_bytes()[:8]==b"\x89PNG\r\n\x1a\n"
    assert f"Assets/Amp/{asset}.png" in cmake
assert "Assets/Pedals/pedalboard.png" not in cmake
for asset in ("dual_rotor","single_rotor"):
    assert (root/"Assets/Rotary"/(asset+".png")).read_bytes()[:8]==b"\x89PNG\r\n\x1a\n"
    assert f"Assets/Rotary/{asset}.png" in cmake
assert "rotaryArt.paint(g,rotaryPicture" in editor and "hornMotorAngles()" in processor
print("v0.20.0: original engine compatibility, Signal Chain labels, no pedalboard selector or artwork, rotary telemetry and amplifier images verified.")

# v0.20.1: one shell raster, all mappings, live panel stays in blank face.
ampart=(root/"Source/AmpPhotoArt.h").read_text()
paintbase=ampart.split("inline void paintBase(",1)[1].split("inline void paintPower(",1)[0]
assert paintbase.count("g.drawImage(image,o,")==1
assert "slice(g,image" not in paintbase and "shellTexture" not in ampart
assert "ampImage=srvAmp::loadShell(shellAsset)" in editor
assert "auto im=srvAmp::loadPhoto(p.asset)" in laneart
for name in ("blackface","twin","tweed","boutique","major","club","generic","ac30","hd130"):
    f=root/"Assets/Amp/HeadShells"/(name+"_shell.png")
    data=f.read_bytes()
    assert data[:8]==b"\x89PNG\r\n\x1a\n"
    assert struct.unpack(">II",data[16:24])==(1200,357)
    # Historical source artwork is retained but not embedded in v0.21.7.
    assert f.is_file()
assert "mixerFlow.onClick=[this]{setMixerView(4);};" in editor
assert "mixerFlow.setVisible(page==0);" in editor
assert "mixerFlow.setToggleState(mixerView==4" in editor
assert "mixerFlow.setBounds(toolbar.removeFromLeft(126)" in editor
assert "srvFlow::paint(g,workspace.reduced(10).withTrimmedTop(34),standalone,legacy())" in editor
flow=(root/"Source/SignalFlowArt.h").read_text()
for name in ("Pickup loading","Global pedals","Amp / NAM","Cab / IR + rotary","Post-cab effects","Aux A / B reverb","Main stereo sum","Independent DAW stems"):
    assert name in flow
assert "Dotted lines: independent routing choices." in flow and "Full-rig NAM bypasses native cab / rotary." in flow
assert "Full-rig NAM: rotary bypassed" in editor and "!fullRig()&&rotaryModel()>0" in header
print("v0.20.1: nine unbroken photo shell assets, original panel preservation, fifth Mixer subtab, routing topology and rotary masks passed.")

# v0.20.2: capture EQ is append-only and the asset animation is driven by DSP.
nt=(root/"DSP/NamTone.h").read_text()
eng=(root/"DSP/Engine.h").read_text()
rig=(root/"DSP/RigEngine.h").read_text()
rotart=(root/"Source/RotaryPhotoArt.h").read_text()
layout=(root/"Source/AmpPanelLayout.h").read_text()
assert '"namTone"' in nt and '"volume","Volume"' in nt
assert 'rawNamTone[l][i]=parameters.getRawParameterValue' in processor
assert 'p.lanes[l].namTone[i]=rawNamTone[l][i]->load' in processor
assert 'set(srv::namToneId(l,i),p.lanes[l].namTone[i])' in processor
assert processor.index('srv::namToneSpecs[i],srv::namToneId(l,i)') > processor.index('srv::wahCircuit,srv::octCircuit')
assert processor.index('param->getDefaultValue()') < processor.index('node.setProperty("value",v')
assert 'if(externalAmp)x=namToneChannels[size_t(ch)].tick' in eng
assert 'opts.namTone=&settings.lanes[0].namTone' in rig and 'o.namTone=&config.namTone' in rig
assert 'addControl(srv::namToneSpecs[i],srv::namToneId(lane,i),0,-1,false)' in editor
assert 'Post-capture volume and EQ' in editor
assert 'NAM CAPTURE' in laneart and 'crop(srvAmp::Nam)' not in laneart
assert 'model==AC30?width' not in layout
for asset,dims in (("animated_cabinet",(320,360)),("horn_atlas",(1008,440)),("drum_atlas",(1344,404))):
    data=(root/"Assets/Rotary"/(asset+".png")).read_bytes()
    assert data[:8]==b"\x89PNG\r\n\x1a\n" and struct.unpack(">II",data[16:24])==dims
    assert f"Assets/Rotary/{asset}.png" in cmake
    assert f"{asset}_png,{asset}_pngSize" in rotart
assert 'sprite(g,hornAtlas,r,upper,hornAngle)' in rotart and 'sprite(g,drumAtlas,r,lower,drumAngle)' in rotart
assert 'rotaryDisplay[i].update(animate,rotorAngle[i],proc.hornAngles[i].load())' in editor
assert 'rotaryDisplay[lane].drum,rotaryDisplay[lane].horn' in editor
print("v0.20.2: NAM tone binding and defaults, generic faceplate, normalized panel placement, and independent rotary atlas binding passed.")
# v0.20.4: the original photo, not recreated 3D rotors, is embedded.
for name,wh in {"gemini_photo_base":(360,524),"gemini_photo_horn":(1428,790),"gemini_photo_drum":(1410,790)}.items():
    p=root/"Assets/Rotary"/(name+".png")
    assert struct.unpack(">II",p.read_bytes()[16:24])==wh
    assert f"Assets/Rotary/{name}.png" in cmake
    assert f"{name}_png,{name}_pngSize" in rotart
assert "spriteFrame(g,geminiHornAtlas,r,geminiPhotoUpper,geminiSourceFrame(hornAngle),geminiPhotoCanvas)" in rotart
assert "spriteFrame(g,geminiDrumAtlas,r,geminiPhotoLower,geminiSourceFrame(drumAngle),geminiPhotoCanvas)" in rotart
assert "gemini_horn_atlas.png" not in cmake and "gemini_drum_atlas.png" not in cmake
assert "if(rotaryDualLayout)rotaryArt.loadGemini();" in editor
assert "rotaryFrameTimer.startTimerHz(60)" in editor
assert "pictureBounds(artRect.reduced(0,4),rotaryDualLayout)" in editor
assert "repaint(rotaryPicture.getSmallestIntegerContainer())" in editor
print("v0.20.4: original photo atlas dimensions, independent source-phase lookup, lazy decode, fitted MIC geometry and refresh wiring passed.")
