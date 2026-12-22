# SRV Tone Studio v0.12.0 - Cabinet / Mic photographs

## Scope and mapping

This deliberately small visual update uses the four cabinet and two microphone
images supplied by the user. See Assets/CabMic/README.md for all six mappings.
Earlier embedded amplifier artwork is unchanged. The photo preview uses cropped
regions, preserving the aspect ratio and the exact underlying source pixels;
no new cabinet, mic, DSP circuit or acoustic capture is claimed.

The selected cabinet photo appears above Mic 1 and Mic 2 thumbnails within
the relevant cabinet's preview area. The photos identify the equipment; they
do not replace the precise draggable speaker X-Y and side-distance diagrams.
Click a thumbnail or a corresponding focus button, then drag the diagram.
Numeric X side, X offset, Y offset, distance and blend controls remain available.
The second mic's blend can be zero; its thumbnail identifies the configured mic,
not an assertion that it contributes audio. Condenser and the remaining native
4x12 cabinet options use illustrations until further images are supplied.

Single cabinet mode never draws Cabinet B's cabinet or mic pictures. Its native
position diagrams show the disabled status. B's saved cabinet, mic, IR and level
settings are retained; selecting a B cabinet in the dropdown continues to enable
dual mode as in v0.11.0. Switching back to Dual cabinet stereo restores the
selected B equipment. Native/IR/full-rig states continue to use the existing
parameter and file loading logic. A loaded IR or full-rig NAM displays no
misleading native cabinet/mic photo; a missing IR may show the underlying native
fallback, with virtual mic editing locked as before. Cabinet bypass is blank.

## Verification

- All six WEBP-to-PNG conversions match decoded source pixels exactly.
- All 14 standalone suites pass. The new test verifies 6 photo crop bounds,
  cabinet/microphone mappings, 224 combinations of cabinet mode, IR readiness,
  full rig NAM and cabinet selection, and 1,066 view sizes in the supported
  1200 x 950 through 1600 x 1200 logical-pixel editor size range. It checks that
  equipment pictures, focus buttons and interaction diagrams occupy separate
  rectangles.
- The static ASCII/routing/rack audit passes for 23 application C++ files.
  Additional checks cover image data build wiring and the Cab B/native mic masks.
- The complete DSP directory and PluginProcessor.cpp match v0.11.0 byte for byte.
  The 77-preset 48 kHz render (2,523,136 bytes) has the same SHA-256 as v0.11.0:
  1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8.
  This tests the original factory presets; it is not a measured acoustic
  comparison against physical amps or microphones.
- The six photos are a separate JUCE BinaryData target; no separate image path
  or WebP dependency is required and no decoding is performed by the audio thread.
- No change to preset indices, IDs, parameter ranges, state schema, plugin IDs,
  latency, routing, NAM/IR processing or pedal/effect order.

## Windows / REAPER acceptance

The full native Windows plugin and GUI were not built or rendered in this local
environment (no Windows MSVC, CMake, JUCE SDK or VST3 host). Use a fresh extracted
directory, run build-windows-x64.bat and verify v0.12.0 in the header.

1. Open Cabinet / Mic on Tone Lane A. Select Single cabinet; B's cabinet and mic
   photo areas must be empty. Switch to Dual cabinet stereo and pick a distinct
   B model. Toggle Single/Dual; B should restore its remembered assignment.
2. Check all four pictured cabinet models and the two unsupplied 4x12 options.
   Set each mic type to Dynamic, Ribbon and Condenser on A and B.
3. Switch the focus using both the photo and the button. Drag X/Y and distance
   for each mic. Verify the numeric controls follow and each mic has its own
   stored position; raise Mic 2 blend if testing its audible contribution.
4. Switch between Tone Lanes A-D and select presets to verify independent
   preview and control updates. Save and reopen a custom preset.
5. Load a cabinet IR, switch to native, and select full-rig NAM and amp-only
   routing. Verify that inactive equipment does not show a native photo or
   accept mic drags.
6. Check the interface at Windows display scaling 100%, 125% and 150%, with
   the editor at minimum and maximum size. The geometry tests do not replace
   native font rendering and visual inspection in the DAW.
