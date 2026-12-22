# v0.3.0 validation report

Independent C++17 DSP tests executed on Linux x86_64 (GCC 14.2).
The source archive contains both test suites. Synthetic inputs exercise
stability and behavior; they are not comparisons to real SRV tone recordings.

## Original tests
- FIR impulse peak at 16 samples; impulse sum 1.
- 320 original preset/rate/channel tests across 44.1, 48, 88.2, 96, 192 kHz.
- Buffer-size invariance, silence, malformed input, extreme automation,
  and feedback decay passed.
- Actual archived v0.2 Engine.h versus new v0.3 Engine.h: 32 factory
  presets × 3 sample rates, 96 stereo renders of 4096 samples each;
  raw binary render files were bit-identical. The rig legacy mode adds
  16 samples of fixed delay to maintain a common 32-sample reported latency.

To reproduce the original/new direct engine comparison:
```sh
g++ -std=c++17 -O2 -I/path/to/v02/DSP Tests/legacy_render.cpp -o legacy02
g++ -std=c++17 -O2 -I DSP Tests/legacy_render.cpp -o legacy03
./legacy02 > legacy02.raw
./legacy03 > legacy03.raw
cmp legacy02.raw legacy03.raw
```

## New rig tests (optimized build)
```
Unique automatable IDs: 345
Legacy routing equivalence: passed (16 extra fixed samples)
Parallel sum, mute, solo, polarity, pan, alignment, silence: passed
Shared pedalboard changes pre-split signal: passed
Rotary crossover conservation, directional stereo, 40/340 RPM, motor ramps: passed
Rig sweep: 120 cases; peak 0.419563; six active lanes and variable host blocks passed
Six-lane extreme automation and malformed input: passed
All multi-amp DSP checks passed.
```

## Windows acceptance checklist — not yet executed in this workspace
- [ ] Build x64 Release using the same pinned JUCE dependency as v0.2.
- [ ] Confirm successful VST3 scan, open editor, verify UI at normal/high DPI.
- [ ] Load old .srvtone and old REAPER project in new plugin; verify legacy
  parameters reproduce the saved sound. Schema migration is implemented but
  requires actual JUCE/host validation.
- [ ] Load each new multi-amp preset and listen to each lane solo.
- [ ] Power A–F, switch between pages and verify edits do not affect other lanes.
- [ ] Test all motor speeds/ramping, routing choices, mic controls and mono.
- [ ] Save and reopen multi-amp .srvtone and REAPER project.
- [ ] Automate continuous controls; evaluate preset/model/on-off transients.
- [ ] Test six lanes at 44.1/48/96 kHz and multiple ASIO buffer sizes;
  profile CPU and audio dropouts. Test on your actual PC.
- [ ] Perform clean DI level-matched listening and circuit/cabinet calibration.

Windows compiler, CMake and JUCE dependencies are unavailable here, so the
native JUCE wrapper and UI are uncompiled/uninspected in a DAW. The DSP source
can be independently verified with:
```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic Tests/test_engine.cpp -o srv_engine_tests
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic Tests/test_rig.cpp -o srv_rig_tests
./srv_engine_tests
./srv_rig_tests
```

## Sanitizers
The new rig suite also passed with AddressSanitizer and UndefinedBehaviorSanitizer:
```sh
g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer Tests/test_rig.cpp -o rig_san
ASAN_OPTIONS=detect_leaks=0 ./rig_san
```
No address or undefined-behavior errors were reported. Leak checking was
disabled because LeakSanitizer was unsupported in the prior workspace test.
