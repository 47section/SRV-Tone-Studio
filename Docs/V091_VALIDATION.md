# v0.9.1 verification and calibration report

## Scope and compatibility

This release retains the v0.9.0 four-tone-lane layout, NAM/IR support,
signal chains, cabinet and mic controls, aux reverb, preset and stem routing.
702 parameter IDs and schema 10 are unchanged. The four Tone Lane stereo
stem buses plus Main stereo, 4x nonlinear oversampling and 32-sample full
rig delay remain as before. Two reference presets have stable IDs 76 and 77;
the initial 75 factory positions and stable IDs have not changed.

## Four-lane processing optimization

- Ring wrap now uses bounded index arithmetic rather than two dynamic modulo
  operations. The ring layout, delay clamp and interpolation remain identical.
- Mirrored histories in the 65-tap 4x oversampler avoid inner-loop wrap checks.
  The interpolation and decimation taps and floating-point accumulation order
  are identical to v0.9.0. Memory increase is small (82 floats per oversampler).
- Skip parameter update loop for strictly settled parameter blocks; moving
  parameters retain per-sample smoothing. No automation quantization or
  reduced-rate nonlinear computations.
- Skip unneeded sinusoidal wet-only work when inactive or replaced by physical
  rotary. Keep legacy and physical rotary histories, effects delay lines and
  phases warm. No change to effect tails, oversampling ratio, latency, or the
  NAM model algorithms.
- Both existing and new DSP tests keep assertions enabled in CMake Release.

Measured on the same Linux environment with g++ -std=c++17 -O2, 48 kHz,
256 samples/block, 100 warm-up blocks then 750 blocks (4 seconds of audio).
These are offline process CPU time percentages (one-thread real-time
equivalent) and wall p95, not REAPER RT CPU or a Windows guarantee.

| Four-lane workload | Old CPU % | New CPU % | Relative CPU reduction | Old p95 ms | New p95 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| AB763, mono core | 26.49 | 20.71 | 21.8% | 2.679 | 1.251 |
| Refined AB763, TS, both aux, pickup, mono core | 53.46 | 43.98 | 17.7% | 4.640 | 2.669 |
| Original #002, mono core | 27.26 | 23.66 | 13.2% | 2.322 | 1.306 |
| Refined AB763, TS, both aux, pickup, stereo core | 92.59 | 78.38 | 15.3% | 7.440 | 4.237 |

Real-time budget 5.333 ms/block. Wall times include host scheduling jitter.
The heaviest stereo run still recorded 16/750 blocks above budget; the old
run recorded 168. This is a single before/after measurement, not a promise
of glitch-free audio. Raw measurements in V091_PERFORMANCE.txt. The four
benchmark checksums matched to printed precision. Prefer Mono DI for a mono
guitar recording (stereo cabinet/effects remain possible), start at 48 kHz
and 256 samples and move to 512 for complex stereo chains if necessary.

## Regression

The first 75 factory presets were rendered against the v0.9.0 source using
the same 48 kHz stereo 4096-sample diagnostic and compiler. All 2,457,600
bytes were identical (SHA-256
b0cf8b5ab77cfae8e6582c8d9f9794d26e870df82ace5ad529e1dcf90a7e4ae5).
Both new programs rendered and were checked against the direct native
Engine with the calibrated settings and gain trim. A separate 128-block
automation test across Legacy, Multi mono-core and Multi stereo-core
configurations (786,432 bytes) also matched exactly, including changes
to amp drive/treble, tremolo, rotary, reverb, mute and pan. SHA-256:
4c1a35cb516f5a19a5c4d03ec88c53fb0e7a6541ca694c8de6f3fa4854d09e60.
These are controlled regression conditions, not an exhaustive comparison
of every possible user configuration.

## Calibration/measurement

Measured references bank: 4x10 and cab bypass. Both use existing native
AB763 Refined and no external capture. Two hypotheses fitted separately
with 30 independent synthetic excitation windows. Each used 10 for
training, 10 for validation, 10 for final test. Baseline and final candidate
were level matched using training data only. No measured physical amplifier
or commercial recording, and no historical song claims.

| Hypothesis | Baseline validation | Selected validation | Baseline final test | Selected final test |
| --- | ---: | ---: | ---: | ---: |
| 4x10 native | 10.010 dB | 8.952 dB | 7.031 dB | 6.454 dB |
| Cabinet bypass | 10.181 dB | 9.427 dB | 7.402 dB | 7.010 dB |

The residual errors are nontrivial; a better diagnostic score is not proof
of exact tone. The NAM's metadata and filename conflict about cabinet
inclusion. The two reports do not resolve that ambiguity. Neither preset
is automatically chosen as a replacement for a historical song. See
V091_NAM_CALIBRATION.txt and the Calibration directory for the reproducible
workflow. User-supplied NAM/IR/reference samples are not bundled.

## Circuit change

SSS #002 refined restores the missing 820k high-filter mixer resistor from
the prior project design, default Original preserves prior processing.
Independent complex nodal comparison exercised 392 configurations across
four sample rates, each at two frequencies: maximum complex response error
9.78e-10. This checks the implemented network against its analytic
representation, not against a physical reference amplifier. AB763 and TS
refinements from v0.9.0 are preserved; no further device/circuit-exactness
claim. See SSS002_CIRCUIT.md.

## Build boundary

Independent C++ tests are compiled with assertions on. No Windows compiler,
JUCE dependency tree, VST3 validator or REAPER host is available here.
Visual Studio 2022 / CMake build and DAW scan, UI fit at different DPI,
real-time ASIO performance and listening must be tested locally. Preserve
a working v0.9.0 backup. The package is source, not a prebuilt Windows binary.

## External model compatibility

Both supplied WaveNet submodels and the 24,000-tap user IR were tested in memory
against independently calculated numeric reference data. Max errors: 2.09e-7
(efficient NAM), 2.98e-7 (full NAM), 1.49e-8 (IR impulse); 96 kHz resampling
passed. The fixture and assets were not included. This validates the supported
loader/DSP path, not the quality or historical provenance of the capture.

All ten standalone DSP test suites completed with assertions active under g++
-O2. See V091_DSP_TEST_LOG.txt for outputs.
