# Vintage Blues Tone Studio — v0.21.10 Standalone and VST3 Edition
## Windows x64 native application and VST3 source

## Standalone Edition

This is a separate Windows x64 desktop program using the shared v0.21.10 editor, processor and all 157 factory presets directly. A DAW, installed VST3 binary and plugin-scanning host are not required. The VST3 uses the same v0.21.10 shared DSP, editor, assets and settings.

### Build and run (Windows)

1. Extract this ZIP into a new directory. Install Visual Studio 2022 with Desktop development with C++, CMake tools, and Git for Windows (or use a local JUCE 8.0.11+ checkout for native ASIO).
2. Close any open Vintage Blues Tone Studio Standalone window before rebuilding. Run **build-native-windows-x64.bat**. It configures the x64 native target, builds Release, runs the DSP and native monitor tests, and then runs a hardware-free smoke test of the actual desktop executable.
3. On success, open **dist-native/Vintage Blues Tone Studio Standalone.exe** directly. No VST3 installation or DAW rescan is needed.
4. On the first launch, Audio Settings opens. Choose the actual guitar interface and exactly one dry instrument input, plus a stereo output pair (single output also supported). Begin with 48 kHz and a 128- or 256-sample buffer if supported; increase the buffer if your interface glitches.
5. Select Back to studio, set your physical headphone/monitor level low, and press Enable monitor. The app always starts muted, and again after device changes/restarts; the independent monitor trim starts at -12 dB even when the saved rig has a high Master setting. The guitar input still reaches the simulated rig and meters while the app monitor is muted.
6. The Mixer, pedals, amps, Cabinet/Mic Studio, Vibratone, effects, NAM/IR loaders and artist preset browser retain the original controls, with the new Signal Flow subtab and refreshed artwork. Existing .srvtone preset files and favourites remain accessible. Standalone automatically remembers your last rig on a clean exit, and offers Save session.

For a detailed guide, including default ASIO, routing, persistence, limitations, troubleshooting, validation and acceptance steps, see [Standalone Windows guide](Docs/Standalone_Windows_Guide.md).

Neither Windows binary has been compiled in the portable Linux validation environment. This ZIP is source, not a signed installer. Separate Windows build scripts and CI workflows compile and test each target.

### Build and install the VST3 (Windows)
1. Extract into a fresh directory; close REAPER or other DAW.
2. Run **build-windows-x64.bat** to compile the x64 VST3 and run the DSP tests.
3. Back up the previous plugin and copy the entire **dist/Vintage Blues Tone Studio.vst3** bundle into your usual VST3 folder (typically C:/Program Files/Common Files/VST3). Do not leave two installed copies with the same plugin identity.
4. Rescan your DAW, open a copy of a saved session and confirm the header shows v0.21.10. Check all four signal chains, automation recall, new amplifiers/cabinets, Blackface toggles and rotary graphics.

## New in v0.21.10 — both editions

- Registered a single pedal status lamp to the exposed face of each device. Repositioned Uni-Vibe controls, mode, bypass and speed treadle independently of the silver connector panel.
- Added left-to-right, numbered pedal path cables, with return connections between rows and continuation markers across pages; fixed-board compatibility views describe their original signal order.
- Compact Aux returns and rack controls, clear mounting-screw margins, centered narrower MIDI wah assignment selectors.
- Same top-right background selector placement in Amplifier and Cabinet/Mic; updated Signal Flow to distinguish DAW stems, main stereo, auxiliary sends and the isolated feedback return.
- Shared DSP, 157 factory preset definitions, parameter IDs and session compatibility remain unchanged. See [v0.21.10 release notes](Docs/v0.21.10_Release_Notes.md).

## New in v0.21.9 — both editions (historical)

- Pedal-family-specific photo geometry preserving enclosure aspect ratios and relative sizes; round fuzz housings are wider than compact overdrives. Corrected Fuzz Face, Tone Bender, Octavia, Rangemaster, wah, Uni-Vibe, and compact drive controls. Six pedals per visual page for readable controls; the underlying chain capacity and duplicate-pedal identities are unchanged.
- Smaller photographic potentiometers, transparent editable numeric fields, compact on-face switch caps, and readable contrast. Separate software wah controls remain beside the physical treadle. Global Pedals, Effects and Aux rack modules share centered controls and bounded title/power/action regions.
- Amp artwork, panel, controls and power indicator move together to the floor datum, with a contact shadow on photo backgrounds. The amp model artwork and panel registration remain intact.
- Amplifier backgrounds: Original, Dark wood slats, Natural wood studio, Symmetric studio. Cabinet/Mic backgrounds: Original, Natural wood studio, Studio with rug, Symmetric studio. Unsupported saved appearance IDs return to Original. Unused background assets are excluded from the new package.
- Audio DSP, preset definitions, automation identifiers and processor bindings unchanged from v0.21.8. See [v0.21.9 release notes and acceptance checklist](Docs/v0.21.9_Release_Notes.md).

## New in v0.21.8 — both editions (historical)

- Historical-style rack faces for Global Pedals, Effects and Aux returns, and distinct lane pedal enclosures for the vintage wah/fuzz/boost, three Tube Screamer variants, Bluesbreaker, Timmy and Gladio families. Gate, compressor and ordinary clean boost retain their existing generic enclosures. All live controls are separate from the photo.
- Uni-Vibe now appears as a centered, reorderable two-piece effect with its own speed treadle, volume, intensity, chorus/vibrato toggle and standby switch. One per lane. Existing active patches are promoted to installed status at their original last-pedal position; unity volume is the default. Standby retains the unit.
- Duplicate pedal families have one menu entry regardless of whether one or two instances are installed, and are unavailable once both slots are occupied. Variants share the two-slot family pool. Standby counts as occupied. Removing either instance restores availability.
- Grouped amplifier, cabinet, pedal and effect selectors, retaining all pre-existing IDs and excluding direct NAM/IR choices.
- Mixer MIDI dropdowns for Omni/1–16, and Off/CC 0–127 for Global and Chains A–D. The existing CC mapping and response are unchanged. Select Manual mode on the wah.
- Eight supplied room photographs selectable independently from Amplifier and Cabinet/Mic (Studio and Precision); Original view remains the default. Preferences persist in appearance-v1.txt next to the existing user preset folder, not in presets or DAW automation. Floor seams are registered to the cabinet datum; background selection has no audio impact.
- Feedback/looping remains unchanged and is deferred for a dedicated design and listening review. No claim of repair is made in this release.
- All 157 factory presets retained, with unchanged IDs and 4,096-sample stereo regression renders bit-for-bit identical to v0.21.7. See the release validation and acceptance guide in Docs/v0.21.8_Release_Notes.md.

## New in v0.21.7 — both editions

- Researched the vintage hardware and all 24 existing amp model control arrangements. Cabinet-separated combo models remain head-only visual conversions.
- 15 newly generated transparent photographic-style head illustrations plus two retained transparent Filmosound/Silvertone cutouts. All 17 are registered to their own real blank control metal, without floating faceplates, seams or rectangular background.
- Closer knob spacing (52 or 64 logical pixels center pitch rather than 76–106) with a common Filmosound-scale 29 px rotary drawable area. Numeric field below the cap on tall plates or beside it for thin panels. Vintage-appropriate ordering and input-side switches; the 1x15 Vibroverb's existing mid control moves to the virtual trim row.
- Existing DSP, preset and automation IDs remain unchanged. All 157 deterministic factory renders match v0.21.6.
- [Research, model-by-model review, dimensions and verification](Docs/V0217_Amplifier_Research_and_Registration.md). [All-model layout proof](Docs/V0217_Amplifier_Layout_Assessment.png) (not a live Windows GUI screenshot).

## New in v0.21.6 — both editions

- The Filmosound 385 potentiometer geometry is now the common visual standard for every amplifier view, including NAM. Rotary sliders retain their individual parameters and values; each occupies a 70 x 43 logical-pixel control footprint, with a 14-pixel numeric value field and separate caption.
- Standard control faces are reduced to 84 logical pixels in height from 174 (approximately 52% shorter). Controls are distributed according to their actual count; switches remain on the right, with room for their labels and selectable controls.
- Model-specific chassis widths and front-panel positions differentiate compact amps, American and British heads, boutique heads, the AC30, Silvertone and NAM. Existing whole-enclosure artwork is rendered at its native asset aspect ratio. These are illustrative relative proportions, not surveyed hardware dimensions. The Filmosound reference retains its existing chassis and plate dimensions.
- No DSP, parameters, state schema, preset ordering, automation IDs, or routing changes. All existing artwork sources are retained.
- See [amp proportion preview](Docs/V0216_Amp_Proportions.png) and [validation](Docs/V0216_Validation.md). The preview is a layout proof, not a screenshot of a running Windows app.

## New in v0.21.5 — both editions

- Corrected the Silvertone 1484 **summary** image to show just the control faceplate, not its tolex shell. British 4x12 G12H 55Hz slant has a dedicated transparent photographic-style cutout showing the upper angled grille and side wedge. It is shared between Studio, Precision and the overview.
- Load IR is the only visible IR activation action. Existing IR states/IDs and Unload IR remain supported; the selector displays IR loaded or IR missing while selected.
- BC108 Fuzz Face, Fuzz Face Ge and Tone Bender MkII: bounded transistor load-line solver, corrected feedback direction and smoother low-level response. The original fuzz variants remain unchanged. These are circuit-informed models, not measured transistor/hardware matches.
- Mixer > **Levels / Feedback**: source-level and pre-trim output diagnostics, optional Match levels (play continuously for two seconds with two or more audible chains), resettable fixed post-chain trims; no automatic gain control. Match is pre-fader and takes account of each configured signal chain. Fader balances, amp controls and EQ stay unchanged. Check master headroom after matching.
- Independent acoustic-resonance feedback and adjustable delayed loop return per signal chain. Both default off; both feed the input internally with limited return and idle release. No external audio loop, self-oscillator guarantee, or live acoustic measurement.
- Mixer > **MIDI Wah**: choose MIDI channel (0 = Omni) and CC number (-1 = Off) for Global and A-D. Enable the relevant wah and set Manual mode. Standalone: enable the controller in Audio Settings; VST3: route CC events from the DAW to the plugin. Block-level last-CC position, smoothed audio response; no MIDI learn, secondary wah mapping, or general-purpose MIDI assignments in this release. The last expression value is a live override, not a persisted knob change.
- New **NAM Captures** user preset bank/folder. Save as defaults to it when any chain has NAM selected. Manage > Open NAM Captures folder. Existing user files/favorites and factory programs are untouched. A .srvtone file references its external .nam/IR files; it does not copy or embed them.
- 26 additive parameter IDs (20 per-chain controls, six MIDI settings); previous program and automation IDs retained. See [v0.21.5 validation](Docs/V0215_Validation.md).

## New in v0.21.4 — both editions

- Studio view: approved front-facing vintage room, straight rug edge, 12 newly rendered transparent cabinet cutouts and a single calibrated floor datum across all 19 illustrated native cabinet selections. Precision uses the same cabinet images; inactive, IR and full-rig capture slots retain their prior behavior.
- Filmosound 385: smaller live charcoal panel, approximately 59% of chassis width and 20% of chassis height, with Tone and Volume, status lamp and transparent isolated chassis. No circuit change.
- Vibratone / Leslie 16 and Dual Rotor: Original response (default), Dynamic, Ribbon and Condenser selectable acoustic voicings and photographic mic overlays. Dual Rotor can optionally use separate drum/horn microphone type, azimuth, height, distance, level and stereo pan. Drag the MIC/DRUM/HORN guides; scroll over a guide for distance. The GEMINI artwork and rotor animation remain intact.
- All 157 existing factory presets rendered sample-for-sample identically to v0.21.3. New rotary parameters are appended (10 per chain); Original response and Shared are the compatibility defaults. Existing IDs, state schema, ASIO defaults and artist presets stay unchanged.
- Microphone voicings are designed filter approximations, not measured microphone IRs.
- See [v0.21.4 validation](Docs/V0214_Validation.md).

## New in v0.21.3 — both editions

- Filmosound 385: isolated exposed tube/chassis art with a transparent background, proportionate charcoal faceplate, Tone then Volume controls and a separate power lamp. No separate background rectangle.
- Silvertone 1484: isolated front-on enclosure with straight vertical sides, restrained top perspective and a smaller aligned silver faceplate. All nine controls and channel/input selectors remain live.
- Jimi Hendrix artist bank: 25 playable new tone estimates in six era groups. Early KT66, Black Flag EL34, later Super Lead, Showman and Twin configurations reuse the researched circuit-informed models and period cabinet/drive/modulation choices. Exact track settings and hardware matching are not established.
- All previous 132 factory slots, automation IDs, state schema and plugin identity are unchanged; the new presets append as slots 132–156 (stable IDs 133–157). Startup preset selector continues to open blank, and standalone ASIO remains enabled by default.
- See [v0.21.3 validation](Docs/V0213_Validation.md) and [Hendrix song plan](Docs/HendrixPresetPlan.json).

## Historical release notes (previous packages)

The following release-specific instructions apply to their named historical releases, not v0.21.9.

## New in v0.21.2 — both editions
- Blackface Super, Blackface 15 and Blackface Twin hardware toggles remain clickable in the modern rig even when the saved amp uses its original voicing. An explicit switch click activates the AB763 circuit on that chain; simply loading or selecting an amp does not migrate its sound. The historical single-engine rig remains internally compatible and does not gain unsupported switches.
- Removed all graphical rotor direction rings/arrows from Original, Leslie 16/Vibratone and Dual Rotor views. Original user-supplied Gemini animation, RPM indications and optional microphone placement handle are unchanged.
- Two new selectable amp prototypes: Filmosound 385 (6V6 M1, not 179) and Silvertone 1484 Twin Twelve. Original supplied photos and front panels are integrated. The dedicated 1x12 P12Q conversion and 2x12 C12Q cabinet models are distinct response estimates with reused cabinet family art. Both new amps are circuit-informed approximations, not hardware-verified digital twins.
- ASIO stays enabled by default. Existing 132 factory presets retain their previous output and stable IDs. Hendrix song presets remain planned for a subsequent release.
- [Release validation and Windows verification checklist](Docs/V0212_Validation.md).

## New in v0.21.1 — Hendrix-era model prototypes and interface fixes

- **NAM**: removed from normal amplifier selector. Load NAM / Load Full switches to the generic panel on success, with four post-capture tone knobs; cancel/failure leaves the current amp intact. Unload returns to the stored native amp.
- **Amplifier controls**: realistic metal latching toggles for binary switches, grouped in a compact right-side bank. Multi-position channel/filter controls remain discrete dropdowns. Existing parameter IDs are unchanged.
- **Standalone**: ASIO and WASAPI enabled by default, using JUCE 8.0.11 bundled ASIO headers. VST3-only still fetches JUCE 8.0.6. Install the interface driver separately; explicit OFF builds WASAPI-only.
- Four new circuit-informed selectable amplifiers, five period cabinet voicings, two lane pedal variants (including independent duplicates), and a four-stage optical Uni-Vibe chorus/vibrato at the end of the lane pedal chain. Model and artwork limitations are listed in [v0.21.1 validation](Docs/V0211_Validation.md).
- Nothing was removed from the existing 132 factory presets. Hendrix song presets, Filmosound 385 and Silvertone 1484 remain later release targets.

## New in v0.21.0 — artist framework and blank preset selector
- Second (preset) selector opens truly blank in standalone and VST3, even when restoring the default or saved audio rig. Selecting/loading/saving a preset explicitly enables its name for the life of the editor; reopening clears the visual selection only.
- Jimi Hendrix appears in the Artists browser. Its research-only notice is non-selectable: in v0.21.0 there were no new playable Hendrix presets or circuit models (see v0.21.1 additions above).
- Explicit permanent-ID artist metadata replaces the SRV/Clapton index threshold; revised presets inherit their actual source's artist and group. Existing program positions, archive, search, favorites, and user files are unchanged.
- Machine-readable [circuit reference manifest](Docs/CircuitReferenceManifest.json) and [25 planned Hendrix presets](Docs/HendrixPresetPlan.json) track reference variants, evidence and gates. These are engineering data only, not shipping audio presets.
- [Validation and Windows acceptance checklist](Docs/V0210_Validation.md).

## New in v0.20.5 — Vintage Blues Tone Studio
- Product, editor and standalone branding updated; new VST3 bundle and native executable names.
- Preserve vendor, plugin identity, state schema, automation IDs, factory program positions, user-preset directory and rotary art.
- Hendrix, Filmosound 385 (6V6 M1) and Silvertone 1484 are research and circuit-plan targets, not new shipping DSP models in this release.
- See [research and implementation plan](Docs/HENDRIX_AND_VINTAGE_AMP_RESEARCH.md) and [release validation](Docs/V0205_Validation.md).

## New in v0.20.4 — original Gemini rotary artwork

- Retains the actual cabinet, horns, wooden drum and stationary speaker from the original 30-frame supplied Gemini GIF. Only the surrounding backdrop is removed; no 3D replacement motors or invented photographic frames are embedded.
- Two separately sampled photo strips use actual DSP phase telemetry. The supplied GIF shows partial turns; a 58-position forward-and-back sequence through its 30 real poses eliminates the hard last-to-first jump. It may still look like oscillation or show abrupt original source changes; this is illustrative artwork, not an exact continuous 360-degree visualization.
- Slow/fast/stop, bypass phase hold, independent RPM and optional phase guides, microphone controls, 60 Hz visual timer, on-demand image loading and existing single-rotor artwork are retained.
- No audio DSP, parameter, preset or routing changes. Both build targets are retained. See [v0.20.4 validation](Docs/V0204_Validation.md).

## v0.20.3 (historical; superseded by original artwork) — continuous independent rotary animation

- Reconstructed seamless 360-degree horn and drum motion from the genuine Gemini Rotary GIF reference. The supplied GIF contains partial turns; the unseen phases are 3D-rendered, not additional original footage.
- 72 independent phase poses per rotor (144 total), transparent photographic cabinet, 60 Hz rotary-page visual refresh, and phase-indexed motion tied to the existing audio DSP.
- Existing single-rotor art, optional motor/mic guides, original fallback sprites, and NAM full-rig bypass behavior retained.
- No changes to audio DSP, preset data, automation IDs or routing. See [v0.20.3 validation](Docs/V0203_Validation.md) and [rotary asset notes](Assets/Rotary/README.md).

## v0.20.2 — NAM, live rotary artwork and faceplate registration

- The NAM Signal Chain overview uses a dedicated, compact brushed-metal panel with live status lamp, without photographed cabinet sides or tolex.
- The Amplifier tab for a loaded NAM capture adds **Volume (-24 to +12 dB)** and **Bass, Middle and Treble (each +/-12 dB)**. These are independent post-capture controls, before the separate cabinet/IR and rotary split for amp-only captures; full-rig captures retain their native cabinet bypass. The original learned capture and its input drive are untouched. Double-click any knob for 0 dB (neutral). Missing captures disable these controls.
- All four chains have separate settings and automation. The existing schema 16 is retained as an additive extension: the 16 new IDs are appended, not inserted. Old presets have 0 dB NAM trim defaults; older versions ignore the new controls, so returning to an older build does not reproduce nonzero NAM EQ.
- The Vibratone tab's Dual Rotor setting now has the supplied compiled animation: 24 horn frames and 32 drum frames, embedded as alpha sprite atlases. Real DSP angles select the frames independently, including acceleration, slowdown and stop. Bypass holds the last visual phase. Guides remain optional, and mic positioning is unchanged. The single-rotor Vibratone retains its mechanically appropriate artwork. No new rotary audio model or fixed-speed GIF playback.
- All 18 amplifier choices (nine underlying shell images) use the identical live plate rectangle, including AC30, with the same knob/label dimensions. The one-piece photographic enclosures retain their original covering and trim.
- Mixer > Signal Flow now identifies NAM EQ in the amplifier stage.
- See [v0.20.2 validation](Docs/V0202_Validation.md) and [amp faceplate alignment proof](Docs/Amp_Faceplate_Alignment.png).

## v0.20.1 — consistent photographs and signal flow (historical)

- All 18 amplifier selections use nine high-resolution, full-enclosure photographic renditions developed from the original supplied references. Each complete head occupies the same 1200 x 357 logical maximum, with continuous covering, aligned hardware, and a single opaque image draw. The live control plate sits inside the blank front area. AC30 retains its recessed narrower plate. The original overview-panel art and all knob, switch, menu, and parameter behavior are retained.
- The Dual Rotor view uses the user's Improved Rotary image cropped to the cabinet. Both supplied files named GIF are actually single-frame PNGs; no source animation frames were present. The image uses independent live motor-phase and RPM guides, with a separately mapped horn/drum overlay. The single-rotor Vibratone image remains model-specific. Full-rig NAM displays native rotary bypass.
- Mixer > Signal Flow, after Routing, shows the modern parallel signal topology, including the optional global board, independent pedals, amplifier/NAM, stationary cabinet + rotor branch, reorderable rack effects, mixer, independent stem routing, main-only auxiliary sends/returns and stereo master. The standalone explains that stems are VST3-only; an original saved session displays a compatibility notice. This is a reference diagram, not a routing editor.
- No changes to DSP, parameter IDs, schema 16, preset entries/IDs, audio-device routing, or VST3 identity. Build either edition from this source.
- See [v0.20.1 validation](Docs/V0201_Validation.md) for image provenance, regression results and Windows acceptance steps.

## v0.20.0 — rotary studio view and previous enclosure refinement (historical)

- The Vibratone tab now uses photographic cutaway artwork based on concept C, with separate single-rotor and dual-rotor illustrations. The amber drum/rotor and cyan horn guide markers reflect actual DSP phase and RPM, including existing acceleration and deceleration. Guides can be hidden. These are illustrative photographic assets with live overlays, not a physically rotating 3D mesh or measured hardware model.
- For the enhanced rotary models, drag the MIC guide for azimuth and height; scroll over the marker for distance. Existing automation parameters carry those edits. The original modulation model retains its existing controls and processing. No rotary algorithm was replaced.
- Signal Chain Pedals returns to centered device cards on a plain workspace. Each row is centered independently. Drag/reorder, duplicate devices, standby, remove and pagination remain. No pedalboard photograph.
- Neither pedal tab presents a pedalboard mode dropdown. Independent pedals remain the standard. A saved original fixed configuration is kept intact, and can optionally be converted using a one-way confirmation button that warns the tone may change. The original parameter, its choice values, automation IDs and original DSP remain for compatibility. No additional factory pedal migrations.
- All 18 amplifier shells use the same outer dimensions and straight full-height body trim. Photographic top caps and enclosure textures remain, but separately stretched perspective sidewalls are no longer used. The Vox AC30 plate is recessed and narrower, so its live controls stay below the top cap. Existing overview panels are unchanged.
- See [v0.20.0 validation](Docs/V020_Validation.md) for regression results and the Windows acceptance checklist.

## New in v0.19.0 — Signal Chain workflow and studio artwork

- The modern four-chain engine is the standard new-session and primary-preset mode. The header engine selector is removed. Original saved sessions and archived presets retain their engine; the header shows a read-only “Original session (A only)” indicator. Selecting B–D cannot silently convert an original session. Select a modern artist preset for the four-chain workflow. The numeric engine parameter, previous IDs, archive, old processing routines and saved project state remain supported.
- All 132 original host program positions and stable IDs remain. Factory slots 75 and 76 (Super Reverb reference, 4x10 and cabinet bypass) now use the verified independent board; 26 other active original-board candidates are retained as original fixed pedals, including one global rack. New sessions do not perform an unverified migration of old configurations. Opening a tab never converts a previously saved original board. The original pedalboard choice is labeled “Original fixed pedals”; manually selecting Independent pedals can still change tone, and existing fallback settings remain accessible.
- UI labels, parameter display names and four stereo stem display names use **Signal Chain A–D**, not Tone Lane. Existing parameter IDs, numeric choice values, parameter order, preset storage, plugin ID, bus order and schema 16 are retained. Check DAW routing labels after an update.
- Signal Chain Pedals uses the uploaded pedalboard photo, cropped to its frame, sized to the tab and darkened between rails. Two rows support installed cards, duplicates, standby, removal, order and page controls, including empty boards. Fixed original boards remain visually supported; global rack and effects layouts are unchanged.
- Cabinet / Mic > Studio: with Guides enabled, drag the colored ring at a Mic 1 or Mic 2 stand base vertically to edit its actual distance in cm. The mic body still controls X/Y; Shift-drag and scrolling still adjust depth. Cabinet selection, stored per-chain settings and existing automation IDs are shared with Precision. Full-rig NAM, IR or bypass still lock native mic placement.
- Full amplifier view: new photos for Boutique Overdrive, Steel String Clean, Steel String Singer #002, AC30 Top Boost, HD-130 Reverb and Dual Showman Reverb. The supplied photos are cropped to hardware/tolex bands; active controls are drawn over the original static faceplate. All 18 amplifier types use the same width, height and placement at a given editor size, with fixed-size controls and no separate speaker grille. Distinct overview panel artwork from v0.18.1 is retained.
- See [v0.19.0 validation](Docs/V019_Validation.md) for exact migration audit, known limitations and Windows acceptance checklist.

## New in v0.18.1 — artist preset consolidation and summary panels

- Artists now expose 73 primary presets (51 Stevie Ray Vaughan and 22 Eric Clapton, including four clearly labeled optional experiments). A separate **Legacy archive (original versions)** inside each artist contains 59 unchanged original versions. All songs and all 112 existing host programs remain available.
- 20 appended modernizations: six SRV live/signature tones with independent lane boards, eight SRV presets using the physical single-rotor Vibratone algorithm, five Clapton era presets with output-level calibration, and a dedicated Champ 5F1 / American 1x8 Tweed version of Why Does Love Got to Be So Sad. The four Beano Bluesbreaker 1962 presets remain unchanged.
- All seven previously missing Tone Lane summary panels use distinct, embedded photographic-style artwork. Full amplifier controls remain unchanged; the summary reflects the active model and lane power. The images are original vintage-style renditions, not manufacturer photographs or exact measured control-panel reproductions.
- Existing saved presets, Favorites IDs, VST3 identity, schema 16 and parameter layout stay intact. The 112 earlier host program slots retain their original names and settings; the 20 revised slots are appended, never substituted in old projects. New sessions can explicitly select the revised tones.
- The revisions are level-calibrated with synthetic test signals, not matched to commercial recordings or measured hardware. See [validation and acceptance checklist](Docs/V0181_Validation.md) and [complete program mapping](Docs/V0181_Preset_Map.csv).
- Extract into a fresh Windows folder, run **build-windows-x64.bat**, close the DAW before replacing the complete VST3 bundle, and verify the version. Windows compilation, visual inspection and listening acceptance are still required.

## New in v0.18.0 — vintage guitar rigs

- Seven additional circuit-family amplifiers: JTM45/100 KT66, Champ 5F1, HD-130 Reverb, AC30 Top Boost, Dual Showman Reverb, Super Lead 100 EL34, and Blackface/Silverface Champ.
- Six native cab models with new Studio/Precision artwork; the existing British 4x12 accompanies Super Lead. Per-lane dual cabinet/mic/IR routing remains independent.
- Native lane pedal variants selectable directly in Add pedal: Clyde McCoy, V846, Vintage Cry Baby, Dallas Rangemaster, germanium Fuzz Face and Tone Bender MkII. Two individually controlled instances per pedal family remain available.
- Enhanced single- or dual-rotor Leslie acoustic models with direct mix, mic azimuth/height, reflections and independent motor response; Original preserves legacy tones.
- 17 appended Eric Clapton presets (112 total: 77 SRV and 35 Clapton); prior 95 factory IDs retained, experimental gear clearly labeled.
- New models are schematic-informed engineering approximations, not measured or hardware-verified exact emulations. Cabinet profiles are modeled filters; use your own IR for measured response.
- See [circuit notes and local acceptance steps](Docs/V018_Vintage_Circuits.md) and [validation](Docs/V018_Validation.md).
- Build in a fresh folder with **build-windows-x64.bat**. Back up older DAW projects/presets, because older builds do not recognize the new schema 16. Existing VST3 identity and user preset path are unchanged. Native Windows compilation and DAW UI verification are pending.


Independent blues guitar processor originally inspired by Stevie Ray Vaughan's multi-amp rigs, now organized for additional artists. Not an official endorsed product.

## New in v0.17.1 — stability and workflow

- **Idle gate:** per-lane Amplifier control. Off at -100 dBFS, recommended starting point -65 dBFS if the selected Tone Lane has steady idle hiss/hum. Raise the threshold slowly until idle noise disappears. It uses a smoothed detector at the lane input and gain after the amp/NAM before the cabinet and time effects; no default tone changes. Works in the legacy Lane A path and modern four-lane path. See `Docs/V0171_VALIDATION.md` for the measured noise investigation.
- **Duplicate pedals:** in Multi-amp > Lane Pedals > Independent pedals, add a pedal, then select its #2 entry from Add pedal. Independent controls, nonlinear state, standby, remove, automation and drag order. Two instances of each of the 13 pedal types per lane, up to 26 installed; pages display up to 12 cards, and arrow reorder works across pages. Global rack remains single-instance.
- **Pedal control layout:** smaller, inset numeric text fields, including paired knobs and legacy card controls.
- **Cabinet art:** new 4x12 High Power boutique-style and 4x12 British stack-style photographic sprites shared by Studio and Precision views. Visual-only; existing cabinet DSP unchanged.
- **Amp/cab menus:** timer only mirrors changed model values; active popups are protected from editor rebuilds. Canceled or failed local file selection restores the real model. Cabinet selection is disabled while a Full rig NAM already includes a cabinet; choose Amp only to use separate cabinets/IRs. Native Windows mouse/DPI verification is still required.
- 1,059 host parameters (248 append-only additions), schema 15 reads schemas 2–15. All 95 factory presets retain their original IDs and render bit-for-bit identically to v0.17.0 with new options off.
- Fresh Windows build: extract, run `build-windows-x64.bat`, close REAPER before replacing the entire bundle, rescan and verify **v0.17.1**. Back up sessions and exported presets before upgrading, since earlier versions cannot read schema 15.

## New in v0.17.0 — Eric Clapton artist bank and three lane drives

- 18 new Clapton 1960s–1970s tone starting points grouped by era, plus all 77 existing SRV entries (95 total). Period-appropriate pedals only; no modern overdrives in Clapton presets. New models still needed are flagged as proxy settings in the names or evidence tooltips. See `Docs/CLAPTON_1960S_1970S_TONE_RESEARCH.md` for source links, song/rig mapping and missing equipment priorities.
- Three circuit-derived lane-only drives: Bluesbreaker OD, Timmy V2 and Gladio SC. Installed by selecting Independent pedals > Add pedal, available in each Tone Lane, with live controls, standby, drag ordering and Remove. The DSP is reduced-order, not an exact SPICE circuit or validated capture. See `Docs/V017_PEDAL_CIRCUITS.md`.
- 811 total host parameters, 72 appended, original VST3 IDs unchanged. Schema 14 reads previous schemas 2–13; keep a backup for downgrade. New devices use the supplied enclosure artwork; not official product graphics.
- Build from a fresh extraction with `build-windows-x64.bat`, install the complete VST3 bundle and rescan REAPER. Confirm v0.17.0. Test the artist bank and each of the three pedals in every lane, including standby, remove, drag order and save/restore. Native Windows/VST3 build and DAW visuals remain pending.

## New in v0.16.0 — photographed Tone Lane panels and Bluesbreaker 1962 circuit model

- All four Tone Lane overview cards now show the correct miniature front panel from the seven new user-supplied 2048 x 256 photographs, fitted at original aspect ratio and drawn at full opacity. Blackface Super, Blackface 15, Blackface Twin, British Major, British Club Clean, the Dumble family (including #002), and Bluesbreaker each use their mapped faceplate. Tweed and NAM use cropped existing amp art. Their overview is a photograph, not an interactive duplicate of the amplifier controls. Power-off masks the photo lamp rather than dimming the entire face. Full amplifier photo drawing also explicitly resets opacity after shadows.
- Every Tone Lane has a **Bluesbreaker 1962 (KT66 circuit)** amp option. Dedicated 4x-oversampled circuit-based DSP uses the early JTM45 tremolo topology rather than the British Club profile. The separate High Treble and Normal volume knobs, three-band passive tone stack, Presence, tremolo Speed and Intensity are live controls. The input routing selector offers I High / I Low / II High / II Low / Jumped High / Jumped Low. A 100 pF bright-cap option, output trim, sag and bias are located above the panel. The main amplifier graphic uses the existing British head enclosure and live brass faceplate; the exact user photo is used in the lane overview.
- The circuit is based on early JTM45/1962 values, with a solved seven-node passive tone stack and nonlinear triode stages, including a shared cathode, V3a unbypassed load-line and direct-coupled follower. The input mixer, tremolo oscillator/transistor shunt, KT66 power stage, GZ34 supply and transformer response remain reduced-order models. This is not a verified exact hardware/Beano amp match; see `Docs/V016_VALIDATION.md` for circuit references and scope.
- Compatibility: old 715 host parameters are unchanged in index/range; 24 new per-lane parameters appended (739 total). The original host amp choice range remains 0–7; the new amp has a dedicated per-lane circuit selector with British Club as base/fallback. State schema 13 reads schemas 2–13; new fields default safely for old projects. Existing factory program IDs/settings, user preset data path, VST3 identity and 16-sample core oversampling latency are unchanged. No new factory presets are introduced, and the Eric Clapton artist bank stays ready for later preset development.

### Windows / REAPER acceptance

1. Back up v0.15.0, extract to a fresh folder, run `build-windows-x64.bat` and close REAPER before replacing the entire Blues Tone Studio VST3 bundle. Rescan and confirm v0.17.0. Older releases cannot read schema 13; keep your original projects backed up.
2. Select each amplifier across all four lanes; confirm the correct photo in the top card, on/off lamp, aspect ratio, no dark overlay, and unchanged lane selection/cabinet/meter behavior. Test at 100%, 125%, and 150% scale.
3. Select Bluesbreaker 1962 (KT66 circuit) in Amplifier. Begin with single lane, I High input, no drive pedal or rack tremolo, moderate volumes/EQ and a British cabinet or a suitable user 2x12 British IR. Try II High, the low jacks, jumped inputs, 100 pF cap removed/fitted, and increased drive. Turn tremolo intensity up on channel II, then switch to channel I. For an authentic-style setup the physical amp has no master: the output trim is virtual.
4. Verify the new amp on every lane, with its own cabinet/IR and routing. Save a preset and REAPER session, reopen, check all new circuit settings. Re-select British Club Clean to confirm the original amp is restored.
5. Test four enabled lanes at your actual ASIO settings; use 48 kHz and 256/512 samples as an initial check if four-lane 128-sample operation is too CPU-intensive. Native Windows compilation and visual/DAW acceptance remain pending.

## New in v0.15.0 — clearer pedal photographs and artist preset browser

- The original pedal enclosure, knob and switch photos now draw at full opacity. Previously the translucent shadow fill carried over to the image draw, darkening and washing out the photograph. Shadows remain separate; there is no global brightness or color adjustment to the supplied assets. The original masked photos render at the display's scale using high-quality resampling rather than a flattened logical-resolution cache. Pedal titles are bold; all real controls, power LEDs, standby states, and drag/reorder behavior remain.
- The factory preset menu now has **Artists > Stevie Ray Vaughan > Original rigs / Researched songs / Measured references**. All 77 existing factory programs retain their original IDs, categories, album submenus and settings. The new **Artists > Eric Clapton** entry opens an empty artist bank, ready for future researched presets. Opening it never changes the loaded preset or sound. The artist filter lets you jump directly to either artist. Search also matches artist names; User and Favorites remain available.
- Product and editor branding now read Blues Tone Studio. The generated bundle is `dist/Blues Tone Studio.vst3`. The existing VST manufacturer/plugin codes, bundle ID and internal target name are intentionally retained. The pre-existing per-user `SRV Tone Studio/Presets` data directory and `.srvtone` extension are intentionally retained, so existing user preset files and favorites remain available.
- No audio changes: 715 host parameters, state schema 12, 77 programs, NAM/IR loading, mixer and routing stay unchanged. All 77 factory renders are checked against v0.14.0. See Docs/V015_VALIDATION.md and Docs/V015_TEST_LOG.txt.

### Upgrade and visual acceptance in REAPER

1. Back up the v0.14.0 bundle and your REAPER project, then extract this ZIP to a fresh folder. Run `build-windows-x64.bat`.
2. Close REAPER, move the old `SRV Tone Studio.vst3` bundle out of every scanned VST3 directory, and copy the complete new `dist/Blues Tone Studio.vst3` bundle into your usual VST3 directory. Do not leave both same-ID bundles installed. Rescan and confirm the editor header shows Blues Tone Studio v0.17.0. The VST3 identifiers are preserved, but a host may need a clear-cache/rescan or manual plugin reselection after the file rename; check a copy of a saved session first.
3. Open Tone Lane Pedals; compare the cream, brushed-metal and black cases against the original photos. Verify the photographed knobs and footswitches look solid and clear at 100%, 125% and 150% display scaling. Verify all four Tone Lanes, independent and legacy layouts, and ON/STBY, remove, add and drag.
4. Open the factory preset drop-down and expand Artists. Check Stevie Ray Vaughan and its three preserved category groups; open Eric Clapton and confirm the empty bank does not change the sound. Select User and Favorites and verify previous files and favorites remain. Search by artist or preset name. Save and reopen a project.
5. Native Windows compilation and visual verification must still be performed on the target PC. The portable tests and source audits do not replace these steps.

## New in v0.14.0 — photo-based lane pedals and condenser

- All ten existing independent Tone Lane pedals now use textured photographic cases with original screw, jack and power socket details. Brushed silver, cream, matte black, double-width and standalone metal references are cropped and masked in the JUCE renderer from losslessly decoded source photos.
- Physical control graphics use the photographed black and silver knobs and metal footswitches. Drive, level and tone are positioned in the reference triangular arrangement; other pedals expose their existing appropriate controls. Every knob rotates based on its real attached parameter and shows its current value. The top-centre power LED and ON/STBY footswitch reflect the existing bypass parameter. The user can still drag, order, add and remove installed equipment. Case backgrounds were cached in v0.14.0; v0.15.0 replaces the logical-size cache with direct photo rendering. Power status and knobs draw independently. Fixed-topology legacy lane selection uses the same artwork, with the original controls and no decorative/fake standby controls.
- The supplied Blues Breaker and Tube Screamer filenames contain identical two-pedal photos. Their black/blue and cream/green design cues are used for existing device styles; this graphical revision does not add a Blues Breaker circuit.
- The supplied `condense.webp` is losslessly decoded to PNG. Its photographed grille, body, suspension cage and side mount are isolated in the Studio renderer; the existing virtual articulating stand follows the photo and existing capsule, X/Y, distance and mic selection. Both mic slots, all lanes and both cabinets use this artwork when Condenser is selected. Precision remains photo-free for microphones as requested in v0.13.1. Global Pedals and Effects remain rack-style.
- 715 host parameter IDs, state schema 12, 77 factory programs, existing NAM/IR, routing and latency unchanged. No circuit changes.

### Windows / REAPER acceptance checklist

1. Extract to a fresh folder and run `build-windows-x64.bat`. Back up v0.13.1, replace the entire VST3 bundle, rescan and confirm v0.17.0.
2. Test all ten independent pedals at each window size. Add three-knob overdrives, a one-knob gate, wah (mode dropdown), octave and fuzz. Rotate each knob, verify displayed values and audible response, use OFF/STBY and confirm its card stays installed and the LED becomes dark. Drag in standby, remove and re-add, save and reload. Fill all ten positions and test all four Tone Lanes.
3. Test legacy lane presets. Their original fixed controls are still functional and are intentionally not converted into independent DSP pedals. Verify the Drive pedal selector and model title update.
4. In Cabinet / Mic > Studio, select Condenser as Mic 1 and Mic 2 for A and B across all lanes, including single cabinet mode. Drag horizontally and vertically; Shift-drag and scroll change distance. Check mount and position guides. Confirm no microphone photo appears in Precision.
5. Check existing rack/global pedal controls, mixer and amplifier imagery, NAM/IR, and ASIO playback at the scale settings you use. Compare a saved v0.13.1 project.

## New in v0.13.1 — main stereo master and standby

- **Mixer > Console:** the Main Stereo strip has Left, Right and Master vertical faders and two independent, live segmented meters. L/R trims default to 0 dB; master uses the existing multi-amp rig output level (legacy mode has its own 0 dB master so old sessions sound the same). Left and right trim ranges are -60 to +12 dB, master -24 to +6 dB. Master gain applies to both channels, without repositioning their independent trims. With a mono main output, Right is disabled and its meter stays dark.
- **Signal flow:** Tone Lane A-D main contributions and aux returns are summed, independent L/R trims and master gain are applied, then shared headroom protection/limiter (multi-amp) and final output metering. The existing separate tone-lane stems are not changed by the Main Stereo faders. New gains are smoothed.
- **Pedals and effects:** ON / STBY is a bypass switch, not an uninstall command. Installed devices retain controls, settings and position in Global Pedals, independent Tone Lane Pedals and Effects. Zero wet mix also leaves the device installed. Dragging and order buttons work in standby. Remove is the only way to uninstall a displayed device; Add can restore the retained settings. Fixed-position legacy global modules have standby and removal too; original-order legacy lane controls are preserved. Convert to Independent pedals for reordering the original fixed topology.
- **Factory and existing rigs:** fresh factory loads install only the modular pedals and effects used by the preset. Existing user states retain their saved installation masks, so devices previously hidden by power/mix can appear in standby after an upgrade. Old pre-custom-order pedalboards snapshot their install mask upon the first switch or chain edit. Preset reload restores saved membership/order/power, not unsaved edits.
- **Cabinet / Mic > Precision:** use the identical transparent cabinet assets as Studio and omit the separate microphone photographs. Keep the Mic 1 / Mic 2 focus buttons, X/Y and distance diagrams, drag controls, types and numeric controls. Cab B artwork remains empty in single-cab mode; native imagery remains hidden for a ready user IR, full-rig NAM or cabinet bypass. The Studio view is unchanged.
- **Compatibility:** 715 parameter IDs (four appended), state schema 12 reads schemas 2–12, same VST3 identity, factory program indices, latency, buses, and prior automation IDs/ranges. Older plugin versions cannot read new schema-12 states, so retain a v0.13.0 backup.

### Windows / REAPER acceptance checklist

1. Extract the ZIP to a new folder, run `build-windows-x64.bat`, and install the entire generated VST3 bundle; confirm v0.17.0 after rescan.
2. In Mixer, use a stereo rig, move Left and Right to different levels, then move Master. Verify both output channels scale together, L/R values stay fixed, and the two meters respond independently. Verify Tone Lane stems remain at their own levels.
3. Add a global pedal, lane pedal and rack effect. Turn each to STBY, change its controls, drag/reorder, and turn it back ON. Confirm no card disappears until Remove. Save, recall and verify the arrangement and settings. Also try a factory preset with a legacy global rack.
4. Switch between Studio and Precision on every photographed cabinet. Precision must show only the cabinet artwork plus positioning diagrams, not microphone photographs. Select single cabinet and verify the second cabinet image is empty. Test both views at Windows 100%, 125%, 150% scaling.
5. Verify presets, old saved project restoration, four-lane playback, NAM/IR selection, routing and auxiliary effects in REAPER.

## New in v0.13.0 — interactive studio room

- **Cabinet / Mic > Studio** is the default view. It uses the original approved room background, four transparent cabinet sprites, two microphone sprites and tripod base. The cabinet and two microphones are positioned within the virtual room; movable booms, shafts and joints track the mic capsules.
- Select Tone Lane A-D first, then Cabinet A or Cabinet B in dual-cabinet stereo mode. A single large room is shown, with the selected cabinet's two mic controls on the right. Single-cabinet mode automatically returns to A and disables B; saved B settings are retained.
- Click or drag a microphone body or its capsule marker to edit X/Y position. Shift-drag up/down, or scroll over a microphone, to change its distance (2-100 cm). All the existing exact type/side/offset/Y/distance controls, blend, shared filters and Cab B level remain available. Click the Mic 1 or Mic 2 button to choose a mic when positions overlap. Guides are a visual-only toggle.
- **Precision** returns to the v0.12.0 side-by-side cabinet photos and X/Y and distance diagrams. Both views use the same parameter attachments; changing view never changes tone.
- Cabinet and mic imagery reacts to presets, parameter automation, lane changes and saved rigs. Loaded IRs, full-rig NAM and bypass show an empty room with the applicable status; missing IRs may show the underlying native cabinet but no editable mics. The two remaining 4x12 cabinets and condenser use illustrated fallbacks in Studio and Precision. Mic 2's configured position is always visible in native mode even at zero blend; raise its blend to hear it.
- The visual perspective is approximate, not a measured three-dimensional speaker/room impulse response. No new room reverb, acoustic simulation, DSP, parameter ID, preset or state-schema change. The v0.11 amplifier imagery and all other tabs are unchanged.
- Build from a fresh extracted directory with `build-windows-x64.bat`, install the complete bundle, and verify v0.16.0 in REAPER. The included portable geometry/DSP tests do not replace the pending native Windows VST3 build and visual acceptance.

## New in v0.12.0 — photographic cabinet and microphone sample

- The supplied four cabinet photographs are mapped to 4x10 American, 1x15 American, 2x12 American and Rotating 1x10. Dynamic and Ribbon show the two supplied microphone photographs. Other cabinet and microphone models retain device illustrations; see `Assets/CabMic/README.md`.
- Single-cabinet mode leaves Cabinet B's equipment picture and both mic photos empty, even if the lane has saved Cab B settings or an IR loaded. Switch to Dual stereo to restore the B selection; a full-rig NAM or actual loaded IR does not display a misleading native cabinet/mic photo.
- Each of the four Tone Lanes has independent cabinet and mic choices. Click a mic photo or the corresponding focus button to select Mic 1 or Mic 2, then drag in the speaker X-Y or distance diagram as before. The pictures show the selected devices; the separate diagrams show and edit their actual positions. All numeric controls, mic blends and filters are unchanged. The same controls remain disabled when using a loaded IR, full-rig NAM or cabinet bypass.
- Six lossless PNGs embedded with JUCE BinaryData; no separate installed image files needed. Only the Cabinet / Mic editor view, artwork and version metadata change. All DSP, preset IDs, existing amp photo design, NAM/IR processing, and saved-state compatibility are retained.
- Build from a fresh extracted directory using `build-windows-x64.bat`, install the complete bundle, and verify the v0.12.0 header in REAPER. Check Single/Dual and lane switching, all six photo mappings, both mic positions and local IR selection. Native Windows compilation and visual rendering still require target-PC validation.

## New in v0.11.0 — photographic amplifier heads

- The Amplifier tab uses your eight exact WEBP image references for all ten choices. See `Assets/Amp/README.md` for the mapping. JUCE embeds lossless PNG conversions, so no separate graphics files need to be installed.
- Cropped, head-only photographs preserve their handles, coverings and trim; a matching interactive control panel replaces baked-in knobs and permanent power lights. The British Club blank head has a new brass live faceplate. Blackface variants use black knobs, Tweed uses chickenhead controls, British uses gold caps and Dumble/NAM uses brushed silver. The physical red lamp remains a live tone-lane power control in multi-amp mode.
- Real model controls are on the amp face, with actual lane-specific automation attachments. Virtual parameters (sag, bias, parallel clean, non-hardware trims, circuit choice/detail, NAM scope) are above the head. AB763 channel, input and bright switches and #002 filter selectors/switches are on their faces. NAM shows fixed captured controls rather than dummy knobs. Effects remain in Effects.
- No DSP algorithm, parameter ID, preset, latency, audio-bus or saved-state changes. The main amplifier photo layout switches with the selected Tone Lane and selected amp/model, including host automation. A cached image avoids repeated photo resampling when meters repaint. The other pages remain intact.
- Build in a new folder using `build-windows-x64.bat`. Verify v0.11.0 in the header. In REAPER, try all ten choices and switch lanes/presets while the Amplifier tab is open; verify mouse adjustment and typed values, circuit switches, NAM load/scope and tone-lane lamp. Check display scaling and save/reopen a custom rig. Native Windows compilation/GUI remain to be verified.

## New in v0.10.1 — interface cleanup

- All shipped C++ editor and parameter text now uses printable ASCII. Decorative bullets, arrows, ellipses, drag glyphs, leading order numbers and star icons were removed or replaced by plain English. Pickup resistance uses `kohm` instead of the Greek omega symbol. Favorite is a labeled toggle, with an enlarged button; meaningful warnings, controls, user filenames, and full preset provenance tooltips remain.
- Routing is now **Mixer > Routing**, immediately right of Aux Returns. The main tab bar has seven tabs; Routing retains the same four lane destinations, bus availability and meters. Legacy mode processes only Tone Lane A; the host routing parameters and saved state remain unchanged.
- Effects, independent global pedals, old global rack modules and Aux Returns all use one 126 x 25 logical-pixel power switch inside the dark left faceplate. Its geometry is based on the previous working Global Pedals layout. Titles and adjacent controls are aligned with that plate.
- No change to the DSP algorithms, parameter IDs, parameter ranges, state schema 11, presets, latency, NAM/IR or host audio buses; only three input-load unit strings have changed.
- Run `build-windows-x64.bat` from a fresh extracted directory. Confirm the v0.10.1 header, review labels and dropdowns (including Mixer > Input / Pickup), and confirm all three Effects power switches fit within the left panel at 100%, 125% and 150% display scaling. In Mixer > Routing verify destinations A-D, save/reopen a custom rig, and test the corresponding REAPER output pins. Check switching back to Console and Aux Returns, and switching between mixer and equipment tabs. User file names may still contain Unicode by design.
- The optional static text audit can be run with `python Tests/audit_ui_text.py`; the CMake test suite also includes a portable geometry test. Native Windows JUCE rendering must still be checked on the target PC.

## New in v0.10.0 — studio hardware UI and independent chain workflow (historical; standby behavior superseded by v0.13.1)

- **Global pedals:** Add pedal selector and label share the same width, height and row as the other toolbar controls. In 73 factory presets with the global front end bypassed, the board now opens as an empty independent board. The four factory presets with an active global front retain their previous processing: their existing enabled devices remain visible. An empty bypassed legacy global rack with no configured pedal effects is switched to independent on opening.
- **Active equipment only:** Independent Tone Lane/global pedal views list enabled, installed devices only. Effects omit removed, switched-off and zero-mix modules (including disabled reverb). Historically (before v0.13.1), powering off or removing a module returned it to Add; adding it again powers it on and retains its settings, except a zero-mix effect receives an audible starting mix (25% tremolo/reverb, 20% delay). A whole-rack global bypass preserves its configured modules. In an old active legacy global rack, inactive racks are hidden; choose Independent pedals or add a pedal to convert. Input/output trims and master bypass remain separate controls.
- **Mouse ordering:** Drag any exposed chassis area or title of an independent pedal/effect onto another card; the highlight identifies the destination and the saved DSP order follows the drop. Knob, dropdown, and switch interactions remain dedicated controls; arrow buttons still work. Gate and compressor are now freely positionable with all eight other independent pedals. Moving them out of their original positions opts in to oversampled dynamics stages at their chosen positions; this is a reduced-order dynamics model at the new location and changes the audio by design. Returning them to the original first-two positions restores the former base-rate implementation. Legacy single-amp pedal selection is retained for sound compatibility; select multi-amp engine and independent pedals when you want to rearrange it. A legacy board conversion maps the old settings approximately rather than promising an identical tone.
- **Effects:** Tremolo, delay and reverb can also be rearranged in the legacy engine by explicitly moving a module, without changing existing legacy states. The dedicated Vibratone stays in its existing speaker-stage routing, before this reorderable rack, and mixer aux returns remain parallel buses, not serial effects.
- **Amplifier heads:** All native and NAM amplifier views are standalone head-style cases with textured tolex-like trim, metal corner detailing and a distinct front panel; no amplifier speaker or lower speaker grille. Speaker art remains in Cabinet / Mic. Red power lamp at upper right reflects the actual Tone Lane power (click it to toggle in multi-amp mode). Legacy single-amp A is always active in that engine.
- **Rack and hardware appearance:** Brushed, beveled metal faceplates, recessed screw slots, rails and varied tint/finish across effects and global rack units, with refined cabinet and rotor fasteners. All artwork is original procedural art drawn in JUCE, not copied device photographs.
- **Compatibility:** 711 IDs (nine appended: five full-order and four legacy-FX order opt-in parameters), state schema 11 (reads 2–11), prior parameter IDs and ranges, plugin ID, four Tone Lanes, five stereo output positions and 32-sample full rig delay preserved. All 77 factory slots unchanged. Backup v0.9.2 projects because older versions do not accept schema 11.

### Recommended Windows / REAPER acceptance test

1. Extract into a new directory, run `build-windows-x64.bat`, install the generated VST3 bundle, rescan and verify the current v0.13.1 header. Do not overwrite your only v0.9.2 backup.
2. Load a researched multi-amp preset and open Global Pedals. Check the aligned Add pedal selector; add Wah, TS9, Gate and Compressor, turn one to STBY and back ON; Remove and Add only when desired. Verify card count, order, and that settings persist. Drag Gate after TS9 and Compressor to another point. Use the same DI to listen to the intentional order change.
3. Open Effects and check unused modules aren't shown; add delay, drag it before or after reverb, turn it to STBY and back ON. Repeat in an original legacy preset. In v0.13.1, setting an effect's mix to zero keeps the installed card visible. Check that Vibratone remains in its independent tab.
4. Open each amplifier model and NAM amp display, check speaker-free head and red lamp. Toggle power by clicking the lamp in multi-amp mode and compare Mixer power. Check rack faceplates, control readability, and fit at display scaling 100%, 125%, and 150%.
5. Save/reload a custom preset with moved gate/compressor, multiple pedals and FX. Verify exact order, settings, NAM/IR, tone lane routing and effects sends in REAPER. Stop playback or lower monitoring while reordering live: signal order changes can produce audible transients.

## v0.9.2 — Windows build hotfix

- Correct the CMake DSP include path for the optional `srv_bench_v091` target, resolving C1083 on `Tests/bench_v091.cpp`.
- Exclude the benchmark from the default VST3 and automated test build; build it explicitly with `cmake --build build --config Release --target srv_bench_v091` if desired.
- No DSP, preset, parameter, state or VST3 identity changes from v0.9.1. All 77 factory presets retained.
- Extract to a new directory to avoid stale CMake build paths and run `build-windows-x64.bat`. See `Docs/V092_BUILD_HOTFIX.md`.

## New in v0.9.1 — calibration, circuit accuracy and four-lane efficiency

- **Measured references** preset bank: Super Reverb - Reference (4x10) and Super Reverb - Reference (cab bypass). Both use the refined native AB763 model and separate settings fitted against the user-supplied Super Reverb NAM. No NAM or IR required for either preset. The cab-bypass version deliberately has no cabinet; use for analysis or add an IR. Neither is a confirmed SRV recording or an exact capture. All original 75 indices and sounds are retained; total 77 presets.
- **Calibration v2**: 30 unique synthetic DI excitations, split into 10 training, 10 validation and 10 final-test windows; true FFT spectral power, level, crest and envelope dynamics. Search never uses final-test error to choose settings. Cabinet reference test error 7.031 → 6.454 dB; bypass 7.402 → 7.010 dB, with significant residual differences. See `Calibration/README.md` and `Docs/V091_NAM_CALIBRATION.txt`.
- **Steel String Singer #002 → Amplifier → Circuit detail → Refined** restores the previously omitted 820 kΩ high-filter mixing resistor. The default Original option preserves the v0.9.0 topology. All 49 High/Low detents are independently tested against the provisional network's analytic response at four sample rates. This is not pin-for-pin validation of original hardware.
- **DSP efficiency:** contiguous mirrored 4× oversampling histories, division-free delay-line wrap, no per-sample parameter smoothing when settled, no unnecessary tremolo/rotary computations. FIR coefficients, oversampling ratio, summation order, history and fixed latency unchanged. Four-lane CPU benchmarks and original-preset regression in `Docs/V091_VALIDATION.md`.
- **Compatibility:** 702 parameter IDs, state schema 10, four Tone Lanes, five existing stereo bus positions and 32-sample complete rig latency unchanged. The two new preset indices are appended. All portable test assertions now remain enabled in Release builds.

### First REAPER test — v0.9.1

1. Back up working v0.9.0, extract this version to a new folder, run `build-windows-x64.bat`, replace the bundle and rescan. Confirm the header says v0.17.0. 
2. Load an existing four-lane preset. Set your interface to 48 kHz / 256 samples, enable Mixer > Mono DI for a mono guitar DI and Auto protect for normal recording. Compare CPU, meters and sound with v0.9.0. Test independently recorded stereo input with Mono DI off; 512 samples may be useful for the heaviest chains. Record any audible breakup, REAPER RT CPU, sample rate and actual buffer size.
3. Select **Measured references** in the preset bank. Compare both candidates against the actual NAM in a second plugin lane or separate project, with level matching and the same DI. The 4x10 preset assumes a captured amp/cab target. If the NAM is amp-only, compare the cab-bypass preset with matched cabinet/IR processing. Do not interpret the reference as a verified historical setting.
4. Select the #002 on a Tone Lane; compare Original and Refined with High/Low detents swept, matching levels. Save your preference as a user preset. Existing projects default to Original unless this lane detail parameter was already enabled.
5. Verify preset, stem routing, NAM/IR and state recall in REAPER before using the revision in existing production projects.

## Retained from v0.9.0 — routing, circuit refinement and calibration

- Drag the **device title or exposed chassis** to another visible card to move it to that position; the highlighted target shows where the drop will occur. Controls on the card keep their normal knob/switch behavior. The arrow buttons remain as an alternative. Gate and compressor stay at the input; Legacy 0.2 FX order is fixed.
- All installed independent global pedal and post-cabinet effects modules use physical-style ON/OFF rockers with small status lamps, including both shared aux returns. The four original fixed global rack modules also have independent switches; settings are retained while bypassed. Global master front-end bypass remains separate.
- Original hardware-inspired artwork: distinct TS808 square switch and TS9/TS10 rubber pads, different fuzz cases and wah pad, brushed rack rails, cabinet grille/material and speaker dust-cap/mounting details. The native editor does not use photographs or exact branded-panel replicas.
- **Mixer > Console:** eight independent sends (A/B per Tone Lane), 0–100%, post-fader, post-pan, post-alignment, polarity, mute and solo. Only lanes routed to Main (including Main + own stem) feed the shared aux sends; Own stem only does not leak into the main mix. A disabled stem bus retains the prior main fallback.
- **Mixer > Aux Returns:** two independent internal stereo shared reverbs, each with a rack power switch, algorithm, predelay, size, decay, damping, low/high cut and return level. They are 100% wet and summed before main trim/headroom control. Stems retain their own per-lane effects but exclude shared returns; print the main mix to capture aux tails. No extra DAW output buses; the five existing stereo bus positions and latency are unchanged. Both buses default off, all sends default zero. Select Multi-amp mode (even with only Tone Lane A) to use sends and returns.
- **Mixer > Input / Pickup:** optional digital passive pickup/cable RLC model. Manual input load 10–2000 kΩ or Auto first device, coil resistance 3–20 kΩ, inductance 0.8–10 H, total capacitance 100–1500 pF, guitar volume-pot load 100–1000 kΩ. Auto estimates the first enabled global device, otherwise the parallel first devices/amp inputs of powered lanes (a passive split assumption). Mute/solo do not change input impedance. The modeled load readout shows the last audio block. It does not switch physical impedance at the interface or undo the DI's existing loading; start with Off on already-colored recordings, and compare Manual 1 MΩ vs 500 kΩ for a single-coil starting point.
- **Amplifier > Circuit detail**: Original or Refined for AB763 circuit Super Reverb, Vibroverb and Twin Reverb. Adds modeled grid-stopper/Miller response, interstage coupling/conduction recovery, and separate screen-supply response. Not applicable to NAM or other amp families. **Independent Pedals / Global Pedals > TS circuit**: Original or Refined finite gain-bandwidth and slew-rate approximation for TS808/TS9/TS10. Both opt-in. No assertion of a complete transistor-level or SPICE-equivalent model.
- **Calibration**: portable local CLI and Python/NumPy reference generator accept matched mono PCM DI/amp WAVs or the validated NAM SlimmableContainer WaveNet layout. It renders native amp settings, measures level-matched weighted band RMS error across training/holdout windows, searches amp knob settings, and prints a manual starting point. See `Calibration/README.md` and `Docs/V09_NAM_CALIBRATION.txt`. No factory preset is automatically changed. The supplied private NAM and IR are not distributed.
- 46 new parameters appended (702 total IDs), state schema 10 accepts schemas 2–10. All original IDs and 75 factory indices preserved. New pickup, sends and refinements default off; legacy rack switches default on.

### First REAPER test
1. Select a multi-amp preset. Open Global Pedals or Tone Lane Pedals, select Independent pedals, add TS808 and Clean boost. Drag the title of the boost to the overdrive, verify order and audio, then bypass each. Drag a device back. Repeat on lane B and the Effects rack.
2. In Mixer > Aux Returns turn Aux A on; choose Long spring or Plate. Set return near -8 dB. On Console send A from Tone Lane A to 30–50%. Turn its lane reverb down to hear the aux alone; check fader, pan, mute, solo, tail and stem isolation. Enable Aux B (e.g. Studio room or Hall) and send B from another lane. Own stem only does not send to the main mix.
3. Mixer > Input / Pickup: turn On, select Manual, use a 6 kΩ coil, 2.5 H inductance, 470 pF total C, 250 kΩ volume pot and 1000 kΩ load. Sweep 1000 to 500 to 68 kΩ and level-match. Switch to Auto first device, insert a global fuzz and verify the load changes. This is a simulation starting point, not measured SRV pickups.
4. A/B the Original and Refined TS setting with an independent TS pedal and the AB763 Circuit detail on a circuit-mode amp. Use the measured Super Reverb candidate in a new user preset if you want to evaluate it.
5. Save/reopen test project, confirm all per-lane sends, both aux power states, pickup values and refine switches. Verify routing, layout, switches and dragging on Windows at your display scaling. Stop playback before changing chain topology or loading captures.

## Retained from v0.8.0 — Studio workflow and modular signal chains

- Tab order: **Mixer → Global Pedals → Tone Lane Pedals → Amplifier → Cabinet / Mic → Vibratone → Effects → Routing**. Mixer is first as a control view; the actual lane mixer is downstream of effects. Selecting a Tone Lane keeps the current tab open.
- Mixer: four narrow Tone Lane strips and a main stereo strip. Vertical level faders, horizontal pan sliders, small PWR/MUTE/SOLO/POL buttons, alignment controls and vertical peak meters. Rig output, Mono DI and Auto protect are retained on the main strip.
- Tone Lane Pedals: original modeled enclosures, physical-style switches and subtle on/off indicators. Global pedals and post-cabinet effects have rack-style panels. Graphics are original hardware-inspired art, not photographic exact replicas. 
- To build/edit a movable chain, choose **Multi-amp** and the **Independent pedals** mode. Select **Add pedal +**, then use the small earlier/later arrow buttons and Remove. Switching a pedal off bypasses it without uninstalling it; Remove excludes it while retaining its last settings. Each type may appear once per chain. Gate and compressor are fixed input-conditioning stages, followed by eight freely reorderable pedals. Global pedal additions also activate the global front end. The original legacy board remains selectable to preserve past tones; choosing Add from it switches to the independent board (not a bit-identical conversion of legacy controls).
- Effects: per Tone Lane, select Add effect, move earlier/later, bypass or remove Tremolo, Analog Delay and Reverb. Vibratone remains separately controlled in its dedicated tab. Default effect order is unchanged. Add/remove are available in Legacy 0.2 mode, but reordering requires Multi-amp. A one-lane Multi-amp rig supports the full chain editor.
- Chain membership and order are stored in project/user presets: 23 appended IDs (656 total), schema 9; original IDs, preset indices, algorithm defaults, four stem bus positions and fixed latency retain compatibility. Aux bus display names now read Tone Lane A–D; check your DAW pin assignments after upgrading.
- No new amp model or circuit accuracy claim in this release. The v0.7 #002, NAM and IR support are retained.
 
### v0.8.0 first test in REAPER
1. Select a multi-amp preset. Verify the reordered tabs, vertical faders, horizontal pan and small illuminated PWR/MUTE/SOLO/POL buttons. Enable one, then four Tone Lanes; check meters and faders. 
2. Open Tone Lane A's Pedals and add TS808 and Clean boost. Move Boost before/after TS808; listen to the different response. Bypass one, remove it, add it back. Confirm its knob settings were retained. Repeat in B and confirm A is unchanged.
3. In Global Pedals add a pedal, check that all powered lanes respond and that its bypass returns the preceding signal. Reorder two global devices. Global rack panels are shown in signal order, including when arranged in two columns (numbered from top to bottom, then left to right).
4. In Effects, add/remove and reorder delay, tremolo and reverb; set each mix above zero to hear the difference. Bypass and re-add; note active tails may decay or be muted by the stage's smoothing. 
5. Save a user preset and reload it; verify all four independent orders, bypass states and effect selections. Restore a v0.7 preset or project; original chain placement should be retained. Verify Routing in REAPER and at different editor sizes.
6. See `Docs/V08_VALIDATION.md` for the automated regression coverage and remaining target-PC checks.

## Retained from v0.7.0 — Steel String Singer #002
- Each lane's Amplifier dropdown now includes **Steel String Singer #002**, a separate native circuit-derived amp model. The existing Steel String Clean option, NAM capture and all eight earlier native models remain available.
- The model contains a 5751-inspired two-stage input, a component-network tone stack, independent seven-detent High and Low filters, the 300 mH inductor, Rock/Jazz, Bright, Deep and the later Mid Accent variant, a recovery/cathode-follower approximation and a four-6L6GC-style reduced-order power stage. It is not a complete SPICE model or measured capture.
- Volume and Level (master), Bass, Mid, Treble, Presence, Sag trim and Bias trim are available on the existing uniform knob grid. Parallel clean blend is disabled for #002 because it is not part of the amplifier circuit. The six mode/filter options are in the dedicated switch row.
- Each lane independently stores the model and filter settings. Cabinets, dual mics, IRs, NAM selection, stereo routing and four lanes are unchanged. Save the combination as a user preset to recall it.
- Existing amp choice range/IDs, plugin ID, all 75 factory presets and 32-sample total rig latency are preserved. 28 new parameter IDs appended after the v0.6.1 layout (633 total unique IDs); state schema 8 restores older projects using #002 off by default.
- Circuit mapping, assumptions, references and validation are in `Docs/SSS002_CIRCUIT.md` and `Docs/V07_VALIDATION.md`.

### Suggested #002 first listening test
1. Start with a clean mono DI; select Lane A, Amplifier, Steel String Singer #002.
2. Select Rock voicing, Bright/Deep/Mid Accent off, High position 4, Low position 3. Set Volume 5.5, Level 7, Bass/Mid/Treble 5, Presence 5, Sag 20%, Bias 50%; disable pedals and other effects initially. These are engineering starter settings, not verified historical knob positions.
3. In Cabinet / Mic use a clean native cabinet or an appropriate user IR; Bypass is useful for analysis, not a typical finished guitar sound. Adjust lane fader or rig output for comfortable monitoring.
4. Sweep High and Low independently. Compare picking dynamics with the existing Steel String Clean using the same DI, cabinet and level. Add a second amp in another lane to build a blended rig.
5. Save a new user preset and reload to check independent controls. At 48 kHz, start with the existing Mono DI and Auto protect performance options, and 256–512 ASIO samples if needed.

## Retained from v0.6.1
- Four **explicitly lane-bound** amplifier menus and eight lane/cabinet-specific menus. The selected lane is named in the Cabinet / Mic page; switching Lane A–D keeps that tab open and displays that lane's independent cabinet A/B models, file statuses, mic settings and stereo mode. File-picker titles identify the original target lane/cabinet and callbacks cannot write the currently viewed lane accidentally.
- Native cabinet or User IR is selectable per cabinet per lane. Native selection retains a loaded IR as an inactive file so it can be reselected instantly. The new Cabinet / Mic header includes the selected lane's power and NAM Amp only / Full rig controls. Selecting a full-rig capture bypasses cabinet processing by design; choose Amp only if the capture is appropriate for a separate cabinet. Lane cards show dual cabinet and IR choices.
- Uniform control style: 40-pixel nominal knob diameter, 12-pixel control labels/value fields/dropdown/button fonts, stable two-row five-column amplifier knob grid and dedicated row for circuit/NAM options. Unavailable controls remain in their slots disabled instead of resizing the other controls. Minimum editor size is now 1200×950 logical pixels, default 1280×960.
- Each of the four virtual native microphones per lane has front-view X/Y drag and a side-view distance drag, as well as numeric controls. Select Mic 1 or Mic 2 using the buttons; the numbered speaker markers follow the selected mic. X offset is 0–100% of cone radius plus a Left/Right selector (retains the v0.6 X parameter range and automation); Y is signed -100% to +100% of radius (negative below center), distance is 2–100 cm measured from the speaker plane. Dragging across the center automatically changes the X side. Mic 2 blend is independent; zero means silent Mic 2.
- Both mic views are derived from the same parameter IDs. Front view is a magnified modeled speaker cone (not individual speaker selection), side view is a distance scale. The symmetric cone model makes equal-radius positions and mirror positions equivalent. New radial off-axis coloration, distance-dependent level, high-frequency loss, proximity-bass change, and relative fractional propagation delay affect the actual native cabinet audio. Smoothing prevents abrupt parameter jumps; phase/delay differences between mics are intentional effects, not additional host PDC. The model is analytic, not a multi-dimensional set of measured cabinet IRs.
- Imported IRs have a fixed captured mic position. Native position controls are disabled for selected IRs and Full rig NAM; change to a native cabinet to use spatial mic controls. A mono output uses the A cabinet. Enable stereo and dual cabinet mode to hear B.
- Existing 75 factory presets retain their original 48 kHz default-position output exactly in the regression render. 48 new position/side/distance parameters appended after the v0.6 layout (605 total unique IDs). The prior schema 7 migration (also retained in schema 8) restores missing v0.6 values with Y=0, X side=Right, distance=2 cm.
- Portable tests for all four lanes, eight distinct IR routes, mic axes, distance propagation at 8–192 kHz, isolation, smoothing, and cross-version compatibility passed. Windows build and real REAPER/editor tests remain pending.

## Retained from v0.6.0
- Exactly four parallel lanes (A–D); one old five-amp factory rig removed, 75 presets remain (43 originals, six circuit rigs and 26 researched variants). Existing research notes retained.
- The Circuit lab and separate NAM/IR tabs are removed. Routing replaces them. Each lane has its own Amplifier, Cabinet / Mic, Effects and Vibratone controls.
- Amplifier dropdown: eight original native models, circuit-derived #002, plus NAM capture. Load NAM defaults to an efficient submodel when available; Load full NAM chooses the full submodel. Each lane independently retains its local path. Amp only / Full rig controls downstream cabinet routing. Native amp knobs are not capture parameters.
- Cabinet dropdowns: native cabinet, Bypass, or User IR from PC. Load or replace independently per cabinet A and B. Select single cabinet or dual cabinet stereo; A is left, B right when stereo. Mode is saved per lane. Single uses cabinet A on both channels. Mono host output uses A only. Choose a stereo output for dual-cab use.
- Native cabinet mic 1 and mic 2: dynamic, ribbon, condenser, independent X/Y/distance and mic 2 blend. Drag the numbered marker on the enlarged speaker or use the side distance view. A zero mic 2 blend means only mic 1 is audible. Cab B level is independent. Modeled mic responses are approximations, not measured mic/position IRs. IR selection uses the captured response; its mic position is fixed and native mic controls are disabled. Low/high cuts apply to native paths, shared by both cabinets.
- Routing per lane: Main mix, Main + own stem, Own stem only. Four named stereo auxiliary buses. Stems are post lane effects, alignment, polarity, mute/solo, fader and pan but pre main mix gain/headroom limiter. If the host disables a requested aux bus, the audio falls back to main to avoid accidental silence. Set lane fader conservatively; stems are floating-point, not independently limited.
- Expandable preset menu: Original rigs -> song tones / multi-amp / circuit; Researched songs -> album -> songs; User presets. Search, favorites and separate filters remain.
- 633 unique parameter IDs (605 prior + 28 new). 32 sample fixed latency retained. Mono DI and Auto protect are recommended for simultaneous amps. Existing effects, pedals and reverb algorithms retained.

## Build and install
1. Back up the working v0.8.0 VST3 bundle, source folder, user presets and important REAPER projects.
2. Extract this ZIP to a new folder. Requires Visual Studio 2022 Community (Desktop development with C++, CMake tools and Windows SDK), CMake 3.22+ and Git. The script fetches JUCE 8.0.6 unless you configure a local checkout manually.
3. Run `build-windows-x64.bat`; it builds Release and runs all included portable test suites, then copies the VST3 bundle to `dist/Vintage Blues Tone Studio.vst3`.
4. Close REAPER. Replace the entire old VST3 bundle in `C:/Program Files/Common Files/VST3` (administrator access may be required). Rescan in REAPER; confirm v0.17.0 in the header. Do not leave competing versions with the same plugin ID in different scan directories.
5. Use a new REAPER test project first, with mono guitar DI (disable direct monitoring). Start 48 kHz / 256 or 512 ASIO samples. Audio device rate and buffer are set in REAPER/interface, not the plugin.

Manual build:

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_TESTS=ON -DSRV_BUILD_PLUGIN=ON
    cmake --build build --config Release --parallel
    ctest --test-dir build -C Release --output-on-failure

Use `-DSRV_JUCE_DIR="C:/path/to/JUCE"` for an existing JUCE 8.0.6 checkout. For DSP tests only, use `-DSRV_BUILD_PLUGIN=OFF`.

## Test your supplied files
1. Set REAPER audio rate to 48000 Hz (the NAM capture's rate).
2. Select Lane A -> Amplifier -> NAM capture, then select your FNDR BFSR VB Edge WRM2 CAB FREE.nam file. Load from PC. The efficient version selects the 0.5 submodel (3 channels); Load full NAM selects 1.0 (8 channels).
3. **Important conflict:** your file name says CAB FREE but its metadata identifies the model as amp_cab. To avoid double cabinet processing, the loader initially selects Full rig. If you know this is an amp-only capture, change NAM includes cabinet to Amp only before applying external IRs. A Full rig bypasses native/external cabinets and Vibratone.
4. Open Cabinet / Mic. Select User IR from PC in Cabinet A, then load your 1960-G12M25-SM57-Cone-3in.wav file. If Amp only is selected it processes your signal. In dual stereo select Cabinet B separately; try another native cabinet or IR.
5. Your private captures are not bundled or copied into the project; presets store absolute local paths. Keep source files in a stable folder. When missing or incompatible there is a visible error and a native fallback.
6. The newer NAM 0.7.0 SlimmableContainer format is supported for the supplied WaveNet layout; classic mono WaveNet and LSTM remain supported. Other newer architectures or active features can be rejected instead of being rendered incorrectly. NAM requires matching sample rate; no NAM sample rate conversion yet. IRs are resampled to host rate up to 65536 taps (your 48 kHz, 24000-tap IR works at 48/96 kHz; 192 kHz exceeds the cap).
7. Stop playback before switching heavy capture/IR files for the safest experience. Full NAM and long IRs on multiple lanes can consume significant CPU; watch DSP% and late-block count. Use Mixer -> Mono DI and Auto protect when practical.

## REAPER stem-routing trial
1. Insert plugin on mono DI source track. Enable A–D using Mixer. Choose independent tones and pan/levels. Select Multi-amp mode (legacy uses Lane A only).
2. In Mixer > Routing choose Main + own stem or Own stem only per lane.
3. Configure plugin track for 10 track channels and confirm FX pin connector lists ten output pins (Main 1/2; A 3/4; B 5/6; C 7/8; D 9/10 when all buses active). If REAPER disables buses, enable them in its FX pin configuration; pair numbering can change with disabled buses.
4. Create four receiving tracks. In source track routing create sends from audio channel pairs 3/4, 5/6, 7/8, 9/10 respectively, to each destination track's 1/2. Alternatively use REAPER's FX multi-output routing feature if offered. On destination tracks choose Record: output (stereo) when printing the processed stems, and arm them.
5. Avoid monitoring duplicated audio: if monitoring through destination tracks, use Own stem only or disable duplicate master sends. Confirm muting a lane silences its corresponding stem.
6. Save, close and reopen test project; confirm NAM, IR, mic model/positions, cabinet mode and lane routes restore.

## Cabinet and microphone acceptance test
1. On Cabinet / Mic, click Lane A. Select a native 4x10 for A. Select Dual cabinet stereo, choose a different cabinet or IR for B. Click other lanes while staying on Cabinet / Mic and give each a different native/IR selection. Return to each lane to verify the menus, loaded filenames and microphone settings follow it. Lane power is independent; turn on the intended lane to hear it.
2. For a NAM amplifier, choose Amp only in the Cabinet / Mic header when using a separate cabinet. Full rig bypass is deliberate.
3. Choose a native cabinet. Select Mic 1, drag left/right/up/down on the enlarged speaker, then drag its numbered marker sideways in the distance view. Numeric X side / offset, Y and Distance should track the graphics. Inspect sonic changes using the lane stem or solo. Reset to Y=0, distance=2 cm for close placement.
4. Select Mic 2, turn its blend above zero, move it independently. Try distances 2, 20, 60 and 100 cm. Distances change gain, high/low frequency response and relative delay; adjust level for fair loudness comparisons.
5. Try two different IR files in the same cabinet slot on different lanes. Switch back and forth and reload the user preset/session. With IR selected the spatial controls should be disabled because the recording contains the real fixed mic position.
6. Switch presets with the Amplifier tab open. The nine native knobs stay in fixed slots at identical dimensions, even with different circuit choices or NAM; options not in use are disabled. Resize the window within its supported range and verify no clipping or layout overlap. Keep a Windows build log and report any visual/host issues.

## Compatibility and limits
- APVTS IDs for lanes A–D preserved; E/F parameters removed. IDs for new cab/routing features appended. Old saved parameter states schemas 2–5 migrate by ID and ignore E/F; state schema 7 stores dual-cab IR paths, NAM quality and independent microphone positions; schema 6 migrates. Factory index after removed old index 42 shifts by one; stable favorite keys are preserved. Old five-amp user presets become four-lane configurations (old factory label maps to a nearby four-combo preset). Review automation and host program indices before using old sessions.
- Native circuit and rotary models from v0.5.0 are physically motivated approximations, not measured exact circuit or final reference-tone matches. No claim of exact historical sound or mic replication.
- See Docs/V061_VALIDATION.md for test results and pending target-host checks. Previous circuit, rotary and historical gear research documents retained as archives.
