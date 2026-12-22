# Additional Tone Lane pedals - circuit-derived models
## v0.17.0

These are independent, original C++ reduced-order emulations informed by public circuit documentation. They are NOT full transistor-level SPICE models or measured clones of original hardware. Circuit references provide topology and component values; the RC sections use equivalent one-pole stages and simplified loading, idealized op amps with finite rails, and a safeguarded numerical diode-current solver. Pot taper, unit tolerances, op amp slew/noise, interacting tone networks, diode matching, physical output loading and rail behaviour still require full nodal modeling and validation. The model uses the existing 4x-oversampled pedal path. Existing TS models are untouched.

| Pedal | Public circuit reference and implemented elements | Live user controls |
|---|---|---|
| Bluesbreaker OD (original black box) | General Guitar Gadgets stock revision, 4.7k/3.3k, 47p feedback, 100k gain, 220k feedback, two opposing series 1N4148 pairs, 25k tone and 100k volume. Separate drive and clipping op amp stages; reduced loaded RC output filtering. | Gain, Tone, Volume |
| Timmy V2 | Timmy V2 topology described by Aion FX Termina reference (modifications removed or approximated): 510k/39n input, 3.3k clipping leg, 1M gain, bass cut before clipping, treble cut after clipping, 10k/2.2n second stage and three diode selection modes. | Gain, Volume, Bass cut, Treble cut, Clipping: Open (two series each), Symmetric (one each), Asymmetric (two/one). Unlike conventional EQ, clockwise means cut. |
| Gladio SC | PedalPCB Scenario published trace referenced by Dirtbox Layouts; 47n input, 500k gain, 33n/27p frequency-shaping components, JRC4558/TL072-family nominal op amp rail limits, 1N4148 compression model, parallel buffered dry/dirty paths, 5k tone, 25k Clean, 10k output. Multistage eight-op-amp topology is simplified into reduced equivalent stages; internal bass trim fixed to nominal midpoint, not separately exposed. The exact production circuit and internal loading are not independently verified. | Gain, Volume, Tone, Clean, Compression: Open/Comp. Clean is additive parallel path, not a wet/dry gain reduction. |

References (link only, no third-party schematic artwork or code redistributed):
- https://generalguitargadgets.com/pdf/ggg_mbb_orig_sc.pdf (stock Bluesbreaker; also notes an alternate 27k/33k/10p factory revision, not modeled here).
- https://aionfx.com/app/files/docs/termina_documentation.pdf (Timmy V2-based project; stock 3.3k, see build notes and schematic, revision distinctions).
- https://docs.pedalpcb.com/project/Scenario-PedalPCB.pdf (Scenario build reference, revised 2024-01-16).
- https://dirtboxlayouts.blogspot.com/2024/02/cornerstone-gladio-sc.html (identifies Scenario circuit as Gladio SC-style community trace).
- https://www.cornerstonemusicgear.com/product/gladio-sc/ (manufacturer verifies parallel dry signal, compression toggle, four external controls).

## Compatibility and use

- Lane A-D only. Within Pedals choose Independent pedals, select Add pedal, choose the device. Switch on or standby, reorder using drag or arrows, use Remove to uninstall. New pedals use existing user-supplied enclosure photos and live controls. No fixed control order imposed on entire board.
- 72 append-only parameters (18 per lane); total 811. Global board remains ten devices and retains its original parameter layout. The original masks and factoradic rank are unchanged; extra mask 0-7 and mixed-radix rank 0-1715 allow all 13! orders with two exactly representable automation values. Zero new fields preserve the old routing. Schema 14 reads schemas 2-14.
- No new drive pedal is auto-installed in any of the 95 factory presets. Earlier preset and user sessions default to uninstalled. These three modern pedals were not in Clapton's 1960s-1970s rigs.
- For actual accuracy, capture dry DI and effect output with controlled impedance and levels, compare swept-sine small-signal transfer curves, stepped input THD, transient envelope, passband/phase, bypass, pot settings and clipping transitions across sample rates. Use matched model revisions. Revisit RC approximations with nodal solver and reference traces before labeling an emulation "exact."
