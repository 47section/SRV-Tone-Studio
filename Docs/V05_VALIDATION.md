# v0.5.0 — validation and performance

## Portable audio tests (passed)
Compiled with Linux x86-64 g++ C++17 -O3 (v0.5 supplemental tests -O2 on final rerun). No Windows MSVC, JUCE checkout or REAPER available here. The Windows batch build and editor require user verification.

| Suite | Result |
|---|---|
| test_engine | 320 preset sweeps, RMS 0.0427755–0.37837, max peak 0.928605; FIR latency, block invariance, silence, extreme settings, feedback tails passed |
| test_rig | 120 cases; six-lane mixer, mute, solo, polarity, pan, align, shared board, rotor conservation, direction, motor rate and ramps passed |
| test_circuits | 729 unique parameter IDs; diode KCL max residual 9.76482e-12 A; tone/bias, switching, stacking, 48 circuit preset rate/channel cases and external amp/cab routing passed |
| test_v05 | Analytic LSTM / classic WaveNet test vectors; IR FFT vs direct 1003-tap convolution max error 1.63913e-7; stereo IR and resampling; TS10/Twin distinction; Mono DI equivalence; six-lane protected peak 0.9; seven new reverb algorithms and effect-switch bypass; all 26 new song programs rendered |
| Cross-version regression | 132 original non-circuit preset stereo renders (44 x 3 rates at 44.1/48/96kHz, 4096 frames each) vs v0.4.1: bit-for-bit identical under same compiler flags and default new settings. Six circuit program configurations preserved but triode solver optimized, so not promised bit-identical. |

## Breakup analysis
Two independently plausible causes: realtime deadline miss (CPU overload) and multi-lane output saturation. A benchmark reproduces both on the Linux execution environment. This is NOT a measured report from the user's PC. No claim that the user's exact cause is known.

Bench: each active lane copied from v0.4.1 program 44, circuit engine on, drive 7, fader -6 dB, duplicated mono input across 2 channels; 128-sample blocks, roughly 1 second processed, g++ -O3. Mean elapsed time as % of real-time block duration. Scheduling jitter produced occasional much longer blocks; no hard realtime guarantee. Older and new runs occurred separately, so numbers are indicative.

| Rate | Lanes | v0.4.1 stereo | v0.5 optimized stereo, manual | v0.5 Mono DI + Auto protect |
|---|---:|---:|---:|---:|
| 48 kHz | 1 | 31.3% | 23.2% | 9.8% |
| 48 kHz | 3 | 102.6% | 57.3% | 27.2% |
| 48 kHz | 6 | 199.2% | 148.0% | 47.0% |
| 96 kHz | 1 | 56.4% | 37.7% | 17.5% |
| 96 kHz | 3 | 192.0% | 107.1% | 54.4% |
| 96 kHz | 6 | 382.3% | 216.6% | 107.2% |

Manual mixer on old/new runs with 3+ lanes hit 0.999 soft limiter; new protection capped observed peak at 0.9 (~-0.92 dBFS). Separate six-lane extreme input/fader test measured pre-protection peak 29.58, protected peak 0.9 and 71.5% average budget (different workload, compiler/runtime). Protection is a conservative summed-lane gain trim plus fast peak guard, not a mastering limiter and not a cure for clipped DI. At 96 kHz, six lanes remained over budget in the benchmark.

## CPU changes
- Reduced six-node tone-stack matrix to a 4-variable state calculation with cached coefficients (same linear equations).
- Prewarm shared dense monotonic inverse table for 100k-loaded triode law; linear interpolation with bounded Newton fallback. Approximation of the *same reduced-order model* rather than full tube solver; table error is not a measured hardware fidelity claim.
- Cache gain/stable parameters; skip bypassed pedal computation and inaudible lanes after fader fade.
- Optional Mono DI calculates expensive nonlinearity once per lane using left input, retains independent stereo cab and downstream effects. True stereo mode remains available. Switch mode when playback stopped to prevent transient state changes. 4x circuit oversampling remains.
- Optional Auto protect reduces gain to preserve headroom as summed lanes build up. Old presets default off. New researched presets default on.
- Peak DSP budget, pre-protection peak, late block count and host rate/buffer are displayed. DSP% is plugin callback elapsed time vs. block budget, not REAPER system usage.

## Windows acceptance (not yet performed)
- [ ] Build x64 Release and run CTest; verify VST3 module exists; no C2666 graphic ambiguity.
- [ ] REAPER recognizes same plugin identity and v0.5 header. Existing presets/project states schema 2–4 restore. Factory index and automation ID mapping stay stable.
- [ ] Audition old presets, new Twin/TS10, 26 new researched tones and all effects switches. UI layout at min/max sizing, 100/125/150% DPI.
- [ ] At 48kHz, start 256/512 samples. Test 1/2/3/4/6 circuit lanes with manual stereo vs Mono DI + Auto protect. Track DSP budget/late blocks, output peak and REAPER performance meter. Test 96kHz separately; reduce lanes if needed.
- [ ] Reverb mix/decay, pre-delay/size/damping/cuts in seven new modes. Check on/off LED and knobs retain settings.
- [ ] Load included diagnostic WaveNet/LSTM and stereo IR from PC at 48kHz. Test a real classic capture and measured IR, Amp only / Full rig, bypass and unload, missing file, sample-rate mismatch and project save/reopen.
- [ ] Evaluate Cold Shot, Couldn't Stand the Weather, Tin Pan Alley against lawful reference recordings and matched DI. No rotary hardware or record-level match validation yet.
- [ ] Compare physical hardware or authorized NAM captures at calibrated DI levels before declaring exact device fidelity.

## Follow-up engineering
Prioritize Dumbleland/Steel String Singer, Bassman 5F6-A, Marshall Major; add more complete triode/transistor/transformer/power supply and speaker-load models, measured cabinet/rotary IRs, and Dimension D-style stereo studio modulation. Extend NAM compatibility using official runtime or establish reference parity with a corpus of captures. Add capture rate conversion and loading crossfades asynchronously. Test measured and target hardware and establish preset level matching.
