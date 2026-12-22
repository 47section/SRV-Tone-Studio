# v0.20.5 release validation — Vintage Blues Tone Studio

Scope: branding-only update from v0.20.4. Both native and VST3 source targets renamed; Hendrix / Filmosound 385 / Silvertone 1484 research and circuit roadmap attached. No new audio models, artists, presets, controls or artwork are installed by this version.

## Local verification
- 31 portable C++ suites (30 test_*.cpp + migration audit): all passed GCC -O2 C++17.
- Existing UI/native-source static audits plus new branding audit: passed.
- Rendered all 132 factory programs at 48 kHz using Tests/render_all.cpp. 4,325,376 output bytes exactly equal to v0.20.4.
  SHA-256: e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e
- DSP directory, original processor implementation, assets (including Gemini art and rotary frames), and preset browser untouched.
- New title and rate text have separate layout rectangles at supported minimum width. Native/host appearance must still be checked on Windows.
- Original plugin codes SRVT/SRV1, bundle IDs, preset and automation IDs, schema, target names and legacy vendor name intentionally retained. Presets, favorites and native session files continue under the original SRV Tone Studio user application data directory; .srvtone extension unchanged.
- The current environment does not have Windows/MSVC/JUCE runtime. This is a validated source package, not a compiled Windows installer. No actual Windows host, ASIO/WASAPI or live UI test completed here.

## Windows verification / installation
1. Back up DAW projects, the old VST3 bundle, and the existing SRV Tone Studio data directory. Extract the new source to a fresh folder. Close DAW and native app before replacing files.
2. Run build-windows-x64.bat (VST3) and/or build-native-windows-x64.bat (native); follow existing prerequisites and ASIO configuration guide.
3. Expected VST3 is dist/Vintage Blues Tone Studio.vst3 (copy the entire bundle). Move the old same-ID bundle out of all DAW-scanned paths before installing. Do not install both same-ID bundles. Clear plugin cache/rescan if required, and test a copy of an existing session first. Although IDs have not changed, DAW behavior on bundle/product-name changes varies.
4. Expected native app is dist-native/Vintage Blues Tone Studio Standalone.exe. Run its --self-test as part of build workflow; verify existing presets/favorites/session, select ASIO or WASAPI device, check mute/unmute and guitar monitoring.
5. Confirm header shows v0.20.5, old 132 presets are present, factory sounds unchanged and rotary animation remains the supplied Gemini art.
6. To roll back, close native app/DAW, remove the renamed bundle from scan paths and restore the old bundle and backed-up state. Keep only one same-ID VST3 installed.
