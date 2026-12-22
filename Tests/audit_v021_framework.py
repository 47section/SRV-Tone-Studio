"""Static JUCE wiring and research catalogue release gates."""
import json
from pathlib import Path
r=Path(__file__).resolve().parents[1]
editor=(r/'Source/PluginEditor.cpp').read_text()
header=(r/'Source/PluginEditor.h').read_text()
catalog=(r/'Source/FactoryArtistCatalog.h').read_text()
browser=(r/'Source/PresetBrowserLayout.h').read_text()
proc=(r/'Source/PluginProcessor.cpp').read_text()
cmake=(r/'CMakeLists.txt').read_text()
def body(start,end):
    return editor.split(start,1)[1].split(end,1)[0]
constructor=body('::SRVToneStudioAudioProcessorEditor(SRVToneStudioAudioProcessor& p)','::~SRVToneStudioAudioProcessorEditor')
refresh=body('::refreshBrowser(){','::refreshPreset(){')
preset=body('::presetSelected(){','::loadUser(')
load=body('::loadUser(const juce::File& f){','::saveUser(')
save=body('::saveUser(const juce::File& f){','::toggleFavourite(){')
timer=body('::timerCallback(){','void SRVToneStudioAudioProcessorEditor::')
assert 'srvBrowser::PresetSelection presetSelection;' in header
assert 'preset.setTextWhenNothingSelected(juce::String())' in constructor
assert 'presetSelection.explicitChoice()' not in constructor+refresh+timer
assert 'preset.setSelectedId(presetSelection.displayId(selected),juce::dontSendNotification)' in refresh
assert 'proc.setCurrentProgram' not in constructor+refresh+timer
assert 'proc.setCurrentProgram(id-1);presetSelection.explicitChoice();refreshPreset()' in preset
assert 'proc.restoreState' in load and 'activeUser=f;presetSelection.explicitChoice()' in load
assert 'f.replaceWithData' in save and 'activeUser=f;presetSelection.explicitChoice()' in save
assert 'safe->presetSelection.explicitChoice()' in editor
assert 'if(presetSelection.chosen&&!srvBrowser::showsArtist' in timer
assert '!preset.isPopupActive()&&!bank.isPopupActive()' in timer
assert 'bank.addItem(srvBrowser::artistName(srvBrowser::JimiHendrix),srvBrowser::JimiHendrixBank)' in constructor
assert 'Presets under development - research only' not in refresh
assert 'hendrixEras' in refresh and 'hendrixEraName' in refresh
assert 'id==srvBrowser::researchNoticeMenuId' in preset
assert 'factoryMetadata(i)' in refresh and 'factoryMetadata(lastProgram)' in editor
assert 'srv::programSource(programIndex)' in catalog and 'metadataForStableId' in catalog
assert '>=srv::srvProgramCount()' not in browser
assert 'state.setProperty("factoryBase",program.load()' in proc
assert 'srv_v021_tests' in cmake and 'add_test(NAME v021 COMMAND srv_v021_tests)' in cmake
manifest=json.loads((r/'Docs/CircuitReferenceManifest.json').read_text())
plan=json.loads((r/'Docs/HendrixPresetPlan.json').read_text())
refs={x['id']:x for x in manifest['references']}
assert len(refs)==len(manifest['references'])==20
assert all(x['hardware_match']=='not_established' and bool(x['runtime_id'])==x['enabled'] for x in refs.values())
assert sum(x['enabled'] for x in refs.values())==20
assert all(s in manifest['sources'] for x in refs.values() for s in x['source_ids'])
assert '08855' in refs['amp.filmosound_385_08855']['reference_variant']
assert '185.11040' in refs['amp.silvertone_1484_11040']['reference_variant']
assert len(plan['presets'])==25 and len({x['plan_id'] for x in plan['presets']})==25
assert all(x['enabled'] and x['program_id']==133+i and x['program_index']==132+i for i,x in enumerate(plan['presets']))
for x in plan['presets']:
    assert refs[x['amp_reference']]['kind']=='amp'
    assert refs[x['cab_reference']]['kind']=='cabinet'
    assert all(refs[y]['kind'] in ('pedal','effect') for y in x['pedal_effect_references'])
assert len({x['plan_id'] for x in plan['presets'] if 'voodoo' in x['plan_id']})==2
assert all(a['target'] in refs and (a['runtime_asset'] is None or (r/a['runtime_asset']).exists()) for a in manifest['artwork'])
print("v0.21.0 startup/display wiring, selection/restore paths, playable Hendrix bank, 20 reference records and 25 playable song plans passed.")
