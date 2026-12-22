# v0.20.1 full photographic enclosures
Original generated photographic renditions based on the user's amplifier photographs. Three contact sheets were generated, each with three blank full-head enclosures. Each crop includes the whole handle, top, continuous covering, corners and lower edge, normalized as a single 1200 x 357 PNG. The original reference photos remain in the parent directory for overview artwork and provenance. No static knobs, switches, lamps or markings appear inside the blank head face. These are illustrative renditions, not exact manufacturer photographs.

| Shell | Models |
| --- | --- |
| blackface_shell | Blackface Super, Blackface 15 |
| twin_shell | Blackface Twin, Dual Showman Reverb, Blackface/Silverface Champ |
| tweed_shell | Tweed 4x10, Champ 5F1 |
| boutique_shell | Boutique Overdrive, Steel String Clean, Steel String Singer #002 |
| major_shell | British Major, Bluesbreaker 1962, JTM45/100 KT66, Super Lead 100 EL34 |
| club_shell | British Club Clean |
| generic_shell | NAM Capture |
| hd130_shell | HD-130 Reverb |
| ac30_shell | AC30 Top Boost |

The source photos have different overall proportions, so the entire crop is normalized rather than stretching only selected portions of the covering. No tiled or independently scaled tolex strips are drawn. The v0.20.2 standard control faceplate remains opaque, inset 5% (minimum 56 logical pixels) from both sides for every model including AC30. At the maximum 1200 x 357 layout its bounds are x=60..1140 and y=124..298. This shared safe rectangle was visually verified on all nine shell images. In that historical layout all models used the same live plate height, hardware knob scale and chassis envelope. See Docs/Amp_Faceplate_Alignment.png for a registration proof (not a JUCE screenshot).

## v0.21.6 layout

The existing full shell files are unchanged. The live layout now uses model-specific preferred chassis widths, undistorted source-image aspect ratios and model-specific safe areas. The Filmosound control geometry (70 x 43 logical pixels including the value field) is shared across all 24 views. Standard plates are 84 logical pixels tall; Filmosound retains its existing reference panel. See Docs/V0216_Amp_Proportions.png for a representative layout proof.

## v0.21.7 artwork

The old normalized RGB sources are preserved for provenance only; new artwork in Registered/ comprises 15 original generated transparent PNG head cutouts, along with the two prior RGBA user-reference Filmosound and Silvertone shells. The active source mapping and conservative face rectangles are defined in Source/AmpPanelLayout.h; each is tested against its RGBA asset. The image's actual blank control plate is used directly, no inset overlay or shadow rectangle. See Docs/V0217_Amplifier_Research_and_Registration.md.
