# v0.20.4 — original Gemini visual restoration

## Implementation
The user requested that the original Gemini artwork take priority over the
v0.20.3 3D reconstruction. The GIF is 360 x 640, 30 frames at 100 ms each.
Two disjoint sets of 30 original cropped frames replace the reconstructed
horn/drum with the actual GIF pixels. Frame zero keeps the original stationary
cabinet and speaker. The background is removed using alpha. Feathered strip
margins allow the independently animated crop regions to blend into the base.

The original GIF is not a complete cyclic 360-degree recording. The source
frame sequence is traversed 0 through 29, then 28 through 1. This prevents a
29-to-0 discontinuity at wrap, but it is illustrative back-and-forth photo
motion rather than mechanically accurate full turns, and abrupt changes
within the supplied video remain. No synthesized intermediate images.

## Verified
- All 31 portable C++ tests and migration-audit executables passed (GCC, C++17, assertions enabled).
- Original cabinet and every visible RGB pixel of all 60 atlas cells match
  the decoded GIF source exactly. All 30 crops per assembly are distinct.
- Phase index and wrap visit all source tiles, without any non-adjacent
  transition at the loop boundary. Horn and drum lookup remain independent.
  New focused C++ test passed at 44.1, 48, 96, 192 kHz, including slow,
  fast, acceleration, stop, bypass and MIC geometry.
- UI and native source audits passed, including embedded photo assets,
  phase wiring, no reconstructed atlas in the binary resource manifest,
  lazy loading and existing 60 Hz view timer.
- All DSP and PluginProcessor source files match v0.20.3 byte-for-byte.
- Factory render: 132 factory programs, 4,325,376 bytes, SHA-256
  e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e.
- Separate 8-second MP4 preview is a silent offline visualization driven
  by the real portable rotary motor phase sequence (not a live JUCE capture).

## Windows acceptance
The portable environment does not provide the Windows JUCE/MSVC toolchain.
This is a source package, not a tested Windows binary. Run the existing
build scripts on Windows and verify original Gemini view under Vibratone,
Dual Rotor, including slow/fast/stop, bypass, mic dragging and model switching.
Both VST3 and standalone retain original preset/automation IDs and routing.
