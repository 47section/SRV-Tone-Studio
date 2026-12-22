# v0.6.0 validation
## Completed independent portable C++ tests
Compiled and run with g++ C++17, optimization enabled, assertions active. Prior engine, multi-amp, circuit and v05 suites passed; new v06 suite passed.
- Legacy engine 320 preset/sample-rate cases, fixed latency, variable block sizes, extreme inputs.
- 110 multi-amp rig/sample-rate cases; four-lane parallel summation, routing, solo/mute/polarity/pan/alignment and rotor ramp tests.
- 557 parameter IDs unique; 75 factory presets, including all 26 researched song variants. 48 circuit sample-rate/channel cases and nonlinear component tests.
- Four circuit lanes with Mono DI/Auto protect: protected peak 0.9; average callback budget approximately 46% on this environment (not a Windows performance guarantee).
- New v06: main+stem matches main-only; auxiliary-only leaves main silent; disabled aux falls back to main; muted and dormant lanes output zero. Dual stereo cabinets independently affect right channel; second microphone blend changes only its cabinet; distinct IR objects called for each channel.
- User-supplied 0.7.0 SlimmableContainer: independent NumPy batch causal convolution reference vs model C++ sample-by-sample output. Efficient 3-channel, 1,871 weights: max error 2.08616e-7; full 8-channel, 12,146 weights: max error 2.98023e-7. Reference uses the actual private file weights, not generic test capture. Not official NAM Core bit-for-bit parity certification, and JUCE JSON loading remains to be exercised on Windows.
- User-supplied PCM24 48 kHz mono IR, 24,000 taps: impulse max error 1.49012e-8; 96 kHz resampling yields 48,000 taps. Python directly decoded PCM for the numeric test; Windows JUCE file decoder remains to be exercised.
- The actual private files are not redistributed. To reproduce optionally install Python/NumPy, run `python Tests/validate_supplied.py "<file.nam>" "<file.wav>" private-fixture.txt`, then `srv_v06_tests private-fixture.txt`. The fixture contains model weights and IR samples: keep it private. Normal build runs synthetic regression tests without user assets.

## Target acceptance (not executed here)
- Visual Studio Windows x64 compile, VST3 scan, all pages at minimum and maximum sizes, menus and mouse drag.
- Actual per-lane local .nam/.wav file picker, quality selection, IR A/B selections, Full rig/Amp only behavior, preset save/reload and missing-file fallback.
- DAW 10-channel bus negotiation; verify each stem with real record-output or export and no unwanted double monitoring; host-disabled fallback.
- Confirm old session state and automation IDs after lane removal. Keep v0.5 backup.
- Compare CPU on 1, 2, 3, 4 lanes at 48/96 kHz and various ASIO buffers, including full NAM and long IRs; test any pops when changing file/cabinet.
- Listening tests and measurement against original recordings/hardware have not been performed. Native amps, mics and rotary are model approximations.
