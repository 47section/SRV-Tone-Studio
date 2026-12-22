# v0.21.6 — amplifier control scale and enclosure proportions

This is an interface-only revision of v0.21.5. Both the native Windows x64 standalone and VST3 targets share the revised editor and assets.

## Layout

- Filmosound 385 is the reference. Live control bounds are 70 x 43 logical pixels (rotary slider, including editable text field), with 14-pixel value and label heights. The Filmosound chassis, surrounding panel and power indicator preserve the prior registered geometry.
- All 23 other amplifier views, including NAM, use the same live rotary dimensions. The common 84-pixel control face is approximately 52% shorter than the old 174-pixel face. Silvertone controls are drawn on its original blank brushed metal panel, retaining the original metal fascia.
- Control spacing uses the actual number and kind of controls; discrete switches and channel selectors occupy a separate right-hand bank. All control IDs and attachments stay in place.
- Whole head art is preserved as a single image. Preferred chassis widths range from 515 to 1060 logical pixels, with family-specific face locations. The original source asset ratios are preserved, rather than stretching individual tolex bands. These are visual proportions, not measured physical dimensions; several amp models still share illustrative family enclosures. No new photographs were generated.
- NAM status caption is below its generic head. Overview thumbnail artwork remains unchanged.

## Verification

- 37 portable C++ test programs and 9 Python source audits passed with assertions enabled.
- Exhaustive amp geometry: 25,584 model/viewport configurations, 127,920 identical Filmosound-size rotary slider boxes and 45,838 non-overlapping switch cells. Source aspect ratio preservation and safe faceplate placement checks passed.
- The DSP directory and PluginProcessor source/header are byte-identical to v0.21.5. All 157 factory preset renders (4096 stereo samples at 48 kHz) are bit-for-bit identical.
- Factory render SHA-256 (both releases): c49a9aea0386758b69fc9f7d279e6935fdaf151fb690cfb87ef18cc6bd74d455
- The supplied layout proof (V0216_Amp_Proportions.png) uses common-scale image assets and geometry for eight representative amps. It is an illustrative proof, not a JUCE screenshot; placeholder control settings, typography and switch illustrations are not the actual running plugin.

## Windows acceptance

This package is source code. The portable validation environment did not compile or run either Windows/JUCE target. Build using the included build-native-windows-x64.bat and build-windows-x64.bat. Both should show v0.21.6. Compare Filmosound with Blackface Super, SSS, Major, Champ, AC30, Silvertone and NAM on the amplifier tab at normal size, then at minimum and larger editor sizes. Confirm numeric value entry and toggle or selector interaction. Reopen a previously saved DAW project and standalone session, check presets and NAM, and verify monitor operation. The DSP and automation identity are unchanged; actual Windows display and input behavior still need this acceptance pass.
