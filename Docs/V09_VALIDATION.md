# v0.9.0 validation and technical notes

## Actual signal path
DI -> optional modeled pickup loading -> optional Global Pedals -> four
Tone Lanes (lane pedals -> amp/NAM -> Vibratone/cab/IR -> effects -> lane
alignment/polarity/fader/mute/solo/pan) -> main mix plus sends A/B.
The two wet shared reverb returns sum to main before master headroom/limiting.
Each stem is the original post-lane signal, without shared aux returns.
For Own stem only and an active aux output, that lane is excluded from the main
mix and shared sends; if host stem bus not available, fallback to main and
shared sends. Aux returns are not extra VST3 bus outputs. Tails fade on rack
power-off; bypassed racks are removed from the signal path without deleting
their settings. Aux algorithms are existing spatial reverb approximations.

## Component-aware refinements
AB763 input network uses the existing high/low switch and nominal 68 kΩ
resistors; a 34 kΩ high-input effective grid stopper and 68 kΩ low setting
drive an assumed 100 pF effective Miller capacitance. Next-grid AC coupling,
a conduction charge/recovery approximation and separate screen droop extend
the former model. This is reduced order: exact Miller capacitance depends on
tube gain and wiring, and the screen/recovery network uses engineering
approximations rather than a full nonlinear circuit solution. Applies to the
three native AB763-circuit amp types; not NAM or SSS #002.
 
TS refinement includes a 4558-family nominal 3 MHz gain-bandwidth and 1 V/us
slew rate, with effective closed-loop noise gain from the existing feedback
network, bounded output swing, and cached coefficient. The clipping diode
KCL solver and original component values remain. It is a behavioral model;
a full op amp macromodel, complete tube circuits, and measured pot/loading
behavior remain future work.

Sources for the component starting points:
- NJM4558 product specification, Nisshinbo: https://www.nisshinbo-microdevices.co.jp/en/products/operational-amplifier/spec/?product=njm4558
- Original Fender Vibroverb AB763 schematic, archived at https://el34world.com/charts/Schematics/Files/Fender/Fender_vibroverb_ab763.pdf
- Original Fender Twin Reverb AB763 schematic, archived at https://el34world.com/charts/Schematics/Files/Fender/Fender_twin_reverb_ab763.pdf
- Existing project circuit research: Docs/CIRCUITS_V04.md and Docs/SSS002_CIRCUIT.md.

## Automated validation (Linux x86-64, g++ C++17 -O2)
Nine DSP tests passed. Existing tests: engine, rig, circuits, v05, v06,
v061, v07, v08. New v09 tests:
- 702 unique parameter IDs (46 appended after 656; original layout retained).
- Deterministic drag/drop insertion across the order list.
- Pickup RLC frequency response vs analytic bilinear response at four
  sample rates/four frequencies, Auto first-device and parallel loading.
- Both internal stereo aux buses, zero-send equivalence, on/off, main mix,
  independent wet returns, mute/stem-only exclusion and unchanged stems.
- Block-size-invariant new features in a synthetic trial (127/256 blocks at
  44.1, 48, 96 and 192 kHz).
- Refined AB763 response differs, three refined TS variants finite and distinct
  vs original, and legacy global rack bypass equivalent to disabled stage.
- Baseline audio: v0.8.0 vs v0.9.0, 75 presets, stereo 4096 samples at 48 kHz,
  2,457,600 bytes identical. Default settings are unchanged.
- Four refined AB763 amps with TS9 refinement, both shared stereo aux returns,
  mono DI and pickup loading: processed two seconds at 48 kHz / 256 samples
  in 0.95 and 0.94 seconds in two Linux runs. Worst blocks reached 20.49 and
  33.24 ms vs 5.33 ms available. Average CPU headroom therefore does not
  demonstrate real-time dropout-free operation. Test the actual Windows ASIO
  machine; use higher buffer, mono DI, and disable unused branches/effects
  if needed.
- The measured Super Reverb capture comparison is in V09_NAM_CALIBRATION.txt;
  the held-out error improvement was modest. No preset was silently changed.

## Required target-PC checks
The Windows/JUCE toolchain is not installed here, so GUI compilation and
runtime layout/interaction were not tested. The ZIP contains the full source,
not a precompiled binary. In REAPER, test mouse drag/drop on titles and cancel
by releasing outside cards; verify single drag changes order, buttons and
automation, aux power/off, sends, stems and saved projects. Check every view
at 1200x950, 1280x960 and high DPI (especially mixer sends and dense racks).
Test four lanes including NAM/long IR, with aux and refined circuits, at
your actual interface rate and block size; CPU load cannot be inferred from
portable tests. Check no digital breakup. Topology changes are not guaranteed
click-free; use stopped playback for reordering and heavy model changes.
