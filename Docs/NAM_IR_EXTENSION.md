# Future NAM and user IR support

v0.4.0 has a tested DSP insertion interface, **not functional NAM/IR loading**.

The optional `ExternalLane` entry in RigEngine.process accepts a prepared
ExternalAmp and/or ExternalCabinet backend per lane. The audio path remains
pedals (4x) -> base-rate capture -> native rotary split -> external cabinet
or native cabinet -> lane ambience -> mixer. A capture declaring
includesCabinet() skips native/IR cabinet filtering and rotary simulation,
avoiding accidental double filtering. Cabinet-only use replaces the
native cabinet response while retaining the native amp. Legacy mode is unchanged.
Mocks verify invocation and double-cabinet avoidance.

This seam currently expects zero extra latency. Backend ownership, sample
rate conversion, actual model loading, IR resampling and convolution must
be implemented before enabling file selectors. No backend is bundled.
The future loader should:
- integrate a license-compatible NAM runtime, accept supported .nam files,
  validate metadata and model sample rate, and prepare outside the audio thread;
- accept mono/stereo WAV IRs; validate size/rate/channel limits, resample,
  offer trimming/normalization, and prepare partitioned convolution off-thread;
- publish immutable prepared backends with safe lifetimes and crossfades;
- account for any additional algorithmic latency, align all active lanes,
  report PDC to the host and test capture/cabinet phase alignment;
- store references, fingerprints, model/cab inclusion flags and settings in
  preset/session state, with clear missing-asset recovery; no silent fallback;
- offer inspectable capture vs circuit selection and load-state status.

Current workaround: use Cabinet Off and an external DAW IR loader (e.g.
REAPER convolution) after the plugin. For separate per-lane external IRs,
use separate DAW tracks/instances. Do not combine a full-rig capture and a
second cabinet response unless intentionally desired.
