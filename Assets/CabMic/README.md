# Cabinet and microphone photographs - v0.12.0

The six images are supplied by the user. The 1152 x 864 PNG files preserve
the decoded WEBP pixels losslessly. ImageMagick absolute-error comparisons
reported zero differing pixels for each conversion.

| Menu | Supplied WEBP | Embedded PNG |
|---|---|---|
| 4x10 American | fender 4x10.webp | fender_4x10.png |
| 1x15 American | fender 1x15.webp | fender_1x15.png |
| 2x12 American | fender 2x12.webp | fender_2x12.png |
| Rotating 1x10 | leslie rotary.webp | leslie_rotary.png |
| Dynamic | sm57.webp | sm57.png |
| Ribbon | ribbon.webp | ribbon.png |

The layout crops to the cabinet or microphone body, rather than showing
the full studio backdrop and microphone stands. Aspect ratios are preserved;
the source images remain intact. The Dynamic photo is the supplied visual
reference, not a statement that the photographed microphone is an exact SM57.
The 4x12 High Power and 4x12 British cabinets retain the illustrated cabinet
view; Condenser retains a device illustration. No substitutes were sourced.

Images are embedded through JUCE BinaryData and decoded once, when the
Cabinet / Mic tab is first opened in an editor. No WebP library, external
asset path or image processing on the audio thread is required.
