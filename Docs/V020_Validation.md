# Blues Tone Studio v0.20.0 validation

Baseline: v0.19.0. This release changes presentation and adds read-only motor telemetry; it does not change stored factory settings, audio processing math, parameter IDs, choice values, program IDs, plugin identity or state schema.

## Portable verification

- All 132 factory slots rendered with the same deterministic 4096-sample stereo signal at 48 kHz. Exact byte comparison against the v0.19.0 baseline passed (4,325,376 bytes). SHA-256: `e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e`.
- All previous standalone C++ assertion suites and the original-pedal migration audit passed. The new v0.20.0 suite passed after correcting a 1-pixel rounding discrepancy in partially filled pedal rows. It checks centered rows, normalized picture fitting, microphone mapping, actual independent motor rates/phase, slow/fast/stop transitions at 44.1, 48, 96 and 192 kHz and dormant/legacy telemetry masking.
- Amp panel layout suite: 18 models, 11 photographic assets, common shell and plate inset (except the narrower AC30), non-overlapping controls and source crop bounds over 19,188 window/model combinations. Source top caps and texture sample crops visually inspected. No separate grille or static faceplate is drawn in the full amp view.
- Static UI audit checks printable ASCII application source, removed mode dropdown and pedalboard artwork, rotary artwork embedding and telemetry, previous controls, routing, asset mappings, preset IDs and plugin identity.
- The 26 previously retained original-board migration candidates are not changed. Optional approximation from the saved board requires explicit confirmation. Choosing a tab does not migrate a configuration.

## Windows acceptance (not performed in portable environment)

Extract into a new folder and run build-windows-x64.bat. The Windows JUCE/VST3 target and DAW integration were not compiled or visually tested here.

1. At minimum and maximum plugin size, select all 18 amp models in each Signal Chain. Verify consistent enclosure size, straight side trim, legible controls and proper surrounding Vox panel clearance. Verify power lamp follows chain state and controls still update.
2. Open Global Pedals and Signal Chain Pedals; verify there is no mode dropdown, normal chains default to independent devices, no board background displays, and each partial row is centered. Test drag, standby, remove, adding a second TS808 and pagination.
3. Load archived or imported fixed-pedal configurations. Compare the sound before and after loading; no conversion should occur when opening tabs. If desired, save a copy first and confirm the one-way conversion; reload the saved original to restore it.
4. Select each rotary model and turn it on. Test Slow, Fast, Stop and Custom; verify the corresponding marker/RPM and independent motor behavior in dual mode. Hide/show Guides, drag MIC in enhanced mode and scroll over the handle to change distance; verify that existing numerical control values follow and persist with the preset. In original/legacy models, ensure the enhanced MIC handle is absent.
5. Test mute and inactive states, restore a saved DAW session, automate existing controls and verify actual four-chain stem routing. The rotor images are static illustrative cutaways with animated guide markers, not hardware-verified mechanical renderings.

The synthetic regression is not a listening test or proof of all possible state/automation permutations.
