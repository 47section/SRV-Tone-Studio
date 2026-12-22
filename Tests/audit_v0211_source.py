"""Source-only editor, build, automation and state checks (not a Windows GUI test)."""
from pathlib import Path
r=Path(__file__).resolve().parents[1]
e=(r/'Source/PluginEditor.cpp').read_text()
p=(r/'Source/PluginProcessor.cpp').read_text()
c=(r/'CMakeLists.txt').read_text()
b=(r/'build-native-windows-x64.bat').read_text()
v=(r/'DSP/Board.h').read_text()
assert 'amp.addItem("NAM capture",9)' not in e
assert 'ampMenus[lane].syncModel(namSelected()?0:' in e
assert 'NAM capture (loaded)' in e and 'NAM capture (unavailable)' in e
assert 'if(file!=juce::File())safe->status.setText(safe->proc.loadLocal' in e
assert p.index('auto backend=srv::local::loadNAM')<p.index('set(srv::fxId(l,srv::namOn),1);')
assert 'if(nam){set(srv::fxId(l,srv::namCab)' in p
assert 'srvAmpToggle' in e and 'switchCell(ampGeometry.switches' in e and 'c->ba=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>' in e
assert 'srv::wahCircuit,srv::octCircuit' in p and 'i=srv::eraAmp;i<srv::hendrixAmp' in p and 'i=srv::eraCabA;i<srv::hendrixCabA' in p
assert p.index('srv::namToneSpecs[i],srv::namToneId(l,i)')<p.index('i=srv::hendrixAmp;i<srv::midCenturyAmp')<p.index('srv::octCircuit,srv::vibeInstall')
assert 'JUCE_ASIO=1' in c and 'JUCE_ASIO=0' in c and 'set(SRV_JUCE_TAG 8.0.11)' in c and 'set(SRV_JUCE_TAG 8.0.6)' in c
assert 'SRV_ENABLE_ASIO=ON' in b and 'if not defined SRV_ENABLE_ASIO' in b
assert 'family==3)proc.set(srv::boardId(bl,copy?srv::copy_octCircuit:srv::octCircuit)' in e
assert 'family==5)proc.set(srv::boardId(bl,copy?srv::copy_siCircuit:srv::siCircuit)' in e
assert 'vibe.configure(vibeActive(v)' in v
assert 'addAmp(10,2,"Steel String Singer #002")' in e and 'addAmp(11,1,"Bluesbreaker 1962 (KT66 circuit)")' in e
print("NAM loader-only, switch bank, append-only IDs, direct variant install and native default-ASIO source checks passed.")
