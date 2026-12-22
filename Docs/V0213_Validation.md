# Vintage Blues Tone Studio — v0.21.3
## Release scope — Windows x64 standalone and VST3 source

Both targets compile the same shared editor, processor, DSP and embedded assets. The separate native desktop target retains ASIO by default (a separately installed manufacturer driver is necessary), WASAPI, saved sessions, initial monitor mute, and the hardware-free --self-test. VST3 preserves its previous bundle ID, manufacturer and plugin codes; the DAW provides audio-device management. There are no new automation parameter IDs or state-schema changes in v0.21.3.

### Amplifier artwork

| Model | Change |
|---|---|
| Bell & Howell Filmosound 385 | User-reference-based isolated exposed chassis with a real alpha channel; natural proportions and a smaller integrated dark rectangle. Separate live Tone and Volume knobs (in the supplied order), power lamp on the right, actual control values, no opaque rectangular background shadow. |
| Silvertone 1484 Twin Twelve | User-reference-based isolated front view with straight sides, restrained top perspective, matched gray fabric across the entire enclosure, reduced silver live-panel height, nine live knobs, channel/input selection and pilot lamp. The lower dark band remains part of the photographic enclosure. |

The editable shell images are 1360 x 725 and 1540 x 519 RGBA PNGs. Both have transparent corners and an actual alpha channel; the user-supplied full reference photos and close-up overview-panel artwork are preserved. The layout respects their intrinsic aspect ratios and registers the software panel inside the photographic opening, limiting controls to the space provided. Other amplifier shells and parameters are unchanged. The replacement cutouts are artistic edits from the supplied references, not documentary photographs of particular original chassis. No physical hardware behavior is inferred from the images.

### Hendrix artist bank

25 playable independent tone estimates have been appended, leaving all 132 existing host program positions and stable IDs intact. Current total: 157 (98 primary plus 59 archived originals). New zero-based host slots 132 through 156 have permanent IDs 133 through 157. The startup preset dropdown still opens blank. Menu groups:

- Are You Experienced — 9 tones
- Monterey 1967 — 2 tones
- Axis: Bold as Love — 5 tones
- Electric Ladyland — 5 tones (long Voodoo Chile and Voodoo Child (Slight Return) are separate)
- Woodstock 1969 — 1 tone
- Band of Gypsys — 3 tones

The full song-by-song reference mapping and evidence distinctions are in HendrixPresetPlan.json and CircuitReferenceManifest.json. The bank reuses period-specific early KT66 / Black Flag EL34 / later Super Lead models and Showman, plus an existing AB763 Twin for the Rainy Day estimate. The guitar, mic, speaker-family, wah, germanium/silicon Fuzz Face, transformer Octavia, optical vibe, room and echo choices are plausible playable arrangements, not verified original settings. Cabinet photographs are reused family-art proxies; these are reduced-order DSP speaker/enclosure models, not measured speaker-specific IRs. The original Filmosound and Silvertone circuit-informed prototypes remain unchanged and are not verified exact hardware replicas.

Five new preset faders were reduced after a synthetic response comparison to prevent excessive level variation. The reused AB763 Twin's startup bias transient was observed on silent input during testing. Only the new Rainy Day preset sets the existing editable -82 dBFS pre-cabinet idle gate; no old preset or engine was modified. Original amp/cab/pedal algorithm limitations remain, and guitar volume/pickup behavior must be assessed in a listening session. The optical vibe remains in its existing fixed final preamp position.

### Portable verification

- New Hendrix regression: 25 programs x 4 sample rates (44.1, 48, 96, 192 kHz), each at nominal input, 3x elevated input, and silent input; 127- and 512-sample processing blocks. All 100 cases passed. Nominal RMS from 0.03370 to 0.10357 linear full scale; nominal maximum peak 0.41642; elevated maximum peak 0.63540; largest silent-input RMS less than 8e-11. Synthetic 0.10-second stimuli are not listening tests or a proof of hardware accuracy.
- New panel layout checks cover 1132, 1332 and 1532 px widths and 350–717 px heights; containment, aspect ratio, switch space, physical plates and knob cells pass. The actual Windows JUCE GUI still needs visual and mouse validation.
- Original 132 programs: final 4,325,376-byte render bit-identical to v0.21.2 (SHA-256 e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e). Full 157-program render: 5,144,576 bytes, SHA-256 e41c7aff56e81dc0d5358579f2bd0a22fe32aa3808ca504366c0156198d05d51.
- Existing factory program audio compatibility checked with the original 4096-sample 48 kHz stereo stimulus; existing parameter and target wiring checked by source audits. Prior program IDs preserved, new presets independently selectable.
- All 35 portable C++ test programs (including the prior migration audit and the new 100-case test), and all seven Python source audits, passed.
- Source audits check both Windows target paths, ASIO default, source and asset bindings, file hashes and RGBA PNG headers; no new parameters.
- Actual Windows VST3 and native executable compilation, DAW restoration and ASIO device performance are not established in this Linux environment. No Windows binaries or installer are included.

### Windows acceptance

1. Extract the archive into a fresh directory, keep v0.21.2 and your custom presets backed up. Close the running application and DAW.
2. Run build-native-windows-x64.bat, and independently run build-windows-x64.bat. Each runs the portable CTest suite; the native script also runs the native executable's hardware-free --self-test.
3. Launch dist-native/Vintage Blues Tone Studio Standalone.exe. Select the proper vendor ASIO input/output and start at a safe monitor volume. Confirm v0.21.3 and a blank startup preset dropdown.
4. In each signal chain, select Filmosound 385 and Silvertone 1484. Confirm background is unobtrusive, sides straight, no stretching, all knobs, selectors and power lamp align, and all controls work. Resize the window and navigate away/back to verify persistence.
5. Select the Jimi Hendrix artist and browse all six groups. Check Purple Haze lead, Little Wing clean, Voodoo Child (Slight Return), Voodoo Chile (long jam), Rainy Day and Machine Gun. Move manual wah, switch effects into standby, and check the optical vibe and amplifier/cabinet selections. Listen for idle noise, headroom, dynamic feel and compare with reference tracks or NAM captures.
6. Back up the installed plugin and copy the entire dist/Vintage Blues Tone Studio.vst3 bundle into the DAW's scanned VST3 folder, avoiding duplicate plugin identities. Rescan and open a copy of an existing session. Check the same artwork and preset tests, old sessions/preset favorites, automation and existing stem routing.
