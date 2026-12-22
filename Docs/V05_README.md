# SRV Tone Studio — v0.5.0
## Windows 64-bit VST3 source project

Independent Texas blues guitar processor inspired by Stevie Ray Vaughan's recorded and live rigs. Not an official product or endorsement by the artist's estate or equipment manufacturers.

**Status:** portable C++ audio engine tested on Linux x86-64. This is the source project, not a precompiled Windows VST3. Windows/JUCE compilation, REAPER integration and listening tests remain to be performed. Keep your working v0.4.1 VST3 and project backups.

## Highlights
- Six parallel amplifier lanes, independently switchable, with optional shared front pedalboard.
- Circuit-derived AB763 Super Reverb-style 4x10, Vibroverb-style 1x15 and new Twin Reverb-style 2x12 models. TS808, TS9 and new TS10 use a nonlinear diode-feedback solver; some stages are physically simplified. **Not complete measured circuit emulation.**
- Original device illustrations distinguish heads vs. combos, different controls and speaker counts, cabinet speaker cones, mic types and pedal enclosures. Not photographs or manufacturer artwork.
- Ten independent pedals on each board. Dedicated clickable stomp switches with LEDs for Tremolo, Delay, Reverb and Rotary. Rotary also has a switch on Vibratone page. Legacy selection retained for old rigs; select Independent pedals for individual switches.
- Original reverb retained, plus short/long spring, plate, studio room, hall, chamber and ambient. New parameters: pre-delay, size, damping, low/high cuts, mix and decay. Approximate digital networks, not captured tanks/rooms.
- Optional Mixer settings: **Input processing: Stereo / Mono DI** and **Mixer headroom: Manual / Auto protect**. Both automatable and saved with presets. 4x circuit oversampling retained. DSP block-budget, pre-protection peak and cumulative late-block indicators; hover for host rate, callback size and protection gain.
- 76 factory programs: all 50 v0.4.1 presets at original indices, plus 26 researched song variants in album groups. User presets and favorites in dropdown banks. Header shows confidence/limitations. See Docs/V05_TONE_RESEARCH.md.
- Local per-lane NAM and cabinet IR loading, independent switches and unload controls, amp-only/full-rig routing, native fallback when stored path cannot be loaded. Experimental classic NAM subset; see Docs/V05_LOCAL_MODELS.md.
- 729 unique parameter IDs; previous 614 IDs/order, plugin manufacturer and plugin codes retained. State schema 5; schemas 2, 3, 4 can migrate. Old presets default to original reverb, effects on, TS10 off, no local models, Manual headroom and Stereo.
- Fixed latency still 32 samples; no additional processing latency from cabinet convolution. Intentional stereo/rotary delays are part of the effect.

## Build and install
1. Back up the working v0.4.1 bundle and source. Save a copy of important REAPER projects. Do not install two builds with the same plugin ID in competing VST search directories.
2. Extract the full ZIP to a new folder.
3. Visual Studio 2022 Community (Desktop development with C++, CMake tools and Windows SDK), CMake 3.22+, and Git are required. The batch script fetches JUCE 8.0.6 unless a local checkout is specified in manual build.
4. Run build-windows-x64.bat; the Release build runs tests, then copies the VST3 bundle to dist/SRV Tone Studio.vst3.
5. Close REAPER. Replace the existing entire VST3 bundle in C:/Program Files/Common Files/VST3 (administrator permission may be required), not just the inner DLL. Rescan plugins. Confirm v0.5.0 in the header.
6. On a separate REAPER project, select the plugin on a DI track.

Manual build (PowerShell or VS developer prompt):

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_TESTS=ON -DSRV_BUILD_PLUGIN=ON
    cmake --build build --config Release --parallel
    ctest --test-dir build -C Release --output-on-failure

For an existing JUCE 8.0.6 checkout, add -DSRV_JUCE_DIR="C:/path/to/JUCE" when configuring. For independent DSP tests only use -DSRV_BUILD_PLUGIN=OFF.

## First evaluation in REAPER
- Use a clean mono guitar DI; disable direct hardware monitoring to hear only the plugin. Start at 48 kHz, 256 or 512 ASIO samples; REAPER/interface controls host settings, not the plugin.
- Select **Researched songs → Texas Flood / Studio**. Check **Mixer → Mono DI (efficient)** and **Auto protect** (enabled for new researched presets). Mono DI uses left input only on a stereo track; choose Stereo for two distinct guitar inputs.
- Start with lanes A and B, then enable C, D and further lanes. Keep faders at sensible levels. Status DSP% is callback time vs. block duration; above 100% indicates a block exceeded its time budget. Not total system CPU.
- Verify all new Effects switches/reverb modes; audition the researched Cold Shot and Couldn't Stand the Weather presets.
- Select a lane, open NAM / IR, load from PC. Choose Amp only or Full rig; full rig bypasses the cabinet/rotary. Test diagnostics in Tests/Fixtures first (not gear captures).
- Save a new user preset; switch factory presets, reload, close/reopen project and verify all knobs/switches/lanes/file paths. Test missing asset fallback.
- Stop playback before replacing the VST or loading different captures. If issues occur, retain full Windows build log, host rate, ASIO buffer, CPU and lane count.

## Documentation
- Docs/V05_VALIDATION.md — performance, regression results and acceptance checklist.
- Docs/V05_TONE_RESEARCH.md — source-backed gear evidence and limitations.
- Docs/V05_LOCAL_MODELS.md — NAM/IR support and workflow.
- Docs/CIRCUITS_V04.md and Docs/ROTARY_V2.md — prior architecture.
- Docs/V041_README.md — archived prior release reference.
