# Blues Tone Studio v0.16.0

## Image mapping

The seven uploaded WEBP files were decoded into RGB PNG images without retouching or changing aspect ratio. All are 2048 x 256. The binary-data target embeds these new photographs.

| Photograph | Lane summary models |
|---|---|
| blackface super panel.webp | Blackface Super |
| vibroverb 15 panel.webp | Blackface 15 |
| ftwin panel.webp | Blackface Twin |
| dumbo sss panel.webp | Boutique Overdrive, Steel String Clean, Steel String Singer #002 |
| marsmajor panel.webp | British Major |
| marscub panel.webp | British Club Clean |
| mars bluesbreaker panel.webp | Bluesbreaker 1962 (KT66 circuit) |
| Existing amp art (crop) | Tweed 4x10, NAM generic |

These are small static faceplate photographs, not a second set of editable amp controls. Power-off overlays the lens rather than applying a low-opacity shadow to the entire photo. The full amp tab has actual automated controls on the brass replacement plate, with the earlier British tolex shell. The new full amp selection is visible on all four lanes.

## Circuit reference and limitations

Target: early JTM45/1962 bass/lead KT66 2x12 tremolo combo family, not the later reissue and not a claim to model a specific serial-numbered Clapton amp. Early original amps differ in parts, transformers and speakers.

Sources consulted:
- Dr.Tube, Marshall JTM45 schematics and historical series descriptions: https://www.drtube.com/marshall-jtm45/ . The index identifies the 1962 tremolo combo and the early 270k versus later 470k mixing resistors. Its linked original schematic (https://www.drtube.com/schematics/marshall/jtm45tr.gif) was unavailable to the research tool, so individual values below are based on the analysis source and cross-checked with the JTM45 schematic.
- Swell Amps Bench, early KT66 tremolo combo schematic analysis: https://bench.swellamps.com/preamp-tremolo-kt66-1964/ . This source identifies the shared cathode, early channel mixer, follower, tone and presence networks, tremolo shunt and KT66/rectifier arrangement. It explicitly treats some uncertain values, including the bright mixing capacitor, as estimates.
- Mark Huss, JTM45 Classic II drawing (related reference, not a 1962 tremolo drawing): https://mhuss.com/amps/JTM45/JTM45Classic2b.pdf . Confirms characteristic 56k slope, 270p treble branch, 270k mixer, 25k mid/1M bass/250k treble controls, and 27k feedback; 6k6 transformer connection is one reference variant. Its 22n caps are close to the 20n markings of the selected tremolo reference.

| Stage | Component/topology reference | Implemented |
|---|---|---|
| Input | 1M grid leak, two 68k input resistors, 34k effective high jack / 68k low, low jack -6 dB | Six selectable high/low/bridged routing modes; topology-aware pickup loading, effective Miller LP |
| V1 | Two 12AX7 halves; 100k plates, shared 820 ohm / 250uF cathode | Analytic triode plate load-line and shared dynamic cathode state |
| Volume/mixing | Two 1M pots, 100p bright bypass (switchable), 270k mixing resistors, estimated 500p bright mixing bypass | Two actual volumes, approximate frequency-dependent passive mixing/loading; no exact multi-node solution for volume mixer |
| Tremolo | Normal-channel shunt, 10k, 50k intensity pot, 0.1uF coupling, phase-shift oscillator | Normal-channel variable AC shunt with approximated oscillator and depth transfer, not component-level oscillator or transistor law |
| V3 | 100k plate, unbypassed 820 ohm cathode, direct-coupled 100k follower | Nonlinear plate/cathode solve and loaded follower; effective 600-ohm source for stack |
| TMB | 56k slope, 270p treble, 20n bass/mid, 250k treble, 1M bass, 25k mid with cap attached to wiper, 1M load | Seven-node conductance matrix including split mid and treble pot segments; trapezoidal capacitor history, independently checked against complex AC solve |
| PI/presence | 82k/100k plates, 10k tail, 27k feedback, 5k presence / 0.1uF | Reduced-order long-tail-pair and frequency-dependent negative feedback; no exact coupled PI or output transformer solve |
| Power/supply | Fixed bias KT66 pair, 220k/100n grid circuits, 470-ohm screen elements, GZ34 and 32uF reservoir | Reduced-order push-pull current law, grid-charge recovery, dynamic reservoir sag and screen droop; no measured tube curves, magnetic hysteresis or rectifier ripple |

Calibration of the assumed DI voltage scale, transformer's actual load, KT66 curves and speaker impedance, along with actual 1960s capture/measurement comparisons, is required to establish exact circuit/hardware tone matching. The 6k6 transformer primary is documented as reference information only; no claim that physical transformer impedance is directly solved. The output trim, sag trim and bias trim are virtual options above the amp. Speaker chain remains independently selectable; no new British 2x12 cabinet simulation is bundled.

## Compatibility and verification

The new model has per-lane circuit IDs appended at the very end of the host parameter layout. The old eight-way ampModel range remains unchanged, with British Club Clean (index 7) used as fallback if the independent circuit selector is disengaged. NAM overrides the circuit while an external amp is active. User preset directory, extension and factory program IDs are retained. State schema 13 accepts schemas 2–13 and reconstructs missing new values from defaults (new model disabled by default). Older versions need the original schema-12 project backup.

The supplied portable regression tests cover nonlinear response, input routing/load, tremolo behavior, all new and old IDs, layout, and the independent complex AC verification of the passive stack. See V016_TEST_LOG.txt for exact results and separate isolated benchmark. Native Windows x64 compilation, font/display scaling, APVTS attachment behavior and REAPER/session restore must still be verified on Windows. Linux four-lane test is not a guarantee of real-time operation on another machine; ASIO buffer size, sample rate, GUI activity, NAM and IR workload affect performance.

## Recovery completion

The prior timed-out work had completed implementation but not the final archived test log or release package. All 19 portable C++ test suites, source audit, seven image pixel comparisons, and 77-tone audio hash comparison were rerun successfully. Three isolated four-lane runs were recorded rather than selecting the fastest one; average processing was approximately 0.51–0.55 seconds per second of audio at 48 kHz. Peak block times varied and sometimes exceeded the 128-sample deadline. Use a larger ASIO buffer initially and validate actual deadline behavior in REAPER. See V016_TEST_LOG.txt.
