# Blues Tone Studio v0.20.1 - artwork and Signal Flow

## Scope and provenance

This shared source revision is based on the v0.20.0 standalone source project, which includes the original VST3 target. The DSP directory and PluginProcessor.cpp are byte-for-byte unchanged. Existing preset and automation IDs, parameter order, state schema 16, all 132 factory positions, original-session compatibility, standalone monitor/device lifecycle, VST3 identity and routing are retained.

- Replaced the old split photo/top, repeated and separately darkened tolex rendering with one complete photo per head. The nine integral enclosure art assets cover the 18 amp selections; original front panel photo crops are retained for the Mixer summary. See Assets/Amp/HeadShells/README.md for every mapping and source provenance. The drawings are original photographic renditions, not manufacturer photos.
- Normalized the entire shell to a fixed 1200 x 357 canvas and adjusted the live plate insets to preserve the real outer trim. The AC30 uses its narrower inset. Standard live plate remains 178 pixels high; controls keep their prior logical sizes. The exact photographic pixels outside the controls are never separately tiled or darkened.
- Used Improved Rotary.gif as the best supplied dual-rotor illustration, cropped to 320 x 360. Both requested attachments had PNG signatures, 640 x 360 dimensions, one image and zero frame delay. No actual GIF frames were available. Rotor and horn indicators follow real DSP motor phase/rate. The original separate single rotor photograph is retained for the Vibratone. A full-rig NAM bypasses native rotary processing and now presents corresponding UI status.
- The new Mixer > Signal Flow subtab is after Routing. The modern processing diagram has all four independent rows and an output routing section. Dotted lines are routing choices, not a common audio sum. The standalone describes stems as VST3-only and original sessions receive a compatibility notice. Rotary splits the signal before the native cab/IR, adds the rotor return before the post-cab rack; full-rig NAM bypasses both native processes. Aux sends derive only from main-routed post-fader/pan signals and the stereo wet returns go to Main. Independent stems are pre-master and exclude shared aux returns. See Signal_Flow_Reference.png for an exported VST3 reference (not a Windows screenshot).

## Completed portable verification

- 27 C++ test executables and the original-pedal migration audit passed using g++ C++17, including the native adapter, original/vintage amps, pickup loading, rotary, NAM/IR interface models, state/preset and DSP suites.
- All 19,188 amplifier layout cases passed, including shell common dimensions, plate bounds, knob and switch spacing, and AC30 narrower inset. Nine cropped, full-resolution shells were visually inspected, including a faceplate bounds composite. The former tile/slice drawing is absent.
- All 1,066 Signal Flow layout cases passed across the supported editor dimensions.
- Both static source audits passed: ASCII labels, embedded artwork, new mixer navigation and source routing topology; native entry, state preservation, Windows build scripts and retained plugin identity.
- Re-rendered all 132 factory presets at 48 kHz, generating 4,325,376 bytes. Binary comparison with the v0.20.0 standalone baseline passed; identical SHA-256:
  e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e
- No factory preset, NAM capture, amp model, pedal configuration, or audio processing was migrated/removed.
- Exported reference diagram at 1818 x 807 pixels and visually reviewed for legibility, clipping and routing.

## Windows acceptance (not yet executed here)

The portable environment has g++, but no Windows Visual Studio/ASIO toolchain or JUCE checkout. It cannot attest that the Windows binary compiles or verify final JUCE rendering in a DAW.

1. Extract to a new directory. Run build-native-windows-x64.bat and launch dist-native/Blues Tone Studio Standalone.exe. Confirm v0.20.1 and successful hardware-free self-test. For the plugin, run build-windows-x64.bat instead and install the complete VST3 bundle with the DAW closed.
2. Select each of the 18 amp choices at minimum and maximum window sizes and at Windows 100%, 125%, and 150% display scale. Inspect the continuous covering, complete handle / bottom edge, live lamp, no baked controls and all reachable live knobs / menu options. Verify the new AC30 and boutique families. Existing summary panels should remain the same.
3. Select Rotary / Vibratone model and the Dual Rotor model. Toggle Guides; test slow, fast, and stop with an enabled chain. Confirm its horn and drum phase markers, RPM labels, mic gestures and full-rig NAM bypass label. The embedded dual-rotor file itself is still, not animated; to incorporate true source motion, upload the original multi-frame GIF inside a ZIP or as a video.
4. Mixer > Signal Flow. Confirm it is beside Routing, all rows and arrows are visible, the standalone stem label is marked VST3-only, and the existing mixer console, input, aux and routing tabs still function. In an original archived preset verify the compatibility notice and no automatic migration.
5. Verify normal monitoring, mono/stereo routing, preset reload and VST3 multi-output routing. No hardware listening test was possible in the portable environment.
