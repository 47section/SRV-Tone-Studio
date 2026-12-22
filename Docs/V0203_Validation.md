# v0.20.3 rotary artwork validation
Historical release. v0.20.4 replaces the 3D reconstruction with the original Gemini artwork; the previous source ZIP retains the 3D assets and generation scripts.

## Scope
This release replaces only the Dual Rotor view animation. All DSP and processor
source files were compared byte-for-byte with v0.20.2 and were identical.
The original 132 factory programs, parameter IDs, state schema and previous
NAM EQ behavior are unchanged. Both Windows targets remain available.

## Source and artwork
- Provided GIF: GIF89a, 360 x 640, 30 distinct frames, 10 fps, 3 seconds.
  It depicts partial and irregular rotor movements, not a clean full turn.
- The stationary cabinet, speaker, and photographed wood come from the
  supplied reference. The missing rotor orientations are illustrative
  3D reconstructions, with independent horn and drum motion.
- 72 horn and 72 drum poses, 5 degrees per pose. Every atlas cell was
  compared to its rendered source: alpha and all visible RGB values match.
  Both sequences have 72 distinct rendered poses. Comparing mean absolute
  premultiplied RGB differences (0-255 units) for adjacent poses, including
  wrap, found horn seam 2.848 / median 3.331, drum seam 16.510 / median
  16.713. Neither seam is an anomalous jump relative to ordinary phase steps.
  These are image metrics, not a claim of perfect motion on every monitor.
- The 540 x 786 cabinet canvas is upscaled source art; this increases the
  display asset dimensions, not the real optical resolution of the original.
- Dynamic images are decoded on first dual-rotor display, not startup.
  Previous atlases and still images remain available as fallback.
  The original single-rotor art is unchanged.

## Portable tests
- All 30 portable C++ test and migration-audit executables passed with GCC, C++17 and assertions enabled.
- test_v0203 passed: all 144 frame slots and phase wrap; atlas geometry;
  classic and portrait aspect-fit and MIC-coordinate round trips; independent
  motor phase motion and bypass hold at 44.1, 48, 96 and 192 kHz, including
  acceleration and stop.
- Factory render: 132 programs with 4096 stereo samples each, 4,325,376 bytes;
  SHA-256 e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e,
  identical to the v0.20.2 baseline.
- UI source audit and native source audit passed, including asset embedding,
  routing, parameter wiring, visual lookup, lazy decode, and timing wiring.
- The separately supplied eight-second MP4 is an offline visualization of
  phase indices from the actual portable motor DSP (Slow -> Fast -> Stop);
  it is not a Windows plugin screenshot or audio demo, and is silent.

## Windows acceptance
JUCE/MSVC and an actual Windows audio host were not available here. The
source ZIP is not a compiled VST3 or executable. On Windows, build the
native or plugin target with the included scripts. Verify slow/fast/stop,
bypass/standby, independent Signal Chain selection, model changes, guides
and mic dragging, full-rig NAM bypass, and standalone/DAW audio monitoring.
60 Hz is the rotary page's target UI timer rate; actual redraw depends on
the Windows/JUCE message thread, screen refresh and audio block delivery.
