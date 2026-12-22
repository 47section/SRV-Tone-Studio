# SRV Tone Studio — v0.4.1
## Windows 64-bit VST3 source project

Independent Texas blues guitar processor inspired by Stevie Ray Vaughan's
recorded and live rigs. Not an official product or endorsement by the artist's
estate or equipment manufacturers.

**Status:** DSP source compiled and tested on Linux x86_64. This package
contains the Windows x64 VST3 source, not a prebuilt binary. The JUCE Windows
wrapper, editor and DAW preset migration still require the Windows build
and REAPER audition. Use your working v0.3.0 as a fallback.

## v0.4.1 build hotfix
- Fix MSVC C2666 in DeviceArt.h: specify a float rectangle for the microphone stripe. No DSP, parameters, presets, circuit models or plugin identity changed.
- See Docs/V041_BUILD_HOTFIX.md.

## Changes in v0.4.0
- Six independent amp lanes and one optional shared pre-split board retained.
- **Independent pedals** adds real automatable on/off switches and subtle
  status LEDs for each of nine pedal devices on each of seven boards.
  Gate and compressor are fixed ahead of the other seven reorderable devices.
  Individual 808 and 9 overdrives, germanium and silicon fuzz, wah, octave
  fuzz and clean boost can be stacked. Toggle does not reset knobs.
- **AB763 circuit option** on Blackface Super and Blackface 15 profiles:
  circuit-derived passive RC tone stack plus approximate tube, power and
  bright stages. Independent 808/9 use a solved nonlinear diode-feedback
  clipping stage. These are not yet fully exact devices; Circuit lab shows
  the fidelity status. See Docs/CIRCUITS_V04.md.
- More distinct pedal surfaces, original amp/cab art and separate dynamic,
  ribbon and condenser microphone drawings. Not photorealistic replicas.
- **Factory / User / Favorites** dropdown, search, favorites persisted in
  the local preset library, Save as, Import, update and open-folder options.
- **50 factory programs:** the 44 previous programs preserved plus six
  schematic-derived circuit trial rigs. 614 distinct automatable parameters.
- Schema 4 state, imports schema 2 and 3 with the original sound path by
  default. Plugin codes and old parameter IDs retained; old programs stay
  at the same indices. New plugin instances start on AB763 - Texas Dual Combo.
- Rotary engine and its motor/crossover controls from v0.3 retained.
  No additional measured rotary refinement in this release.
- Tested DSP extension interface for future NAM and user IR backends.
  No actual .nam or .wav loader provided.
- Fixed reported latency remains 32 samples (16 shared/front alignment,
  16 lane stage); intentional rotary and alignment delays are outside PDC.

## Build and install (same process as v0.3)
**Back up the working v0.3 VST3 bundle outside your DAW search folders and
keep the v0.3 source archive.** Do not install two versions with the same
plugin identity simultaneously. Save separate copies of important projects
before testing a newer state format; v0.3 does not read schema 4.

1. Extract this ZIP into a fresh directory, not over v0.3.
2. Use Visual Studio 2022 Desktop development with C++, x64 tools, Windows
   SDK, CMake 3.22+ and Git for Windows (same prerequisites as before).
3. Open x64 Native Tools Command Prompt, change to the folder containing
   CMakeLists.txt and run:

```bat
build-windows-x64.bat
```

The script fetches pinned JUCE 8.0.6 if needed, builds Release, runs three
DSP test executables and copies the full bundle to
`dist\SRV Tone Studio.vst3`. The first configure requires internet unless
using your local JUCE checkout. Optional manual build:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

For a local checkout add `-DSRV_JUCE_DIR=C:/path/to/JUCE`.
Optional standalone: `-DSRV_BUILD_STANDALONE=ON`.

Close REAPER before copying the entire new VST3 bundle to
`C:\Program Files\Common Files\VST3`. Then REAPER > Preferences >
Plug-ins > VST > Re-scan. Keep monitor levels low when first auditioning.
If Windows compilation fails, save the complete console output and send it.

## Using the interface

### Circuit amp and pedals
1. Choose **AB763 - Texas Dual Combo** in Factory, or open a Multi-amp rig.
2. Open **Amplifier** on lane A or B. Select Blackface Super or Blackface 15
   and choose **AB763 circuit**. Normal/vibrato channel, bright and high/low
   jack controls become available. Mid is fixed on the Vibroverb and Super
   normal channel. Drive is Volume in circuit mode; the other power/response
   controls are non-original studio trims.
3. Open **Pedals** for that lane, and choose **Independent pedals**.
   Press each pedal's metal footswitch. The small red LED and ON/OFF
   label indicate the switch state. Settings persist when off.
   Stack both overdrives or fuzz plus overdrive as desired. Position 1–7
   determines serial order; ties are resolved by fixed device order.
   Gate/comp always precede these slots. Changing the board mode does NOT
   automatically translate the legacy pedal setting; the new board has its
   own state. New circuit presets have their own initial pedal settings.
4. Open **Global pedals** to set the shared board, then choose Active to
   hear it before lane splitting. Its own independent switches and order
   work just like the lane boards. The Mixer remains independent per lane.

Legacy 0.2 mode and Legacy selection are kept for existing presets. Use
Multi-amp + Independent pedals for the new footswitch/circuit experience.
The old board's selectors retain the original tone behavior.

### Presets
- Bank: Factory, User, or Favorites. The adjacent dropdown lists matching
  entries; use the search box to narrow the current bank.
- **Save as**: give the edited rig a name and save it in the suggested
  preset directory. It then appears in the User dropdown. Saving to
  an outside location exports the state and also attempts a library copy.
- **Import**: select an existing .srvtone file. A valid v0.2/v0.3/v0.4 rig
  is loaded and copied to the library with a unique filename when imported
  from outside it. Imports never overwrite another library file.
- **Manage > Update loaded user preset** replaces that specific file.
  Save as creates a separate version. Manage also refreshes the list,
  opens the preset folder, and exports the current rig.
- Star button: toggle favorite for the currently loaded factory program or
  named user preset. Favorites persists in favorites.txt in the same folder.
- Local library: Windows user application-data folder,
  `SRV Tone Studio\Presets` (normally under %APPDATA%). Rename or delete
  files in Explorer, then choose Manage > Refresh preset library.
  File-name favorites may need to be reapplied after renaming.
- DAW sessions save all parameter values and the base factory program.
  The originating user preset filename is editor-local; after reopening a
  session the exact sound is restored but the browser may show its base
  factory program until you select the user file again.

### Quick acceptance audition
Use a clean guitar DI from the Fractal AM4/interface, with direct/modeler
monitoring disabled and peaks about -18 to -9 dBFS. Use a Strat-style pickup
and match output volumes before comparing presets.
1. Listen to **AB763 - Texas Dual Combo** and original Texas Flood dual combo.
   Compare clean dynamics, edge-of-breakup, high/low jack and bright switch.
2. Open **AB763 - 808 + 9 Stack**. Toggle the pedals separately and
   together, change their Position order and verify each LED tracks bypass.
3. Solo each lane in Mixer, then combine them. Check for clipping and CPU
   dropouts. Begin at 48 kHz/256 sample buffer; try 128 or 64 only if stable.
4. Compare **AB763 - Cold Shot Crossover** and the v0.3 rotary presets.
   Use Vibratone Slow/Fast/Stop and vary distance and crossover. This version
   retains the same rotor DSP, so exact measured comparison is a future goal.
5. Save a custom rig, select a different preset, then recall it from User.
   Favorite it, close and reopen the plugin and verify the file and favorite
   remain available. Reopen a saved v0.3 DAW project using a backup copy.
6. Report tone, graphics, switch behavior, preset saving, and CPU issues.

## Engineering documents
- Docs/CIRCUITS_V04.md — circuit scope, limitations and references
- Docs/V04_VALIDATION.md — test results and Windows acceptance checklist
- Docs/NAM_IR_EXTENSION.md — future extension interface and actual loader scope
- Docs/CALIBRATION.md, Docs/ROTARY_V2.md — earlier calibration and rotary engine
- Docs/V03_VALIDATION.md, Docs/V02_BASELINE_VALIDATION.md — prior baselines

This release is an important step toward circuit emulation, not a claim
that every artist tone can be exactly reproduced. Hardware measurements,
calibrated reference DI and level-matched listening are still required.
