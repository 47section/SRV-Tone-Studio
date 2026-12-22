# v0.10.1 - interface maintenance validation

## Requested corrections

- Built-in text: remove non-ASCII decorations from narrow C++ strings, including bullet, arrow, equivalence and ellipsis characters. Replace star icon with Favorite/Favorited text; give the control 68 px width. Use plain `kohm` in three input-loading metadata labels and the readout. Shorten status and provenance lines, retaining complete research notes in their tooltips. Do not strip Unicode from user-entered names or filenames.
- Navigation: exactly seven main tabs: Mixer, Global Pedals, Tone Lane Pedals, Amplifier, Cabinet / Mic, Vibratone, Effects. Mixer subviews: Console, Input / Pickup, Aux Returns, Routing. The fourth subview reuses the old route attachments, bus status and lane meter display. It uses the content rectangle below the subtab toolbar. Legacy mode continues to process Tone Lane A only.
- Rack: use a shared 126 x 25 logical-pixel power switch (the previous independent Global Pedals switch size) for Effects, Global Pedals, the legacy global rack and the two Aux Returns. The original Effects switch bounds were x=30..180 relative to its module; the shared bounds are x=30..156 inside the dark panel x=21..168. Titles and controls use the same panel geometry. The switch remains a JUCE Button with the original parameter attachments.

## Verified locally

- Python static audit: all 19 C++ application source and header files under Source and DSP use printable ASCII with ordinary line breaks/tabs; Routing control creation, visibility, selection and layout are wired to the new Mixer subview; old Routing main page is removed; three rack layout paths use the common helper.
- Portable C++ geometry test: 13,858 rack layout cases spanning 1200-1600 logical px width, 950-1200 logical px height, supported module counts; verifies the title and switch containment, action-button clearance, and separation from the adjacent controls. Includes checks for compact legacy and aux card heights. No JUCE dependency.
- Audio behavior: all eleven previous DSP test suites plus the new layout test passed. See V0101_TEST_LOG.txt for fresh suite output and the factory-preset regression.
- State and plugin identity: all 711 parameter IDs and numeric ranges retained, schema 11 unchanged, four lane outputs and main stereo output unchanged, latency unchanged. DSP source changes are limited to display-unit strings and comments. Existing benchmark include-path fix is retained.

## Windows host verification

No native MSVC, JUCE SDK, CMake executable or VST3 host was available in the workspace. The layout tests establish logical geometry, not actual Windows text rendering or native mouse behavior. The precise cause of the user's reported stray characters could not be confirmed visually without a screenshot. The source-level encoding cleanup addresses the most likely source of mojibake without affecting user file names.

Build from a fresh directory using build-windows-x64.bat, then test in REAPER. Check all preset menus and every equipment tab with 100%, 125% and 150% display scaling. Add each Effects module and compare its switch to Global Pedals. Enter Mixer > Routing, edit a destination on each of four lanes, walk through the other mixer subtabs, switch equipment tabs, and save/reopen the rig. Verify actual output pins and stem recordings.
