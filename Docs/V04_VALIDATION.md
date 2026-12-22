# v0.4.0 validation

Compiled with g++ C++17 -O3 on Linux x86_64, using the self-contained DSP
headers without JUCE. All three DSP executables passed.

| Test | Observed result |
|---|---|
| Original single-engine sweep | 320 cases, peak 0.928605 |
| Original multi-amp sweep | 120 cases, peak 0.419563 |
| Legacy time alignment, mute/solo/polarity/pan | Passed |
| Original rotary crossover, motor ramps and stereo motion | Passed |
| Old extreme automation, malformed input, feedback decay and block invariance | Passed |
| New unique automatable IDs | 614 |
| New circuit presets at 44.1/48/96/192 kHz mono/stereo | 48 cases, finite, peak 0.565608 |
| Passive tone-network control response and tube DC bias | Passed; no independent SPICE/hardware equivalence claim |
| Diode KCL solver residual sweep | Max 9.76482e-12 A |
| Two overdrive variants, individual on/off and stack/order | Passed |
| External amp/cab test backend | Invocation and bypass for integrated cabinet passed |

## Cross-version compatibility
Rendered the 44 v0.3 factory programs from both the unmodified v0.3 and
v0.4 DSP with identical synthetic input, compiler flags, 4096 stereo
samples at each of 44.1, 48 and 96 kHz. All 132 renders were bit-identical.
Both aggregate SHA256:
c024be1c563b60ad8ccc683832c26e5cd0a913f0442dabb00ea66d5bbd0a9a59

This is a regression test of old DSP audio, not a migration test with an
actual JUCE/REAPER state file. It also does not validate hardware fidelity.

## Performance preview
One second stereo at 48 kHz, Release-style -O3 g++, synthetic two-tone
DI in a single large block: sample run took 0.38–0.83 seconds per second
of audio for six new factory presets, depending on active paths. These
are approximate machine-specific offline measurements, not DAW buffer
deadline guarantees. Highest-cost four-combo preset approached real-time;
six heavy circuit paths, high sample rates and small buffers may exceed
the user's machine budget. Start with one or two circuits at 48 kHz,
256 samples; disable unneeded lanes and compare CPU usage.

## Reproduce DSP tests
```sh
g++ -std=c++17 -O3 Tests/test_engine.cpp -o test_engine && ./test_engine
g++ -std=c++17 -O3 Tests/test_rig.cpp -o test_rig && ./test_rig
g++ -std=c++17 -O3 Tests/test_circuits.cpp -o test_circuits && ./test_circuits
```
The Windows build script includes all three tests through CTest.
To reproduce the differential render, use Tests/rig_render.cpp compiled
separately against v0.3 and v0.4's DSP headers and compare the raw stdout
binary streams.

## Pending acceptance on Windows
- Build the JUCE VST3 target using the same x64 workflow as v0.3.
- REAPER scan/open, editor layout at minimum/default/max size; high-DPI
  appearance, every pedal switch, all automation attachments and lane tabs.
- Recall previous DAW projects and import actual schema-2/3 user presets.
- Save, import, recall and update new user presets; persist favorites.
- Compare live DI monitoring and CPU at real ASIO buffer sizes.
- Audition original and new circuit presets, level-matched; calibrate
  actual instrument/audio interface voltage. Compare real amp/pedal and
  rotary hardware when available.

Windows compilation, UI rendering, host behavior, real guitar sound, and
component/hardware equivalence are not verified in this Linux environment.
