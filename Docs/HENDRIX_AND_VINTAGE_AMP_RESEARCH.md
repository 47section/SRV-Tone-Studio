# Vintage Blues Tone Studio — Hendrix & vintage amplifier circuit roadmap
Research baseline: v0.20.5 (branding-only); v0.21.0 establishes the artist and reference framework. Proposed DSP expansion: v0.21.1–v0.21.3. December 2026.

## 1. Scope and decision
- Rename the shared VST3/editor and native application to Vintage Blues Tone Studio.
- Research the original Hendrix period (1966–1970); organize the next factory bank under Artists > Jimi Hendrix, separate from Stevie Ray Vaughan and Eric Clapton.
- Corrected request: **Bell & Howell Filmosound 385**, NOT 179. Target the documented US 15 W 08855 6V6 version first. The Sears target is Model 1484 Twin Twelve, chassis 185.11040.
- Retain all 132 existing factory programs, automation IDs, original engine, VST3 identifiers, presets, NAM/IR support, art, state schema and standalone device workflow. This release adds no new models or presets. The following are implementation requirements, not shipped features.
- "Exact circuit" means a specific dated/reference schematic, verified component connectivity and values, independently validated numerical behavior and documented hardware differences. Circuit-derived simulations are not claims of a perfect hardware or record match. Song arrangements and recording processing introduce other variables.

Evidence labels: **D** = documented element (artist/engineer testimony, artifact, or primary circuit document); **P** = plausible era-correct starting configuration; **E** = exploratory approximation where the track/session hardware is unresolved. Evidence applies only to the element named, not the entire preset.

## 2. Hendrix amplifier research and scope

| Priority | Candidate | Reference circuit / DSP changes | Status in v0.20.5 |
|---|---|---|---|
| 1 | Marshall 1959 Super Lead 100, late 1968–70 EL34 | Split cathodes, separate normal/bright input stages and mixing, cathode-follower Marshall tone stack, long-tail phase inverter, four EL34, solid-state rectification and output negative feedback; reference July 1970 Unicord sheet [1] and measured 1969 chassis variation. | Existing vintage Super Lead model is a useful baseline, not established as exact. Append validated revision. MoPOP identifies Hendrix's actual 1969 head [2] at Woodstock and Fillmore. |
| 2 | Marshall JTM45/100 KT66, 1965–66 | Select single-output-transformer 1966 variant; four KT66, shared-cathode preamp, period mixer/bright network, feedback winding and rectification per selected drawing. | Existing JTM45/100; verify and preserve old sound. Add explicit revision if needed. |
| 3 | Marshall JTM100 Black Flag / early 1959 EL34, 1967 | Transitional shared-cathode circuit; early/late mixer values and transformer variants. Use dated photographs/layouts to select one exact version, not a blend of revisions [3,4]. | New distinct circuit; useful for early Experience and Monterey-inspired presets. Specific Monterey head revision remains a historical inference. |
| 4 | Fender Showman / Dual Showman, non-reverb blackface AB763 | Separate normal/vibrato channels, 4 × 6L6GC, solid-state rectifier, optocoupler tremolo and non-reverb dry path. Confirm reference Showman transformer impedance and actual cabinet. | Current Dual Showman **Reverb** is not the same amplifier. Engineer Eddie Kramer recalls Fender Showman for long Electric Ladyland jam Voodoo Chile [5]; speaker count/size in recollection is not a verified specification. |
| 5 | Fender Twin Reverb blackface | Existing clean platform for plausible studio alternates; verify schematic revision and loudspeaker variants before adding a track-specific historical attribution. | Reuse existing model; don't assign without evidence. |
| Later | Sunn 100S/200S or Coliseum family | Research endorsement-era model, schematic and speaker/power platform before choosing any exact circuit. | Defer pending reliable model attribution; do not assume a given tour or recording used it. |

**Component checkpoint for Super Lead:** the July 1970 sheet identifies differentiated cathode/coupling networks (typical bright 2.7 kΩ/0.68 µF, normal 820 Ω/250 µF; verify against actual dated version), distinct channel coupling caps (0.0022/0.022 µF), and a 500 pF treble capacitor; trace slope resistor, bypass caps, feedback tap, filter capacitance and output transformer from exact revision, not from another 1959 schematic. Existing code in DSP/VintageAmps.h uses simplified/estimated stage parameters and cannot simply be relabeled an exact circuit. Use separate revision choices so existing Clapton/SRV presets remain untouched. The museum record verifies venue-level amp use, not every knob setting or speaker.

## 3. Speaker-cabinet plan (not generic EQ presets)

| Priority | Cabinet | Loudspeaker identity and modeling requirements |
|---|---|---|
| P1 | British 4×12 H55, straight | Celestion G12H 55 Hz bass-cone ceramic, 30 W per driver reference, closed cabinet. Manufacturer explicitly associates model with Hendrix [6]. Current Heritage model data are proxy data, not serial-specific vintage measurements. |
| P1 | British 4×12 H55, angled | Same speaker family; separate slant baffle, microphone location and cabinet IR. Single/dual cab operation. |
| P1 | British 4×12 M75 Greenback, early | Celestion G12M 75 Hz ceramic, early 20 W reference [7]. Later 25 W version can be a separate option after measurements. Existing Greenback choice is an approximation and must remain available to old presets. |
| P2 | American 2×15 JBL D130F | Period Fender speaker pairing/reference; model open/closed construction according to selected original cabinet. Audit existing JBL 2×15 and 2×12 rather than silently replacing their responses. Not proof of exact Voodoo Chile speaker complement. |
| P2 | Silvertone Twin Twelve 2×12 | Two period Jensen C12Q 8 Ω ceramic speakers (4 Ω nominal parallel load if confirmed by schematic wiring) [8–10]. Verify piggyback cabinet dimensions, rear opening/storage, baffle construction and original cone codes. |
| P2 | Filmosound conversion 1×12 | Jensen P12Q alnico open-back as a proposed tonal pairing; optional P12R/C12Q variants after reference measurements. Conversion speaker/cabinet varied; not represented as an original 385 factory guitar cabinet. |
| P3 | British 4×12 H75 | G12H 75 Hz ceramic variant; separate measured response from H55. |
| Later | Sunn cabinets, other period JBL and Fender Jensen cabinets | Identify specific speaker and construction by reliable photos/manuals first. |

Capture or lawfully obtain reference impulse responses at defined distances, cone radial points and axes plus near/far room position. Measure electrical complex impedance (speaker resonance, high-frequency inductance, cabinet loading), sensitivity, breakup and power compression; convolve only once when NAM contains a cabinet. Do not infer an individual cone from "Greenback" or use modern data as proof of vintage serial-specific response. No third-party commercial IR/NAM distribution without permission. A measured linear IR and a separately validated reactive load/nonlinear speaker model are complementary. Existing user IR/NAM options remain. Retain dynamic/ribbon/condenser choices and existing XY/depth controls. Show new cabinet-specific artwork in studio/precision views, in the original art style; no unrelated mic art changes.

## 4. Pedals and studio effects

| Priority | Family and period | Exact-circuit plan and implementation |
|---|---|---|
| P1 | Fuzz Face Ge, 1966–67 | Two-transistor PNP germanium topology, period NKT275-type candidate; fit gain/leakage/bias and collector voltage, temperature independent of audio-thread randomness. Pickup/source/loading interaction, guitar volume cleanup, real feedback and fuzz/level pots. Existing Fuzz Face Ge is a preliminary model: verify against actual drawing and an original/reference pedal [11]. Preserve prior variant ID. |
| P1 | Fuzz Face Si, 1968–70 | NPN BC108 reference, with alternate BC109 only after evidence. Two-transistor feedback stage, 9 V bias, input coupling and output loading; nonlinear solve not generic clipper. Dunlop's Hendrix recreation uses BC108 [12]; that supports reference choice, not attribution to every take. Existing silicon fuzz remains untouched. |
| P1 | Roger Mayer Octavia, early 1967 | Early transformer-based octave rectification, diode pair, preceding transistor gain/fuzz and original frequency response. Model octave generation and cleanup rather than a pitch shifter. Mayer confirms Purple Haze solo and Fire [13,14]. Distinguish early ferrite/transformer target from later versions; donor schematic/prototype values need verification. Optional later stage/transformerless variant only when circuit source justified. |
| P1 | Vox Clyde McCoy / V846 wah | Existing selectors: audit early halo-inductor topology, transistor stages, nominal ~500 mH reference, measured Q, pot taper/sweep and guitar/fuzz interaction [15,16]. Retain treadle automation/expression; no automatic envelope unless selected. |
| P1 | Shin-ei/Univox Uni-Vibe, 1969 | Input preamp plus four nonidentical optically modulated phase stages, incandescent lamp dynamics and photocell response/lag. Original chorus mixes dry and shifted signals; vibrato shifted-only. Model speed, intensity, volume and control voltage/treadle sweep. Validate lamp warm-up and asymmetry rather than generic phaser/rotary. Strong historical association with Woodstock and Machine Gun [17,18]. |
| P2 | Studio tape delay, real rotary, plate/room ambience | Use existing rack effects and rotary with period-appropriate settings. If additional tape saturation/flanging necessary, build separately; no pitch-shift substitute for Octavia and no Uni-Vibe substituted for a 1967 studio rotary. |
| Later | Band of Gypsys unusual fuzz variants | Investigate provenance/original circuit, including debated red/white enclosure; no definitive exact circuit claim based on a modern signature product. |

Ordering: guitar → wah → fuzz → optional octave → Uni-Vibe → amplifier → cab/mic → room/tape. Keep all effects reorderable and independently bypassable, including fuzz-first option (pickup loading and wah oscillation are audibly order-dependent). Do not force a historically universal chain. Do not auto-enable TS808/TS9/Timmy/Bluesbreaker/Gladio for original Hendrix performances. Reuse existing stereo mixer/dual chains for layered presets. Ensure both independent repeatable instances and standby/remove behavior work for new pedals. Add controls/IDs rather than repurposing old ones, and extend sequence encoding with a versioned migration that retains old serialized values.

## 5. Artist bank and first 25 proposed song presets
All chains are starting points for **listening and validation**, not definitive track-session settings. H = late 1959 EL34, K = 1966 JTM45/100 KT66, B = early 1967 EL34 Black Flag, F = non-reverb Fender Showman, T = existing Blackface Twin. M = 4×12 G12M-75; H55 = 4×12 G12H-55; J = reference JBL 2×15; Twin = period 2×12 clean alternative. Ge/Si = reference fuzz variants, O = early Octavia, W = Vox wah, V = optical Uni-Vibe. Default guitar profile Strat single-coil; settings calibrated with clean DI and input impedance. Pickup selection and knob settings are adjustable suggested values, not historical claims.

| Era / preset | Proposed starting chain | Evidence for specific element |
|---|---|---|
| 1967 Are You Experienced / Purple Haze — rhythm | Ge → K/B → M | P early Marshall and fuzz family. |
| Purple Haze — octave lead | Ge → O → K/B → M | D Mayer confirms Octavia overdub [13]. Rest P. |
| Fire — rhythm | Ge (moderate) → K/B → M | P. |
| Fire — lead | Ge → O → K/B → M | D Mayer identifies Octavia on song [14]; exact section/settings P. |
| Foxey Lady | Ge → K/B → M | P. Sustain, guitar volume cleanup. |
| Hey Joe — clean/lead | K → M; Ge standby for lead | P; track amp not fixed. |
| Red House — blues | K → M; clean Fender alternate | E track rig; dynamic edge of breakup. |
| Manic Depression | Ge → K/B → M | P. |
| The Wind Cries Mary | K low drive → M; clean T alternate | E exact studio rig. |
| Monterey / Killing Floor (live) | Ge standby → B → dual M | P early head/cab revision; stage-era inspiration. |
| Monterey / Wild Thing (live) | Ge → B → dual M | P; live tone not recording exactness. |
| Axis / Little Wing — clean | K/B or T → M/Twin → studio rotary/room optional | E rotary/amp assignment; no 1969 Uni-Vibe in 1967 patch. |
| Spanish Castle Magic | Ge → B → M | P. |
| Castles Made of Sand — clean | K/B or T → M/Twin; optional tape ambience | E layered studio and effects. |
| Bold as Love — lead | Ge → B → M; optional studio modulation/flange | E exact overdub processing. |
| If 6 Was 9 | Ge → B → M; optional studio processing | P/E. |
| Electric Ladyland / Voodoo Chile (long jam) | F → J; Ge optional; room send | D Kramer Fender Showman recollection [5]; J a candidate, not identified cab. |
| Voodoo Child (Slight Return) | W → Ge or Si → H → H55 | P/E amp, fuzz revision and cab; distinct from long jam. |
| All Along the Watchtower — electric lead | Ge → B/H → M/H55; optional tape delay | E layered recording; no claim electric chain duplicates acoustic layers. |
| Come On (Part One) | Ge → H → H55 | P. |
| Rainy Day, Dream Away | W → T or H → Twin/H55 | E specific studio amp. |
| Woodstock / The Star-Spangled Banner (live) | W → Si → V (selectable) → H → dual H55 | D surviving 1969 amp [2]; stage gear evidence [17]; exact cab/effect engagement E. |
| Band of Gypsys / Machine Gun | W → Si → V → H → dual H55 | D venue-period Super Lead + Uni-Vibe association [2,17,18]; precise fuzz circuitry/settings P/E. |
| Who Knows | Si → H → H55; V standby | P; stage-period association D. |
| Message to Love | W → Si → V → H → H55 | P; official live album [19]. |

Proposed further presets: Power to Love, Hear My Train A Comin' (identify specific recorded version), Stone Free, Freedom (1970 sessions), and additional clean/lead alternates. Use official discography for song/version naming [19,20]. Never import song audio, transcriptions, recordings or album artwork into released files. All current SRV covers, including Voodoo Child, stay under SRV. Build independent preset IDs for Hendrix versions.

## 6. Bell & Howell Filmosound 385 — 08855 6V6 M1 (corrected)
**Target:** US Bell & Howell 385 projector amplifier 08855, nominal 15 W, documented in Bell & Howell 1959 service bulletin [21]; use the 1955 M1 wiring diagram and service manual scans [22,23] as the reference for netlist transcription. A surviving guitar conversion documents 5879, two 12AX7, push-pull 6V6GT pair and 5Y3GT [24]. Annotated schematic distinguishes EL84 variants [25]. Do not equate the 179 to the 385. Drawings/secondary descriptions must be reconciled, and exact reference revision confirmed before implementation.

Signal model boundaries:
- Microphone input adaptation: original input impedance/loading and gain path; document any necessary high-impedance guitar conversion and preserve its reference values. Exclude projector optical pickup and exciter oscillator **from audio path only after tracing coupling and supply loading**. Do not count an oscillator tube as an audio output stage.
- 5879 pentode gain with plate/screen supply, bias and bypass; follow the actual tone/volume network (reported dual-ganged opposed bass/treble tone network — verify pot taper and values against M1).
- Trace each 12AX7 triode's role, phase inverter, feedback topology, coupling, grids, cathodes and load. Distinct 6V6GT push-pull stage with applicable bias and transformer. Explicit 5Y3 rectifier and RC filtering/supply droop; do not borrow a tweed template merely because output tubes match.
- Test tone sweep, volume/input impedance, DC nodes, phase balance, breakup, sag, transients, recovery and output transformer/load behavior.
- UI: **Volume, Tone**, correct microphone input visual, red lamp and two supplied images (exposed tube chassis and close-up two-pot faceplate). Use supplied user artwork; preserve matching faceplate and chassis, uniform panel alignment; no fictitious mid/treble/presence/master controls. Add optional global post-EQ through existing effects, not the original amp.
- Proposed cabinet 1×12 open-back P12Q (alnico) and optional C12Q; reference-specific original projector speaker separate only if identified. Design as guitar conversion, not stock theater speaker claim.
- Add amp as independent selectable model, not a Hendrix preset. Suitable future roots/blues/garage tones and standalone amp-only preset group after validation.

## 7. Sears Silvertone Twin Twelve 1484 — 185.11040
**Reference:** original Sears 1484 chassis drawing [8], corrected schematic/manual [9,10]. Four 12AX7, two 6CG7/6FQ7, two 6L6GC; solid-state rectifier network. Original drawing documents two 12-inch, 8 Ω speaker voice coils. Surviving sets show ceramic Jensen C12Q [26]. Avoid confusing 1484 with 1485 six-speaker or 1483 single-speaker.

Separate input networks and volume/treble/bass for both channels, unique coupling and tone network, phase inverter/driver, output stage feedback/bias, stacked supply rectification per verified drawing; model tremolo oscillator/routing, reverb send, original transducer and short spring characteristics rather than Fender tank approximation. Inspect corrected schematic for original errors and verify power rails versus measurements. Do not equate catalogue "60 W" marketing with measured clean output; determine actual load and onset from reference. Verify channel-specific reverb and tremolo and their controls. Channel selection, standby and power indicators must follow existing safe software semantics; no hardware wiring instructions.

UI: use supplied gray fabric head photo and close-up panel as a matched set; the close-up's control labels distinguish the three effect controls. Both volume/bass/treble groups plus original **Reverb, Speed, Strength**; match interactivity to actual circuit and do not trust the head artwork's differing effect-label order over verified schematic/panel. Add physical-style inputs, lamp and optional footswitch controls; no fictitious master or middle. Cabinet: dedicated Twin Twelve 2×12 C12Q, verify piggyback cabinet construction. Separate amp selection and no weakly sourced Hendrix assignment.

## 8. Implementation sequencing and compatibility gates
1. v0.20.5: branding only, 132 factories and DSP unchanged.
2. v0.21.0 (framework implemented): explicit artist metadata in Source/FactoryArtistCatalog.h, a research-only Jimi Hendrix bank, and the circuit-reference/preset-plan manifests. Source revisions and permanent IDs are retained; none of the planned circuits or songs are yet selectable. Schematic acquisition, netlist audit and measured reference matching remain future gates.
3. v0.21.1: validated Hendrix circuit revisions and speakers; first reusable Ge/Si, wah, Octavia and Uni-Vibe. Real-time circuit coupling where relevant. Existing parameter choices/host automation and numeric values immutable; append revisions, selectors, APVTS IDs, migrations and duplicate pedal slot support. Audit old fixed/modern board modes, no old pedal configurations removed. NAM neutral tone and generic faceplate stay intact.
4. v0.21.2: add Filmosound 385 (08855 6V6) and 1484 (185.11040) with dedicated faceplates, cabinet imagery, controls and circuit validation. Both also selectable in every signal chain.
5. v0.21.3: artist bank after listening and validation; finish 25 presets with evidence tag/notes, level match, input pickup profile, live/studio context. Test stock and user saved projects. Future releases may combine phases when tests pass, not by silent DSP changes.

**Acceptance criteria (engineering targets, subject to quality/availability of hardware data):**
- Verify schematic and pin/node connectivity by independent review; use tube device curves/validated semiconductor data, pot taper and measured transformer model. Document every omitted or estimated component. Compare bench/SPICE DC points, transfer sweeps, harmonic distributions, clipping onset, transient recovery and sag with hardware captures. Initial target ±1 dB averaged small-signal response over 80–5000 Hz and ±10% relevant DC/clip threshold vs same calibrated reference hardware; tighten when feasible; report deviations and actual calibration. Do not claim exactness where originals unavailable.
- Fuzz and wah: check guitar-source loading, volume cleanup, temperature/leakage tolerances, frequency/level-dependent impedance and bypass engagement; Octavia harmonic spectra and picking position; Vibe depth/speed/asymmetry and dry/shifted phase balance. No persistent idle noise, DC, aliasing artifacts or instability.
- Speakers: raw impedance reference and matched IR measurements, compare nearfield and off-axis curves, level-dependent compression. Keep hardware-derived vs approximated cabinet models labeled.
- Sample rates 44.1/48/96/192 kHz, varied host blocks, mono/stereo, four chains, dual cabs, native + VST3; profile worst-case time incl switching; stable no-allocation audio thread. Preserve existing idle behavior and no clipping in default patches.
- Byte-for-byte old factory render baseline prior to each addition; compare baseline old state fixtures, restored existing automation, program index mapping, all 132 existing factory IDs and user-preset paths. Do not alter old tone when adding new options. Run native WASAPI/ASIO and DAW install/session recall on Windows. Level-match blind audition against rights-cleared reference rigs and record uncertainty. A single NAM capture cannot validate all knobs.
- Visual: use attached 385/1484 reference artwork only for the new models; consistent amplifier shell/faceplate alignment, no split tolex, high quality cabinet images; test both home summary and detailed amplifier, studio and precision cabinet views.
- Acknowledge record tone varies with instrument, pickup, guitar-volume settings, speaker/cone revision, room, mic and engineer processing. Preset titles are descriptive inspiration, not endorsement.

## 9. Artist roadmap (proposed research order, not ranking of musicians)
| Order | Artist / reference period | First songs to investigate | Why prioritize / circuit hypotheses to verify |
|---|---|---|---|
| 1 | Robin Trower, 1973–79 | Bridge of Sighs; Day of the Eagle; Too Rolling Stoned | Excellent reuse of Hendrix-era Strat/Marshall/Uni-Vibe; research year-specific rigs, driven Marshall and optical vibe [27]. |
| 2 | Peter Green, 1966–70 | Need Your Love So Bad; Albatross; Black Magic Woman | British blues cleans, sustain, period amp choices, middle-pickup phase cancellation; validate guitar/pickup interaction. |
| 3 | Freddie King, 1960–76 | Hide Away; Have You Ever Loved a Woman; Going Down | Texas/Chicago blues, early guitar and small/large American amp revisions, later higher gain. |
| 4 | Albert King, 1960s–70s | Born Under a Bad Sign; Crosscut Saw; Blues Power | High-headroom, hard attack; investigate Acoustic solid-state, Fender and speaker configurations chronologically. |
| 5 | B.B. King, 1950s–79 | Sweet Little Angel; Everyday I Have the Blues; The Thrill Is Gone | Clean/dynamic blues; research period Fender and later Lab Series L5 solid-state separately. |
| 6 | Rory Gallagher, 1968–79 | Bullfrog Blues; Tattoo'd Lady; A Million Miles Away | Vintage British combos and boost/drive tonal targets; investigate AC30, Rangemaster and later rigs. |
| 7 | Johnny Winter, 1968–79 | Be Careful with a Fool; Mean Town Blues; Rock and Roll, Hoochie Koo | High-headroom aggressive blues and slide; research specific high-power amplifier/speaker combinations. |
| 8 | Jeff Beck, 1966–76 | Beck's Bolero; I Ain't Superstitious; Cause We've Ended as Lovers | Yardbirds/Truth-era fuzz, British amp and guitar dynamics, later fusion contrasts. |
| 9 | Buddy Guy, 1958–79 | Stone Crazy; First Time I Met the Blues; Let Me Love You Baby | Chicago electric blues, dynamic clean-to-breakup, guitar and studio amplifier evidence. |
| 10 | Duane Allman, 1969–71 | In Memory of Elizabeth Reed; Statesboro Blues; Dreams | British stack/slide interplay; separate Duane vs Dickey channels, studio/live evidence. |
| 11 | Paul Kossoff / Free, 1968–73 | All Right Now; Fire and Water; Mr. Big | British high-power amplifier breakup, Les Paul, cabinet/speaker revision validation. |
| 12 | Albert Collins, 1960s–79 | Frosty; Thaw-Out; Ice Pick | Bright clean/edge-of-breakup; investigate high-power Fender, tuning/pickup/attack. |
| 13 | Muddy Waters, 1950s–77 | Hoochie Coochie Man; Mannish Boy; Rollin' Stone | Foundational Chicago blues, smaller amps and recording/mic context; not all recordings electric lead setups. |
| 14 | Otis Rush / Magic Sam (separate artists) | I Can't Quit You Baby; All Your Love; Sweet Home Chicago | West Side Chicago blues; separate track/artist evidence and early tube circuits. |
| 15 | Billy Gibbons / ZZ Top, 1970–79 | La Grange; Blue Jean Blues; Just Got Paid | Texas blues rock, small amp vs British stack, overdub/slide research; no assumptions from later rigs. |
| Later | Elmore James, T-Bone Walker, Mike Bloomfield, Dickey Betts, Jimmy Page, Alvin Lee, Gary Moore (1970s only initially) | Individual era-specific song lists | Expand stylistic and circuit variety after the core release. |

Trower is the most efficient next implementation after Hendrix; Kings and Green would diversify the product toward classic electric blues instead of making it primarily rock. All gear associations in this roadmap are hypotheses for research unless explicitly sourced.

## 10. Reference dossier
Primary sources and contemporary-manufacturer data are prioritized; surviving examples and secondary circuit analyses corroborate, not replace, exact hardware data. Several historical scans are archived as service manuals; acquire the actual legible drawings and validate them before coding. Links identify sources, not redistribution permission.

1. Marshall/Unicord, [1959 circuit drawings, including July 1970](https://schematicheaven.net/marshallamps/jmp_superlead_100w_1959.pdf#page=3).
2. Museum of Pop Culture, [1969 Marshall Super Lead amplifier owned by Jimi Hendrix](https://mopop.emuseum.com/objects/100504/marshall-super-lead-amplifier-formerly-owned-by-jimi-hendrix).
3. [Marshall Super 100, 1965–1967 revision history](https://roef.folk.ntnu.no/JTM100.htm).
4. Reverb, [Early Marshall history](https://reverb.com/news/a-history-of-marshall-amps-the-early-years).
5. Eddie Kramer interview, [A Conversation With Eddie Kramer](https://ca.billboard.com/fyi/conversation-eddie-kramer) (recalls the long Winwood/Casady jam; the interview uses the similar song title and inconsistent spoken driver dimensions).
6. Celestion, [G12H 55 specifications](https://celestion.com/product/heritage-series-g12h55/) and [Hendrix historical association](https://celestion.com/our-news/celestion-debuts-the-heritage-g12h-55hz-impulse-responses/).
7. Celestion, [Heritage G12M specifications](https://celestion.com/product/heritage-series-g12m/).
8. Sears, [1484 original chassis schematic archive](https://el34world.com/charts/Schematics/Files/Silvertone/Silvertone.pdf#page=7).
9. Silvertone World, [1484 corrected schematic notes](https://www.silvertoneworld.net/amplifiers/1484/1484_schematic.html).
10. [Reproduced owner's manual and corrected drawing](https://img1.wsimg.com/blobby/go/1ea1afec-65fc-4884-8a57-feba2037cbeb/downloads/Sears_Silvertone_1484_Twin_Twelve_REPRODUCTION.pdf#page=4).
11. [Germanium Fuzz Face circuit bias analysis](https://electrosmash.mas-effects.com/germanium-fuzz).
12. Dunlop, [Hendrix silicon Fuzz Face BC108](https://www.jimdunlop.com/jimi-hendrix-fuzz-face-distortion/).
13. Roger Mayer, [firsthand history of Octavia on Purple Haze](https://www.roger-mayer.co.uk/history.htm).
14. Roger Mayer, [Octavia historical and circuit development](https://www.roger-mayer.co.uk/vision_octavia.htm); Sound on Sound [early Octavia](https://www.soundonsound.com/reviews/roger-mayer-purple-haze-octavia).
15. VOX, [V846 schematic archive](https://www.voxshowroom.com/ct/schematics/V846.pdf#page=1).
16. Vox Showroom, [vintage inductor variants](https://voxshowroom.com/us/misc/V846_Vintage.html).
17. [Hendrix Woodstock gear](https://www.groundguitar.com/tone-breakdown/jimi-hendrix-woodstock-gear/) and [Uni-Vibe history](https://www.groundguitar.com/jimi-hendrix-gear/jimi-hendrixs-shin-ei-univox-uni-vibe/). Secondary historical analysis.
18. [Shin-Ei Uni-Vibe circuit optical principle](https://catalinbread.com/blogs/catalinbread-cabinet/shin-ei-uni-vibe); [Shin-ei](https://shin-ei.com/).
19. Experience Hendrix, [Band of Gypsys album history](https://www.jimihendrix.com/music/band-gypsys/).
20. Experience Hendrix, [Axis: Bold As Love](https://www.jimihendrix.com/es/music/axis-bold-as-love/).
21. Bell & Howell, [service bulletin A-59-31, 08855 385 amplifier](https://www.film-tech.com/warehouse/manuals/BHSERVSCHE.pdf#page=6).
22. Bell & Howell, [Filmosound wiring diagrams archive](https://phsc.ca/repair/Bell-Howell/bh_projector_filmosound-wiring_diagram.pdf#page=144) (verify M1 scan and its date).
23. Bell & Howell, [384/385/398/399 service manual archive](https://www.film-tech.com/warehouse/manuals/BH384385398399.pdf#page=32).
24. [Surviving 385 6V6 conversion description](https://www.gbase.com/gear/bell-howell-filmosound-385-projector-amplifier-1955) (secondary, not stock-circuit authority).
25. [Secondary 385 schematic redraw and variant discussion](https://vero-p2p.blogspot.com/2025/09/bell-howell-model-385-clean-schematic.html) (verify values against original manufacturer drawing).
26. [Surviving 1963 Silvertone with C12Q pair](https://2kool4skool.com/guitar-bass/amplifiers/electric-guitar-amplifiers/guitar-amplifier-heads/tube-guitar-amplifier-heads/1963-silvertone-1484-twin-twelve-tube-amplifier-head-and-2x12-cab-with-original-jensen-c12q-c7506-2-speakers/).
27. Guitar World, [Robin Trower Bridge of Sighs rig research](https://www.guitarworld.com/features/the-secrets-behind-robin-trowers-guitar-tone-on-bridge-of-sighs).

Open questions before implementation: confirm stock 385 M1 scan legibility, component values and exact 6V6 conversion reference; obtain rights-cleared cabinet captures and original pedal reference traces; resolve precise early Marshall revision; determine hardware references for Octavia and Uni-Vibe with component tolerances. These uncertainties do not prevent the branding update but prevent any claim of verified exact hardware matching.
