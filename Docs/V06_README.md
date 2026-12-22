# SRV Tone Studio — v0.6.0
## Windows x64 VST3 source project
Independent Texas blues guitar processor inspired by Stevie Ray Vaughan's multi-amp rigs. Not an official endorsed product.

**Status:** independent C++ DSP tests passed on Linux x86-64, including numerical tests of the user's supplied NAM and IR. The Windows JUCE VST3 binary and REAPER integration still require testing on the target PC. Back up your working v0.5.0.

## New in v0.6.0
- Exactly four parallel lanes (A–D); one old five-amp factory rig removed, 75 presets remain (43 originals, six circuit rigs and 26 researched variants). Existing research notes retained.
- The Circuit lab and separate NAM/IR tabs are removed. Routing replaces them. Each lane has its own Amplifier, Cabinet / Mic, Effects and Vibratone controls.
- Amplifier dropdown: eight native models plus NAM capture. Load NAM defaults to an efficient submodel when available; Load full NAM chooses the full submodel. Each lane independently retains its local path. Amp only / Full rig controls downstream cabinet routing. Native amp knobs are not capture parameters.
- Cabinet dropdowns: native cabinet, Bypass, or User IR from PC. Load or replace independently per cabinet A and B. Select single cabinet or dual cabinet stereo; A is left, B right when stereo. Mode is saved per lane. Single uses cabinet A on both channels. Mono host output uses A only. Choose a stereo output for dual-cab use.
- Native cabinet mic 1 and mic 2: dynamic, ribbon, condenser, individual off-axis position and mic 2 blend. Drag the upper/lower mic horizontally to adjust position. A zero mic 2 blend means only mic 1 is audible. Cab B level is independent. Modeled mic responses are approximations, not measured mic/position IRs. IR selection uses the captured response; its mic position is fixed and native mic controls are disabled. Low/high cuts apply to native paths, shared by both cabinets.
- Routing per lane: Main mix, Main + own stem, Own stem only. Four named stereo auxiliary buses. Stems are post lane effects, alignment, polarity, mute/solo, fader and pan but pre main mix gain/headroom limiter. If the host disables a requested aux bus, the audio falls back to main to avoid accidental silence. Set lane fader conservatively; stems are floating-point, not independently limited.
- Expandable preset menu: Original rigs -> song tones / multi-amp / circuit; Researched songs -> album -> songs; User presets. Search, favorites and separate filters remain.
- 557 unique parameter IDs. 32 sample fixed latency retained. Mono DI and Auto protect are recommended for simultaneous amps. Existing effects, pedals and reverb algorithms retained.

## Build and install
1. Back up the working v0.5.0 VST3 bundle, source folder, user presets and important REAPER projects.
2. Extract this ZIP to a new folder. Requires Visual Studio 2022 Community (Desktop development with C++, CMake tools and Windows SDK), CMake 3.22+ and Git. The script fetches JUCE 8.0.6 unless you configure a local checkout manually.
3. Run `build-windows-x64.bat`; it builds Release and runs all five DSP test suites, then copies the VST3 bundle to `dist/SRV Tone Studio.vst3`.
4. Close REAPER. Replace the entire old VST3 bundle in `C:/Program Files/Common Files/VST3` (administrator access may be required). Rescan in REAPER; confirm v0.6.0 in the header. Do not leave competing versions with the same plugin ID in different scan directories.
5. Use a new REAPER test project first, with mono guitar DI (disable direct monitoring). Start 48 kHz / 256 or 512 ASIO samples. Audio device rate and buffer are set in REAPER/interface, not the plugin.

Manual build:

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_TESTS=ON -DSRV_BUILD_PLUGIN=ON
    cmake --build build --config Release --parallel
    ctest --test-dir build -C Release --output-on-failure

Use `-DSRV_JUCE_DIR="C:/path/to/JUCE"` for an existing JUCE 8.0.6 checkout. For DSP tests only, use `-DSRV_BUILD_PLUGIN=OFF`.

## Test your supplied files
1. Set REAPER audio rate to 48000 Hz (the NAM capture's rate).
2. Select Lane A -> Amplifier -> NAM capture, then select your FNDR BFSR VB Edge WRM2 CAB FREE.nam file. Load from PC. The efficient version selects the 0.5 submodel (3 channels); Load full NAM selects 1.0 (8 channels).
3. **Important conflict:** your file name says CAB FREE but its metadata identifies the model as amp_cab. To avoid double cabinet processing, the loader initially selects Full rig. If you know this is an amp-only capture, change NAM includes cabinet to Amp only before applying external IRs. A Full rig bypasses native/external cabinets and Vibratone.
4. Open Cabinet / Mic. Select User IR from PC in Cabinet A, then load your 1960-G12M25-SM57-Cone-3in.wav file. If Amp only is selected it processes your signal. In dual stereo select Cabinet B separately; try another native cabinet or IR.
5. Your private captures are not bundled or copied into the project; presets store absolute local paths. Keep source files in a stable folder. When missing or incompatible there is a visible error and a native fallback.
6. The newer NAM 0.7.0 SlimmableContainer format is supported for the supplied WaveNet layout; classic mono WaveNet and LSTM remain supported. Other newer architectures or active features can be rejected instead of being rendered incorrectly. NAM requires matching sample rate; no NAM sample rate conversion yet. IRs are resampled to host rate up to 65536 taps (your 48 kHz, 24000-tap IR works at 48/96 kHz; 192 kHz exceeds the cap).
7. Stop playback before switching heavy capture/IR files for the safest experience. Full NAM and long IRs on multiple lanes can consume significant CPU; watch DSP% and late-block count. Use Mixer -> Mono DI and Auto protect when practical.

## REAPER stem-routing trial
1. Insert plugin on mono DI source track. Enable A–D using Mixer. Choose independent tones and pan/levels. Select Multi-amp mode (legacy uses Lane A only).
2. In Routing choose Main + own stem or Own stem only per lane.
3. Configure plugin track for 10 track channels and confirm FX pin connector lists ten output pins (Main 1/2; A 3/4; B 5/6; C 7/8; D 9/10 when all buses active). If REAPER disables buses, enable them in its FX pin configuration; pair numbering can change with disabled buses.
4. Create four receiving tracks. In source track routing create sends from audio channel pairs 3/4, 5/6, 7/8, 9/10 respectively, to each destination track's 1/2. Alternatively use REAPER's FX multi-output routing feature if offered. On destination tracks choose Record: output (stereo) when printing the processed stems, and arm them.
5. Avoid monitoring duplicated audio: if monitoring through destination tracks, use Own stem only or disable duplicate master sends. Confirm muting a lane silences its corresponding stem.
6. Save, close and reopen test project; confirm NAM, IR, mic model/positions, cabinet mode and lane routes restore.

## Compatibility and limits
- APVTS IDs for lanes A–D preserved; E/F parameters removed. IDs for new cab/routing features appended. Old saved parameter states schemas 2–5 migrate by ID and ignore E/F; state schema 6 stores dual-cab IR paths and NAM quality. Factory index after removed old index 42 shifts by one; stable favorite keys are preserved. Old five-amp user presets become four-lane configurations (old factory label maps to a nearby four-combo preset). Review automation and host program indices before using old sessions.
- Native circuit and rotary models from v0.5.0 are physically motivated approximations, not measured exact circuit or final reference-tone matches. No claim of exact historical sound or mic replication.
- See Docs/V06_VALIDATION.md for test results and pending target-host checks. Previous circuit, rotary and historical gear research documents retained as archives.
