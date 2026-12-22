# Amplifier photographs - v0.11.0

All eight images were supplied by the user for this plugin. The embedded PNGs preserve the decoded 1344 x 756 WEBP pixels losslessly, checked using ImageMagick absolute-error comparison (zero differing pixels for every file). The source editor composes head-only crops and a live control fascia; the image assets themselves retain the original source pixels.

| Model menu | Uploaded WEBP | Embedded PNG |
|---|---|---|
| Blackface Super | blackface super.webp | blackface_super.png |
| Blackface 15 | vibroverb15.webp | vibroverb15.png |
| Tweed 4x10 | tweed4x.webp | tweed4x.png |
| Boutique Overdrive | dumbo triple s.webp | dumbo_triple_s.png |
| British Major | marsmajor.webp | marsmajor.png |
| Steel String Clean | dumbo triple s.webp | dumbo_triple_s.png |
| Blackface Twin | twinverb.webp | twinverb.png |
| British Club Clean | marscub.webp | marscub.png |
| Steel String Singer #002 | dumbo triple s.webp | dumbo_triple_s.png |
| NAM / generic UI fallback model | generic.webp | generic.png |

CMake embeds these files using JUCE BinaryData. The installed VST3 needs no separate art files, image converter, or WebP runtime. The photo library is decoded on the UI thread and the static, scaled head/plate is cached when the amplifier layout changes. The live numeric controls and power lamp are painted separately. No photo decoding or graphics code runs in the audio callback.

Do not assume that the pictures identify a specific historical amp circuit. The user provided the mapping, and the existing modeled DSP parameters determine which live controls appear. Replacing image pixels does not replace the modeled circuit.
