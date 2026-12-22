# Blues Tone Studio v0.19.0 validation

## Compatibility

Baseline: v0.18.1. Same plugin identity (SRVT/SRV1), state schema 16,
132 host program positions and stable preset IDs, same parameter IDs,
numeric values and order, same state reader and fixed latency. All 73
primary presets use the modern engine; 59 archives remain selectable.
32 archived programs retain the original engine. No original program is
deleted. Original projects/imports keep the saved engine and pedalboards.
Bus display names are now Signal Chain A-D, but their order and channel
counts are unchanged. Hosts that bind routing by name should be checked.

The engine selector is removed from the editor, but the rigMode parameter
remains available to the host so previous state and automation still work.
An original session indicator is read-only. B-D cannot automatically
convert it; select a modern factory preset to use the modern engine.
Original-era amp/cab choices remain available; modern-only loads are
disabled in the original engine to avoid an implicit mode change.

## Verified factory board migration

Tests/audit_pedal_migration_v019.cpp constructs a candidate from the old
fixed-pedal settings and compares both output channels byte-for-byte.
Rates: 44.1, 48, 96, 192 kHz; host blocks 127 and 512 samples;
five stimuli: silence, impulse, low-level decaying two-tone, normal-level
decaying two-tone, and strong-level decaying two-tone. For each candidate,
test in rig context and with the relevant signal chain isolated. Stop on
the first mismatch; only passing candidates need all cases.

28 candidates across 13 primary factory presets:
- PASS: factory slot 75 (Super Reverb - Reference (4x10), A) and 76
  (Super Reverb - Reference (cab bypass), A). Only these two factory
  boards are migrated.
- RETAIN: 25 other signal-chain boards and one global pedal configuration.
  Differences are not assumed acceptable simply because gain is similar.
  The original fixed board remains accessible, and the modern engine
  can run it. The migration audit CSV lists every candidate.
- Navigation and state restore do not auto-convert original boards.
  Intentional manual board selection is still possible; conversion is
  approximate for unverified cases and the UI warns that tone may change.

## Portable validation completed

All 24 independent C++ test executables (23 prior and new test_v019)
compiled with GNU C++17 and exited 0. The separate candidate audit compiled
and exited 0 and matched its pre-migration audit result. All 132 factory
presets render bit-for-bit identically to v0.18.1 under the 48 kHz
4096-frame stereo regression stimulus. Total 1,081,344 float samples.
SHA-256 of each raw render:
e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e

The static UI audit passed, including printable ASCII text, original
parameter and storage wiring, photo embedding, routing and all prior
view checks. The amp layout suite verified 19,188 geometry cases;
the v0.19 suite checks equal head footprint across all 18 model IDs,
stand-base hit resolution, depth clamp/axis isolation and pedal shelf fit.
No numerical audio algorithm changed. The new controls use the existing
cabinet distance automation parameter; no new parameter is required.

## Graphics

The user's five supplied images are embedded as lossless PNG conversions.
The pedalboard is cropped to the rail frame, scaled to the pedal workspace
and the opening is darkened to integrate into the studio. The six amp
models named in the release notes use the four supplied updated head
photos. Photo bands are normalized to one head footprint, not a scale
model of physical amp dimensions; live faceplate controls replace the
photographed static controls. The lower speaker grille is omitted.
Existing summary panels are retained. All other cabinets and effects use
their previous assets and DSP.

## Windows acceptance (not completed here)

This source package is not a compiled Windows binary. This environment
does not have MSVC, CMake or JUCE installed. Native GUI rendering, host
automation restoration, Windows build, and actual listening remain to
be verified. Use a fresh extraction and run build-windows-x64.bat.
Back up older DAW sessions and existing plugin bundle before replacing it.

1. In REAPER, load a saved v0.18.1 modern project and a saved original
   archive project; confirm their sound, program selection, parameters and
   automation. Original sessions should remain A-only without conversion.
   Selecting a primary modern preset should restore access to all four.
2. Confirm all four stereo output names and pins in the DAW.
3. Open Signal Chain Pedals at min/max editor size with zero, one, six,
   12 and 26 devices. Check paging, full photo clarity, drag ordering,
   duplicate TS808, standby and removal. Global rack is unchanged.
4. Studio: select Cab A and B independently, choose each mic type, drag
   each colored base vertically; the corresponding distance in cm should
   change and the X/Y values must remain fixed. The body handle moves
   X/Y; wheel or Shift-drag still adjusts depth. Test guides off, IR,
   bypass, full-rig NAM and single-cabinet mode, and reload saved state.
5. Switch through all 18 head models at each display scale. Head
   footprint should not jump, the new photos should replace the prior
   Dumble/Vox/Music Man/Showman art, and all visible knobs, switches and
   power lamp must respond to the correct chain. Check appearance at
   100%, 125% and 150% Windows display scaling.
6. Verify the two reference factory slots and the 11 retained primary
   configurations by ear. Compare recordings using the same DI. Do not
   delete archived original presets or rewrite user saved states until
   listening and DAW project restoration are confirmed.
