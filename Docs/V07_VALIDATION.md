# v0.7.0 validation and limitations

## Portable build and test result

The independent C++17 DSP test executables were built using g++ -O2 on a Linux x86-64 workspace. This is not a Windows/JUCE/VST3 binary build. The Windows batch script and GitHub Actions workflow include the new seventh test executable.

- Existing test_engine, test_rig, test_circuits, test_v05, test_v06 and test_v061 passed. These cover original amplifier/pedal/reverb models, circuit routes, factory presets, stereo cabinets/IR, legacy NAM diagnostic models, microphone positioning, automation, and output stem routing.
- test_v07 passed with the new #002 circuit model. All seven high and seven low detents show different measured transfer magnitudes; Rock/Jazz, Bright, Deep and Mid Accent produce measurable signal differences, as do Volume, Level, Bass, Mid, Treble, Presence, Sag and Bias trims. The parallel clean control does not alter #002. The model's output differs from legacy Steel String Clean. Test signals are synthetic; no measured original-amplifier reference was available.
- Tested at 44.1, 48, 96 and 192 kHz with all seven opposite high/low detent pairings at each rate. Bounded finite output during a rapid-switch/knob stress test, exact silent startup, default fallback on malformed choices, and block-size invariance for the fixed-settings render. This does not establish inaudible switching or SPICE agreement.
- Independent four-lane output test: change Bright only on Lane C, compare all eight stereo stems; only C's two channels change. Four #002 lanes can operate together while preserving lane-specific settings and existing cabinet routing.
- Parameter uniqueness: 633 IDs (28 appended, 605 retained). Original amp choice range and plugin ID are unchanged.
- Cross-version regression: v0.6.1 and v0.7.0 rendered all 75 existing presets at 48 kHz, 4096 samples per stereo channel, with identical test input and compiler flags; the 614,400 float samples matched bit-for-bit. The comparison was repeated after final gain calibration. State schema 8 migration keeps earlier settings and defaults new choices to original Steel String Clean.
- Four native #002 lanes with native cabinet processing, Mono DI, stereo output at 48 kHz, blocks of 256 samples (5.333 ms audio budget): 2 seconds of audio took 0.569 seconds wall time, about 28.4% average budget; observed worst single block was 8.50 ms. This isolated synthetic timing was on this workspace and includes scheduler variability. It is not a no-dropout guarantee. A real Windows ASIO/REAPER session may perform differently; use 256/512 sample buffers, Mono DI, and DSP meter/late-block count to validate on the target PC.

## Pending verification on Windows

Build in a fresh folder with Visual Studio 2022 x64 and JUCE 8.0.6 using the included build-windows-x64.bat. Test the editor's six switch dropdowns, amp-menu selection, NAM fallback, selected lane, automation, project save/reload, preset recall and UI size. No Windows compiler, JUCE library or REAPER host was available in this environment. No Windows VST3 binary is included.

## Circuit validation limitations

See SSS002_CIRCUIT.md for exact source attribution, provisional filter mapping, gain calibration assumptions and explicit missing hardware modeling. No conclusion of exact original-amplifier or record-tone reproduction is made. The next accuracy milestone is comparison with the actual revision-pinned layout or SPICE netlist and measured/reference captures.
