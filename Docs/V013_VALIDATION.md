# SRV Tone Studio v0.13.0 - Studio Room

## Release scope

This is the native JUCE integration of the approved studio-room prototype.
Eight PNG assets are byte-for-byte identical to the approved asset pack.
The background, cabinet, dynamic/ribbon microphone and tripod are raster
layers; shaft, boom, joints, shadows and positioning guides are drawn by JUCE.
The prototype's calibrated coordinates are ported into StudioRoomLayout.h.
The renderer caches the static background/cabinet composition and draws mic
overlays from current APVTS parameter values. No display work runs in the
audio callback. The browser prototype is not required by the installed VST.

## Layout and interaction

Cabinet / Mic has two views: Studio (default) and Precision (the existing
two-cabinet v0.12.0 layout). Studio displays one large scene at a time to
preserve legibility, with a cabinet A/B selector and separate settings panel
for the two mics. The active room cabinet is an editor-only selection per lane.
Both cabinet selections and both mic rows remain accessible via Precision.
In single cabinet mode, the Studio B selector is disabled, the room returns
to A, and the Precision B picture is empty. B's actual parameter values and
loaded IR are not deleted.

- Select a microphone by clicking its body, capsule/marker or Mic 1/2 button.
- Drag X/Y relative to the original position (no pointer-down jump);
  Shift-drag vertically changes the capsule-to-grille distance. Shift is
  sampled when the drag starts, so the host receives a consistent gesture.
- Wheel over a microphone moves distance in 2 cm increments; a single
  begin/end gesture wraps each wheel event. Numeric distance remains adjustable
  in 0.5 cm increments and ranges from 2 to 100 cm.
- X uses the pre-existing offset magnitude and left/right choice, Y the signed
  offset, and Z the same distance APVTS ID. All drag operations are clamped and
  snapped to the original parameter steps. Gestures end on release, page/lane/
  view/cabinet change, resize, program change or native editability loss.
- Coincident capsules use the selected mic as the tie-breaker. Guides are
  display-only, not an audio mute; the original mic blend governs sound.
  The two configured mic positions remain visible regardless of Mic 2 blend.
- Loaded IR, full-rig NAM and cabinet bypass show the room without misleading
  cabinet/mic sprites. Missing IR may show the native fallback cabinet while
  leaving mic adjustment locked as before. No edits to frozen captures are
  introduced. Dual processing continues to depend on the existing stereo DSP.
- Four cabinet/mic photo mappings follow the approved asset manifest. The
  unsupported 4x12 High Power, 4x12 British and Condenser types retain
  procedural equipment artwork with approximate face geometry.
- The projection is a 2.5D graphical approximation. It is not a measured cone
  position, collision model, room impulse response or physical camera model.
  Moving mic positions changes the existing native spatial filters/delay, not
  newly modeled room reflections.

## Verification

- Fifteen portable C++ suites compiled and passed, including all prior DSP
  and UI geometry suites. New suite checks 4,500 projected poses (all six
  native cabinets, two mic slots, all three mic types, five X/Y/Z positions
  each), 27,000 relative drag/clamp checks, 64 unique position parameter IDs,
  hit detection/depth ordering and 1,066 editor sizes (1200 x 950 through
  1600 x 1200). Precision retains sufficient space for the original controls.
- Static audit passes on 25 application C++ sources/headers and checks
  the new image target, room/precision navigation, parameter/gesture wiring,
  native/IR masks and guide-toggle behavior.
- DSP directory and both processor sources match v0.12.0 byte for byte.
  77 factory presets, 48 kHz, 4096 stereo samples each: 2,523,136 bytes,
  SHA-256 1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8.
  This is the exact v0.12.0 digest. Existing audio tests also verify independent
  X/Y/distance changes, lane/cabinet isolation and captured IR/full NAM lockout.
- All 8 studio PNGs are unchanged from the approved asset pack; prior Amp and
  CabMic images are unchanged. No image paths or new controls were added to
  the saved audio state. The same plugin ID, preset slots, state schema,
  parameter IDs, audio buses and latency are retained.

## Windows / REAPER acceptance checklist

The native Windows VST3 GUI and build have not been executed in this environment:
Windows/MSVC, CMake, JUCE SDK and VST3 host are unavailable. These checks must
be performed on the target PC after compiling in a fresh extracted directory
with build-windows-x64.bat and installing the entire VST3 bundle.

1. Verify v0.13.0 in the plugin header and Studio as the default Cabinet / Mic
   page. Inspect the four room cabinet images and the dynamic/ribbon sprites.
   Try the remaining native cabinets and condenser fallback.
2. Move each mic by dragging its head; verify values follow in real time and
   sound changes when the mic contributes to the native blend. Shift-drag
   through the full distance range and try wheel and numeric adjustment.
3. Place both microphones at coincident positions and use Mic 1/2 to select
   which one moves. Turn Guides off and confirm that audio is unaffected.
4. Select Dual cabinet stereo and toggle A/B in the room, choose different
   cabinets and mic configurations. Test Single/Dual and all four Tone Lanes.
   Both Studio and Precision must reflect the same stored positions.
5. Save a custom preset and reopen a DAW project. Test host automation and
   paired gestures, including changing presets or cabinet mode during editing.
6. Load A and B IRs from local PC and test full-rig vs amp-only NAM; inactive or
   captured native equipment must not accept virtual mic drags. Verify audio
   routing remains unchanged.
7. Check the editor at minimum and maximum size and Windows DPI scaling of
   100%, 125%, 150%. Inspect labels, side controls and cab selector fit. Monitor
   host CPU during four-lane playback while moving the microphones. The
   portable layout/geometry tests do not constitute a native GUI screenshot.
