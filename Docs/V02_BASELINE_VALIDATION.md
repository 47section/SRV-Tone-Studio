# Validation report — SRV Tone Studio 0.2.0

## Executed in the project workspace

Environment: Linux x86_64, GCC 14.2.0, native C++17.
The DSP source in this archive was compiled with warnings enabled, optimized,
and run as an independent console test program.

```
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic Tests/test_engine.cpp -o srv_engine_tests
./srv_engine_tests
```

Assertions remain enabled in the test translation unit even when NDEBUG is
passed. The test signal is synthetic, not a real instrument or an SRV recording.

Result:
```
Oversampling: FIR latency 16 samples; impulse sum 1
Preset sweep: 320 cases, RMS 0.0427755 .. 0.37837, max peak 0.928605
Block-size invariance: passed
Silence, malformed input, extreme automation and feedback decay: passed
All DSP checks passed in 4.90 s
```

The preset sweep covers 32 presets × 5 sample rates (44.1, 48, 88.2, 96,
192 kHz) × 2 channel configurations (mono and stereo). It checks finite output,
bounded amplitude and nonzero RMS. It does not compare tone fidelity against
recordings or guarantee that every parameter combination is stable.

Also executed with AddressSanitizer and UndefinedBehaviorSanitizer:
```
g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer Tests/test_engine.cpp -o srv_sanitized
ASAN_OPTIONS=detect_leaks=0 ./srv_sanitized
```
Result: all assertions passed and sanitizers reported no address/undefined
behavior errors. LeakSanitizer could not run in the restricted execution
environment; leak checks are unverified.

## Not yet executed
- Windows Visual Studio 2022 x64 configure/build or CI workflow.
- JUCE wrapper compilation/link, VST3 bundle verification, plug-in host scan.
- VST3 validation via Steinberg validator or pluginval.
- REAPER/Cubase or another host playback, automation/state interaction.
- UI inspection including DPI scaling, file dialogs and control layout.
- Calibrated guitar DI listening, level matching or reference audio comparison.

The workspace lacks CMake, Windows compiler and a JUCE checkout. The attempt
to query the JUCE upstream Git repository failed certificate validation; the
source was not obtained. The project is prepared for a normal Windows build,
but no Windows installer or binary is claimed.

## Next acceptance checklist (Windows)
- [ ] Build Release x64 and verify Contents/x86_64-win module in VST3 bundle.
- [ ] Run CTest, VST3 validation and a DAW scan.
- [ ] Load mono-mono, mono-stereo and stereo-stereo.
- [ ] Test 44.1/48/96 kHz and 32–1024 sample host buffers.
- [ ] Record a clean guitar DI and render all factory programs.
- [ ] Switch presets and automate wah/drive/reverb/output; inspect for pops.
- [ ] Save/reopen DAW project and .srvtone file; confirm state roundtrip.
- [ ] Check GUI on Windows at 100%, 125%, 150% and 200% DPI.
- [ ] Profile CPU, dropouts, feedback tails and repeated session use.
- [ ] Perform level-matched reference listening; adjust the models and preset bank.
