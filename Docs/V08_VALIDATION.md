# v0.8.0 validation — studio workflow

## Implementation
The existing JUCE project and native DSP are retained. Tabs are ordered as Mixer,
Global Pedals, Tone Lane Pedals, Amplifier, Cabinet / Mic, Vibratone, Effects,
Routing. Mixer is a navigation/control page, not the upstream audio origin.
Tone Lane A–D have the same underlying parameter IDs and stereo bus positions.

Independent boards use a 10-bit installation mask and one 8! permutation rank
(0–40319), with fixed gate and compressor input-conditioning stages. Original
position parameters remain intact for older projects. Each modeled device
can appear once per board. Switches and installed-device membership are separate.
The optional global board processes the shared input before splitting; lane boards
process only the selected lane. In Multi-amp mode the three post-cabinet effects
use one of six permutations. Legacy 0.2 mode retains its original fixed sequence
and no independent global board; use Multi-amp with one enabled lane for the
fully editable signal path. Vibratone uses its original separate physical rotary
branch, not the post-cabinet rack. Chain editing changes processing topology and
is best done stopped; no crossfade between entire old/new chain orders is promised.

## Tests performed (Linux x86-64, g++ C++17, -O2)
- All eight portable test suites: engine, rig, circuits, v05, v06, v061, v07, v08 passed.
- All 40,320 pedal permutations round-trip uniquely, as did all six FX permutations.
- A migrated independent board matches its former output exactly when the mask
  and order are retained. Removed pedal/effect equals its switched-off audio.
- Fuzz/boost reorder yields a different waveform; all five nondefault post-cab
  effect permutations yielded a different test waveform vs default.
- Effect reorder output is block-size independent for 127 vs 256 samples at
  44.1, 48 and 96 kHz in the test. All four lane stems remain finite; changing
  lane C's board/FX changes C exclusively; changing global board alters all four.
- 656 unique parameter IDs in the portable ID test. 23 new IDs appended after
  all 633 existing ones. State schema 9 uses defaults for missing old values.
- Regression: compiled Tests/render_all.cpp independently against v0.7.0 and
  v0.8.0 DSP headers. Rendered all 75 factory settings at 48 kHz, 4096 samples
  stereo each; compared 2,457,600 bytes. Identical, bit for bit.
- These are DSP tests with synthetic audio and default factory settings, not
  measured historical tone matching or exhaustive live-automation tests.

## Target Windows / REAPER checklist (not tested in this environment)
- Compile Release VST3 via build-windows-x64.bat; run all eight ctest suites.
- Load in REAPER; check correct header version; verify VST3 identifies as the
  same plugin, recall prior projects, and confirm all 10 output pins and sends.
- At 1200×950 and 1280×960, inspect each mixer strip, master fader, pan, meters,
  compact toggle buttons, fixed amp knobs, cabinet drag positions, lane pedal
  enclosures, rack controls, buttons and labels; verify at higher display DPI.
- Check add/bypass/remove/re-add and order controls; fill all ten devices, check
  empty boards, restore user presets and projects, switch Tone Lanes during edits.
- Compare Legacy preset output to prior version; inspect new Multi-amp boards,
  NAM capture/IR routing and global enable. Confirm no visual clipping.
- Test actual device CPU load and four simultaneous amps at the user's ASIO
  sample rate/block size. Do not infer target machine latency or dropout levels
  from Linux DSP tests.
- No Windows/JUCE toolchain was available here. No compiled binary is included.
