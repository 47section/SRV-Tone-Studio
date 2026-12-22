# v0.17.0 validation and Windows acceptance

Result: 20 portable C++ suites compiled and passed under g++ 14; source/text audit passed. 95 factory renders produced; first 77 byte-for-byte identical to prior v0.16.0 render (2,523,136 bytes SHA-256 1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8). New test verifies 1,716 insertion ranks and 20,000 randomly shuffled 13-device permutations, installed vs powered state, all new controls, reordering audio changes, 44.1/48/96/192 kHz, all 18 new presets, and geometry at min/max editor sizes. The four-lane test at 48 kHz/128 samples used about 0.50 second for 1 second of audio on the test machine. This is average throughput, not a Windows ASIO worst-block/deadline guarantee. See V017_TEST_LOG.txt.

Native Windows x64 JUCE plug-in compilation, REAPER tests, real visual inspection and hardware tone calibration have not been run here. CMake and the Windows toolchain were unavailable. Use build-windows-x64.bat, which builds the same tests and VST3 and copies the bundle to dist.

1. Back up working v0.16.0 and projects. Extract new source package into a fresh directory.
2. Run build-windows-x64.bat. Check all 20 CTest suites pass. Close DAW and replace the whole VST3 bundle, not just a binary. Rescan; header must show v0.17.0.
3. Artists > Eric Clapton: select every era/submenu and ensure name, pickup tip and evidence tooltip change. Check SRV presets, user presets and Favorites, including Clapton selections.
4. In each Tone Lane select independent pedals, add all three new devices, and alter their knobs and switches. Standby must retain device, Remove must uninstall. Drag to reorder ahead of or behind gate/compressor and other drives. Verify all 13 devices can be installed and controls fit at 100% / 125% / 150% DPI.
5. Save/reopen a project and user preset with new devices and their order. Restore a copy of a v0.16.0 project: new controls should default uninstalled, older routing and preset tone retained.
6. Check ASIO dropouts at actual host buffer sizes and sample rates. If necessary, use 256 or 512 samples initially. Do not infer verified real-time performance from average Linux benchmarks.
7. For accurate tone matching, use level-matched hardware references for each pedal revision, and NAM/IR for the missing artist-specific amplifiers until dedicated circuits are added.

No Windows binary is included. This is an updated Windows x64 VST3 source package, not a verified Windows executable. The new pedal models are circuit-derived approximations and every Clapton preset is an interpretation rather than verified exact studio settings.
