# SRV Tone Studio v0.11.0 - photographic amplifier interface

## Scope

Only the main Amplifier tab has changed. The four Tone Lane summary cards, mixer, cabinets, effects and global pedals remain the v0.10.1 interface. Eight user-supplied raster images are included as BinaryData; the 10 amp menu choices are mapped exactly as requested (three share the Dumble-style image, NAM uses generic). Unknown UI-model selection uses the generic photo. The source image paths are not persisted in presets.

The photographs are not rendered with dead controls. Three measured slices retain handles, top covering, hardware sides and lower trim while omitting the combo speaker cloth. A live model-specific control fascia replaces the complete baked knob row. British Club uses its supplied blank black/gold head and a custom brass control plate. Blackface and Tweed original images have been adapted to a standalone head form; photographed independent channels, switches, and effect knobs not implemented as independent amp-stage controls are not represented as working controls. The image-based face is cached in a JUCE Image at resize/update; dynamic controls and the physical-size red power lamp are drawn separately.

## Control mapping

| Model family | Physical rotary controls in face | Physical selectors on face | Virtual controls above |
|---|---|---|---|
| Blackface Super, 15, Twin | Volume, Treble, Middle, Bass | Channel, Bright, Input jack (enabled for multi-amp AB763 circuit only) | Power/response trims, Sag, Bias, Parallel clean; Amp circuit and Circuit detail |
| Tweed 4x10, British Major, British Club Clean | Volume, Treble, Middle, Bass, Presence | None (no additional DSP switches) | Power trim, Sag, Bias, Parallel clean |
| Boutique Overdrive, Steel String Clean | Gain/Volume, Treble, Middle, Bass, Presence, Master | None | Sag, Bias, Parallel clean |
| Steel String Singer #002 | Volume, Treble, Middle, Bass, Presence, Level | High/Low filter detents, Rock/Jazz, Bright, Deep, Mid accent | Sag, Bias, Circuit detail |
| NAM | No fake rotary controls: capture has fixed tone settings | None | NAM scope; existing Load NAM, Load full NAM, Unload |

All nine pre-existing continuous amp parameters remain accessible for native models except the nonfunctional #002 clean blend. The #002 clean blend value remains persisted unchanged; DSP ignores it. The model-specific middle restriction (fixed in certain AB763 selections) is preserved. Disconnected/disabled controls do not change parameters simply by switching tabs. Real physical toggles are JUCE ButtonAttachments, filter selectors ComboBoxAttachments, and knobs/virtual trim sliders SliderAttachments. Every attachment references the same v0.10.1 lane ID. Reverb and tremolo remain in Effects, not incorrectly presented as independent circuit stages in the new amp panel.

The clickable on/off lamp targets the active Tone Lane enable parameter in multi-amp mode; legacy processes Lane A continuously, unchanged. The lamp reads the actual lane state. Model and NAM changes detected by the timer rebuild the matching model layout, including automation changes between native amp families that previously shared the same layout. NAM scope remains attached to the actual NAM parameter. If capture missing, the existing native fallback is indicated and the user can select another amp.

## Verification

- All 8 supplied WEBP-to-PNG conversions: 1344 x 756, pixel difference count zero.
- Measured source-crop checks and a local visual composition inspection verified all 8 distinct head forms and coverage of baked controls. These are **source/art geometry previews**, not native VST3 screenshots.
- Twelve prior portable tests plus the new amp panel suite passed (13 total). New suite checks all 10 mappings, matched source bounds, model-specific parameter partition, and 10,660 amp panel sizes. Knob cells retain at least 100 x 94 logical pixels; the actual knob hit box is 92 x 74, with a uniform nominal 40 px cap. Physical controls, text areas and power hit region do not overlap.
- Static audit: 21 application C++ source/header files contain printable ASCII; v0.10.1 routing and rack checks remain.
- The complete DSP directory and PluginProcessor.cpp are byte-identical to v0.10.1. Fresh 77-preset 48 kHz render matches the earlier byte-for-byte regression digest, 1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8. All IDs, state schema 11, plugin identity, latency, NAM/IR behavior and audio buses remain unchanged.
- The photo conversion uses no runtime format dependency. CMake embeds eight PNGs with juce_add_binary_data; no user PC asset paths needed.

## Native Windows acceptance

The local environment has no Windows MSVC, JUCE SDK, CMake or VST3 host. The full plugin has not been compiled or rendered natively here. Verify using a fresh folder and build-windows-x64.bat, and check every model, each lane, circuit toggle, image switching via presets/automation, saved parameter recall, NAM selection, red power lamp hit target, readability and clipping at 100%, 125%, 150% Windows DPI. No new native circuit, effect or tone claim is made in v0.11.0.
