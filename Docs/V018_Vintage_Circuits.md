# Blues Tone Studio v0.18.0 — Vintage circuit expansion

## Scope and fidelity

New models are optional **schematic-informed reduced-order simulations**, not NAM captures, full SPICE/netlist solvers, or measured replicas of specific artist-owned units. The circuit families have distinct signal paths, nominal component values, nonlinearities, feedback, tone circuitry, and output stages. Component tolerances, transformer magnetics, interelectrode capacitances, tube matching, power supply interactions, exact speaker impulse/phase responses, and original studio recording chains have not been measured. No claim of track-exact matching is made. Period presets are audition starting points; artist attribution is era-level unless independently documented.

All v0.17.1 amp/cab/pedal IDs and factory program IDs remain available. The old rotary simulation is selectable as Original. New circuit, cabinet and pedal parameters are appended after the previous host layout. State schema 16 accepts schemas 2–15, with new parameters defaulting to legacy mode. Preserve the previous source and back up DAW projects; older versions cannot open state schema 16.

## 1. Amplifier families

| Menu item | Nominal circuit/reference family | Model implementation | Suggested cabinet |
|---|---|---|---|
| JTM45/100 KT66 | 1966 shared-cathode JTM100, KT66, solid-state rectification | Two input channels, shared first-stage cathode current, 270k mixing, 100p bright cap, 56k/270p British tone network, negative feedback and KT66-inspired push-pull transfer | British 4x12 Greenback |
| Champ 5F1 | Tweed 5F1 | Two 12AX7 stages, no tone stack, coupling caps, feedback, single-ended cathode biased 6V6-inspired transfer and small supply reservoir | American 1x8 Tweed |
| HD-130 Reverb | 1970s Music Man early 12AX7 phase-inverter / 6CA7 family | Active solid-state EQ and bounded slew, 12AX7-type nonlinear PI, 6CA7-inspired push-pull stage, estimated reduced-rail power option | JBL 2x12 open-back |
| AC30 Top Boost | Early Jennings Top Boost family | Normal/Top Boost and jumped inputs, 100k/50p Top Boost-inspired network, fixed mid, cathode follower, no output feedback, cathode-biased EL84-inspired output transfer and phase-cut filtering | British 2x12 Alnico |
| Dual Showman Reverb | 1968-era high-power blackface/silverface Fender reverb family | Fender passive stack, bright cap, feedback and 6L6-inspired clean push-pull transfer; spring reverb available as separate effect, not a fully integrated original tank/driver recovery topology | JBL 2x15 |
| Super Lead 100 EL34 | Later 1959 split-cathode JMP | Independent first-stage cathodes, 470k mixing, 4700p bright cap, 33k/500p network, EL34-inspired push-pull output | 4x12 British (existing) |
| Blackface / Silverface Champ | AA764 family | Fender-style passive stack and single-ended cathode-biased 6V6 transfer; virtual power trim | American 1x8 Blackface |

The British three-capacitor stack uses a precomputed linear nodal system with trapezoidal capacitor histories, reconfigured at block boundaries. The signal stage models use the existing nonlinear triode load-line solver. Output devices and supply effects use compact current-transfer approximations. The solid-state HD-130 EQ and AC30 Cut are approximations rather than complete original networks. The 130W/65W switch changes model output headroom and level; not a literal circuit voltage measurement.

**Controls**: High/Low, channel routing, Normal volume where relevant, brightness where relevant, power mode on the HD-130, and existing virtual output/sag/bias and idle gate. On the AC30, Cut darkens the output; the Normal channel does not traverse the Top Boost EQ. Choose cabinets manually if building a rig from scratch: selecting an amp does not silently replace an existing cabinet/IR. Presets have recommended cabinet pairs preselected.

### Schematic and background references

- JTM45/100 development history and family circuits: https://roef.folk.ntnu.no/JTM100.html
- Marshall 1959 Super Lead 100W drawing: https://schematicheaven.net/marshallamps/jmp_superlead_100w_1959.pdf
- Fender 5F1 factory schematic: https://www.prowessamplifiers.com/schematics/fender/champ_5f1_schem.pdf
- Music Man HD-130 manual and schematic: https://musicmanamps.net/sites/default/files/docs/HD130_Manual.pdf
- Vox Jennings schematics (different AC30 revisions): https://www.drtube.com/vox/
- Fender AA764 Champ drawing: https://schematicheaven.net/fenderamps/champ_aa764_schem.pdf
- Dual Showman Reverb revision background: https://mojotone.com/blogs/fender-field-guide/fender-silverface-dual-showman-reverb

These are circuit reference links, not proof of artist-specific equipment on a particular take. The nominal component sets and state equations are inspectable in DSP/VintageAmps.h. No schematic images or external third-party impulse responses are distributed.

## 2. Cabinets

Six selectable native cabinet profiles join the existing 4x12 British and other cabinet models. Each profile has different low-frequency resonance/Q, cone resonance/Q, high-frequency rolloff and warmth; both mic slots retain the previous x/y/distance/type mapping. The six new transparent cabinet images are original generated artwork with calibrated face bounds for Studio; Precision uses the same photographs. Cabinet acoustics are modeled filters (not measured Greenback, JBL, or Alnico IRs). Load your own measured IR on Cabinet A/B for more accurate speaker matching.

## 3. Period lane pedals

Open Lane Pedals -> Independent pedals -> Add pedal. Named entries coexist with original Wah, Germanium fuzz and Clean boost. The Circuit selector can change an installed pedal's variant. Each family has up to two independent instances, with its own on/standby, variant and controls; remove is still separate. The two instances may be different variants.

| Pedal | Circuit mechanism | Notes |
|---|---|---|
| Clyde McCoy / V846 wah | Nominal 500mH inductor, effective capacitive resonator, treadle and two nonlinear transistor stages, differing sweep/damping | Manual or envelope control, separate selectable voicings |
| Vintage Cry Baby | Same inductor-based modeling framework, independent sweep/Q and loss constants | Late-1970s-style variation, not a measured vintage unit |
| Dallas Rangemaster | OC44-inspired common-emitter stage, input/output coupling, low input impedance and emitter response | Optional; Beano use unconfirmed |
| Fuzz Face Ge | Two germanium-inspired BJT stages, coupling, feedback and emitter network | Low pickup loading |
| Tone Bender MkII | Additional third common-emitter stage; independent coupling and response | Optional classic British fuzz, not an assertion that Clapton used it on a named song |

The equations are in DSP/VintagePedals.h. Wah effective capacitance and damping are fitted engineering estimates; the complete two-transistor feedback netlist is not directly solved. Germanium stages use a bounded iterative current/load-line solver; leakage, temperature and unit-to-unit transistor gain variation are not calibrated. Pickup loading is nominal and uses the existing input-impedance model. The Global Pedals rack remains unchanged; period variants are Lane Pedals only.

Reference: Vox V846 circuit diagram https://www.voxshowroom.com/ct/schematics/V846.pdf ; Cry Baby circuit explanation https://electrosmash.mas-effects.com/crybaby-gcb-95 ; see also vintage circuit history in the existing v0.17 documentation. Rangemaster, Fuzz Face and Tone Bender component values are nominal engineering reference sets, not exact original unit part measurements.

## 4. Leslie rotary

Vibratone tab, per Tone Lane:
- Original: exact prior rotary DSP path.
- Leslie 16 / Vibratone: one acoustic drum; port shadow, moving fractional delay, angular/distance response and reflection.
- Leslie dual rotor: independent drum and horn rotors with 800 Hz band split, different accelerating/decelerating speeds and ramp constants, opposite-direction angular cues and frequency-specific shadowing.
- Direct mix adjusts the relative stationary/rotary blend for Parallel and Crossover; Only overrides direct mix, bypasses the stationary cabinet contribution and sends the whole rotary result. The overall rotary mix applies to Parallel/Crossover.
- Mic azimuth, height, angle/spread, distance, depth and port reflection define virtual placement. Height weights horn/drum in the dual rotor; on the single rotor it models port pickup.
- Motor stops or smoothly accelerates; user Spin Up/Down values are the approximate time to 95% target speed for the drum. Horn ramps faster.
- These are idealized acoustic travel/directivity models, not measured Leslie cabinet responses. Reference Leslie service literature: https://www.captain-foldback.com/Leslie_sub/leslie_manuals.htm

## 5. Factory presets

77 Stevie Ray Vaughan + 35 Eric Clapton = 112. The original 95 factory programs remain at their previous IDs; 17 new models/period-pedal interpretations are appended under the existing Clapton era submenus. Examples: AC30 Yardbirds, JTM45/100 Sunshine and Tales, Super Lead White Room and Crossroads, Dual Showman Presence of the Lord, Champ Layla and Bell Bottom Blues, HD-130 solo era tones, optional fuzz/treble boost/wah explorations. Badge is a *live-style rotary interpretation*, not a statement about how the original studio version was recorded. Gear usage and settings are not established for every individual track.

## 6. REAPER acceptance

1. Extract the new source to a fresh folder; run build-windows-x64.bat; back up existing VST3 and sessions before replacing the whole VST3 bundle.
2. Select all seven new amps on A-D, verify the menu and live controls, and select each matching cab in A or B. Switch between Studio/Precision and drag two mics. Confirm single-cab mode masks cabinet B.
3. In Lane Pedals select each named variant directly from Add pedal. Insert its second instance, change its circuit, reorder, use standby and remove. Compare the clean direct signal and pickup loading.
4. In Vibratone select each model and compare slow/fast/stop, acceleration and mic/room controls; select Original to compare.
5. Check presets under Artists > Eric Clapton. Keep original versions for A/B listening. Test a single lane and then four lanes; compare idle silence, clean gain, driven chords and sample rates. If needed, start at 48 kHz, 256 samples and adjust your ASIO buffer in REAPER.
6. Save and reopen a session with distinct native amps/cabs/IRs and duplicate pedals. Windows compiler/DAW/UI acceptance is required.

See V018_Validation.md for tested results and limitations.
