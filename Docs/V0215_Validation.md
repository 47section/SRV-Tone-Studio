# v0.21.5 — fuzz stability, level controls, feedback, MIDI wah and artwork

Both the Windows x64 native standalone and VST3 targets use this same source, editor, DSP engine, artwork and additive parameter layout. The existing VST3 identity, ASIO default, 157 factory program IDs, preset data path and parameter IDs are retained. The package is source code, not compiled Windows binaries.

## Corrected artwork and selectors

* The Silvertone 1484 summary is cropped to the live faceplate, removing the enclosing tolex and blank strip; lamp masking is registered to the crop. The large amp page remains as in v0.21.4.
* British 4x12 G12H 55Hz slant (cabinet model 14) receives its own 609 x 650 RGBA cutout with a distinct sloped upper grille and visible right wedge. The previous straight cabinet was not a suitable illustration. The new asset is a generated photographic rendition, not a photo of a verified original cabinet. Model 13 and 15 retain their existing straight cabinet images. The new sprite is used in Studio, Precision and the summary, with the same Y=580 floor anchor. The rectangular microphone target is a calibrated approximation of the projected grille, not a physically modeled sloping surface. Cabinet DSP is unchanged.
* Reserved IR menu ID 8 is no longer exposed; Load IR and Unload IR handle the existing IR enable values and external files. Existing sessions with IR selection continue to recall those IDs and display IR loaded/missing.
* User presets with an active NAM default to the NAM Captures subfolder. Existing preset IDs and root-file favorite keys are unchanged. External NAM and IR paths are references, not copied/embedded captures. The bank is a preset category/folder, not a capture-management database.

## DSP findings and corrections

The earlier silicon BC108 circuit could latch into a sustained rail-level waveform after the stimulus stopped; the germanium two-transistor model could collapse at high fuzz settings, while the Tone Bender MkII's gate-like attack response suppressed its output. A direct deterministic probe reproduced these issues without an amp or cabinet. The correction uses a monotonic load-line solve bounded by collector voltage rails, changes the cascade feedback sign/amount, removes the hard attack-dependent suppression, and adjusts output calibration. No related change is made to Original silicon, Legacy germanium or other pedal circuits. Exact device matching remains unverified, including transistor tolerances, leakage, temperature and real hardware bias behavior.

The shared pickup/global-pedals output is copied into every audible chain before per-chain feedback injection, pedals, amplifier and cabinet. Equal split-input peaks and different post-chain levels are expected; the latter depend on gain, amp model, cabinet, effects and individual fader/pan settings. Dormant/muted/solo-excluded chains may report no meter signal. New meters identify the pre-lane split and post-rig/pre-trim output separately.

Optional Match levels measures energy on the same playing window across at least two audible chains, two seconds of signal detection with a ten-second collection timeout. It derives fixed post-rig trim gains (range -30 to +18 dB), leaves the amplifier and mixer faders untouched, and avoids ongoing AGC. Extremely disparate outputs may not match exactly within the finite trim range. Re-match after changing tones. Master peak protection may still operate; use the existing headroom indication and mixer levels. This is relative RMS matching, not loudness-standard or hardware-level calibration.

Each modern chain has two independently adjustable, opt-in internal feedback returns: a narrow resonant, excitation-dependent acoustic-style path (90–1600 Hz) and a delayed output-to-input loop (35–250 ms). Both are limited, smoothed, and release as dry input decays. They are musical approximations; not a physical feedback-loop measurement or a guarantee of sustained real guitar feedback. Neither uses physical audio-interface loopback. Start at low monitor level. Defaults are zero and leave previous configurations unchanged.

MIDI wah control is mapped separately for Global and A-D; use Manual mode and enable the desired wah. Channel 0 accepts all MIDI channels; CC -1 disables a target. The live position is not written over the stored knob or automation value by the audio callback. The last CC in a block is used, and existing wah control smoothing applies. Standalone enables MIDI device selection through JUCE; the VST3 advertises MIDI input. General MIDI learn, mapping duplicate wah pedals, pedal switching and sample-accurate CC timing remain future work. Host/device compatibility requires Windows testing.

## Validation

* 37 C++ portable tests passed with g++ C++17, optimization and assertions enabled. 9 Python/static source audits passed. Actual Windows/JUCE targets were not compiled in this environment. Native ASIO, VST3 host discovery, MIDI controller and on-screen visual validation remain Windows acceptance items.
* 36 direct fuzz circuit cases at base sample rates 44.1/48/96/192 kHz (4x circuit tick rates), all three circuits at 20%, 50% and 100% fuzz: finite output, usable signal RMS, silent initial output and decay to below -80 dBFS peak after the stimulus. 24 additional quiet-signal primary and duplicate pedalboard tests pass.
* Equal split input for two different amp configurations, different post-rig outputs, unchanged pre-trim energy, constant stem gain tests, fixed RMS trim calculation, rejected insufficient signal and changed mask.
* 12 feedback tests at the four sample rates for either independent return or both together, high return settings, bounded injection and decay.
* MIDI target channel/CC filtering, omni, disabled mapping, manual knob takeover tested in portable logic. Device and DAW routing are not tested here.
* Cabinet calibration tests: 14,250 projected mic poses, 85,500 relative drag/clamp cases, 64 independent parameter IDs and 1,066 layout checks.

## Factory regression

Deterministic render of every previous factory configuration (4,096 stereo samples at 48 kHz). 138/157 are bit-for-bit identical. Exactly 19 differ, all of which include one of the corrected fuzz variants; no other factory render differed. The list is in V0215_Test_Log.txt. This is intentional, not an assertion that the affected tones match historical recordings. All programs remain available.

## Windows acceptance

1. Extract to a new folder. Close prior standalone instance and DAW before running build-native-windows-x64.bat and build-windows-x64.bat, respectively. Back up the previous VST3; do not install two bundles with identical IDs.
2. Verify the new version on both headers. Select Silvertone and the G12H 55Hz slant model; inspect Studio and Precision. Load/unload an IR and reopen a previously saved IR rig.
3. Compare each of the three fuzz variations with a guitar at soft and strong attack and at idle; compare original variants.
4. Test two active chains in Mixer > Levels / Feedback with a direct guitar signal, Match levels, and then confirm existing faders retain values. Reset trims. Start feedback settings low and increase the two returns independently.
5. Standalone: enable MIDI device in Audio Settings; set the controller's transmitted CC and channel in Mixer > MIDI Wah, switch Global or chain wah to Manual/On and sweep. VST3: route MIDI to the FX from the DAW and perform the same test. Check the GUI live treadle indication.
6. Load a NAM model, Save as, check the NAM Captures bank and reload it. Keep the NAM file accessible. Verify older user presets, favorites, original sessions and DAW automation.
