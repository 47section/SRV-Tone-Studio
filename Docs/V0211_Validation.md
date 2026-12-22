# Vintage Blues Tone Studio v0.21.1 — release and verification
## Scope
This source release updates the same processor and editor for Windows x64 standalone and VST3. It retains the Vintage Blues Tone Studio product name, VST3 manufacturer/plugin codes, bundle identity, preset storage, existing 132 permanent factory programs, and blank startup preset selector. The v0.21.0 artist hierarchy remains. New tone circuits are prototype circuit-informed models; there are no new playable Hendrix songs in this release.

### Amplifier selector and hardware controls
- Removed the selectable NAM row; its former menu ID 9 is reserved. Use Load NAM or Load Full. Only a successful parse/publication switches the active model to the generic panel; cancelling or an invalid capture does not change the previous active model. The loaded capture is shown as non-item placeholder text in the selector. Selecting a native amp disables NAM while keeping its file; unload clears the capture and restores the underlying native amp. Missing saved captures show unavailable and may be unloaded. Existing four NAM tone controls remain available for a valid capture.
- Two-position amp switches use custom drawn chrome toggle levers, with their text and state shown beside the lever. Switches are live latching controls using the original parameter attachments, not decorative images. The faceplate maintains a consistent outer frame with a right-side bank; 3+ position filter/channel selectors remain dropdowns in that bank. Software circuit/detail choices and trims stay above the faceplate.
- All photos and rotary artwork from 0.21.0 are retained. The physical layout was tested as integer geometry, not as a rendered Windows GUI.

### New selectable models (all four signal chains)
| Category | New model | Parameter mapping |
|---|---|---|
| Amplifier | JTM45/100 KT66 early revision | hendrixAmp = 1 |
| Amplifier | JTM100 Black Flag EL34 1967 | hendrixAmp = 2 |
| Amplifier | Super Lead 100 EL34 1969-70 | hendrixAmp = 3 |
| Amplifier | Blackface Showman non-reverb | hendrixAmp = 4 |
| Cabinet | British 4x12 G12H 55 Hz straight | hendrixCabA/B = 1 |
| Cabinet | British 4x12 G12H 55 Hz slant | hendrixCabA/B = 2 |
| Cabinet | British 4x12 G12M 75 Hz | hendrixCabA/B = 3 |
| Cabinet | JBL D130F 2x15 | hendrixCabA/B = 4 |
| Cabinet | American Twin 2x12 | hendrixCabA/B = 5 |
| Pedal | Transformer Octavia 1967 | octCircuit / copy_octCircuit = 1 |
| Pedal | BC108 Fuzz Face silicon | siCircuit / copy_siCircuit = 1 |
| Preamp modulation | Uni-Vibe optical chorus/vibrato, speed 0.2–8 Hz and intensity | vibeOn, vibeRate, vibeDepth, vibeMode |

Use the lane pedal Add Pedal selector for either new fuzz or octave variant, or the Circuit dropdown after installation. Each variant is adjustable and can be independently duplicated. Uni-Vibe is an auxiliary fixed-position optical circuit at the end of the modern independent signal-chain pedal board, before the amp (not a reorderable stompbox yet). Its standby control is on the top row of the Signal Chain Pedals tab. Original Clyde McCoy/V846 and Cry Baby circuits and germanium Fuzz Face remain available. No unverified modifications were made to their old sound. The new input impedance estimates apply only to selected new pedals. Existing 4x12 images, JBL and Twin family images and classic-family amp panel photographs are reused at this point, not exact revision-specific or angled-cabinet photographs.

### Modeling and source boundaries
The Marshall variants use the existing triode/load-line, capacitor-network tone stack and approximate push-pull power-stage architecture with revision-specific part sets, shared vs split cathode arrangement, mixer and bright network settings and different feedback/supply assumptions. The Showman uses a separate blackface non-reverb voicing and signal path. The speaker cabinet selections are independent parametric electroacoustic voicings, not captured IRs or full loudspeaker/transformer impedance simulations: 55 Hz and 75 Hz refer to nominal free-air driver resonance, not finished enclosure resonance. The silicon circuit uses NPN incremental transistor/load-line behavior and nominal bias/feedback/RC values; transformer octave uses two approximate rectifier branches and coupling; optical Vibe uses four nonidentical variable RC all-pass stages, estimated lamp illumination/lag and chorus/vibrato selection. These are not component-by-component SPICE netlist solutions or hardware-matched digital twins. No historical claim is made that every session used a precise model or cabinet.
- Marshall 1959 service drawing: https://schematicheaven.net/marshallamps/jmp_superlead_100w_1959.pdf#page=3
- Celestion references: https://celestion.com/product/heritage-series-g12h55/ and https://celestion.com/product/heritage-series-g12m/
- Silicon nominal topology: https://beavisaudio.com/beavisboard/projects/bbp_FuzzFace_Rev1_1.pdf#page=1
- Octavia context: https://www.roger-mayer.co.uk/history.htm and https://www.roger-mayer.co.uk/vision_octavia.htm
- Optical stages: https://catalinbread.com/blogs/catalinbread-cabinet/shin-ei-uni-vibe
- See CircuitReferenceManifest.json and HendrixPresetPlan.json for source uncertainty and the remaining netlist/measurements gates. No original artist preset was retargeted. Pending: hardware-conformance/reference validation, revision-specific wah and artwork, reorderable Vibe, Hendrix song presets, Filmosound 385 and Silvertone 1484.

## Native Windows build
Run build-native-windows-x64.bat normally: ASIO is ON, WASAPI remains ON. Windows native/combined builds fetch JUCE 8.0.11 (first version with bundled headers); VST3-only retains JUCE 8.0.6. A local JUCE 8.0.11+ checkout may be provided via SRV_JUCE_DIR. An older checkout requires local ASIO SDK headers (SRV_ASIO_SDK_DIR). An explicit SRV_ENABLE_ASIO=OFF build retains WASAPI only. Install the audio interface vendor's actual ASIO driver separately. Do not redistribute the resulting binaries without reviewing the JUCE and Steinberg ASIO licensing terms; bundled headers are GPLv3. Reference: https://github.com/juce-framework/JUCE/blob/master/CHANGE_LIST.md and https://www.kvraudio.com/news/juce-8-0-11-now-available-65579.
The ZIP does not include JUCE, an ASIO driver, MSVC, compiled Windows binaries, signed installers or external SDK files.

## Portable validation
- GCC C++17 with assertions enabled: all 32 earlier portable tests/audits passed, and new test_v0211.cpp separately passed (33 total). New DSP tests run 44.1/48/96/192 kHz, distinct amp renders, tone response, silence, both cabinet slots, direct/duplicate pedal variants, Vibe bypass and mode variation, and four enabled chains at 48 kHz.
- Existing factory stereo render fixture using 4096 samples per channel at 48 kHz: all 132 factory renders unchanged from v0.21.0, 4,325,376 bytes, SHA256 e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e. This is a numerical regression fixture, not proof of universal tone or live hardware matching.
- 23,452 amp layout combinations across all 22 model mappings, including switch-bank nonoverlap and power/knob clearance. All existing source audits plus new audit_v0211_source.py pass. Runtime Windows UI and audio device behavior cannot be validated in this portable Linux environment (no MSVC/JUCE/CMake setup).
- 44 new lane parameters (11 per lane) appended after the existing NAM tone parameters. Original choice bounds and parameter creation order remain unchanged. Prior saved sessions lacking new parameters use neutral defaults; no schema bump or old parameter removal. Static source audit rather than an instantiated Windows APVTS host-index test.

## Windows acceptance checklist
1. Back up last known-good plugin bundle and standalone executable. Extract to a new directory; do not overwrite old source or install multiple copies of the same-ID plugin into scanned paths.
2. Run build-windows-x64.bat and build-native-windows-x64.bat. Verify tests and native --self-test succeed. Release defaults are separate build folders. Confirm standalone Audio Settings shows ASIO after installing the Fractal vendor driver, plus WASAPI. Start at 48 kHz/256 or 512 samples, select correct input/output, disable dry direct monitoring, then arm monitoring. Confirm no audio when muted.
3. Test blank preset selector on opening both editions and when restoring a DAW session. Confirm artist and existing factory presets.
4. Open Amplifier tab, inspect all amp choices (no selectable NAM). Load invalid and cancel; verify no change. Load valid NAM and Full NAM, verify generic panel; select native amplifier; load again and unload. Test volume, bass, mid, treble and full-rig cab lock behavior.
5. At smallest supported UI size and desktop DPI settings, inspect all switch banks, verify lever position and parameter/state changes, multi-position options, color contrast, no overlap, and mouse/keyboard access. Test saved automation and reopen.
6. On each lane, select new amps and A/B cabinets, confirm Studio/Precision displays and that native fallback is restored correctly. Install each new pedal variant, duplicate it, change circuit, standby/remove; try Vibe speed/intensity in Chorus/Vibrato. Verify actual guitar response, idle hiss, device latency and four-chain load; back up and roll back if needed.
