# Steel String Singer #002 — v0.7.0 circuit model

## Reference and scope

Requested source: Ryan Colgan, [steel-string-singer-sn-002 / Circuit](https://github.com/colganr/steel-string-singer-sn-002/tree/master/Circuit). The repository describes a DIY reconstruction rather than certifying the original Dumble hardware. The file page [Steel String Singer 002 Full Layout.pdf](https://github.com/colganr/steel-string-singer-sn-002/blob/master/Circuit/Steel%20String%20Singer%20002%20Full%20Layout.pdf) and its PNG counterpart were identified. The directory contents and drawing pixels could not be retrieved in this environment, so the model is tied to the following accessible companion material and must not be called a pin-for-pin verified reproduction.

- [Colgan / The Amp Garage LTspice schematic (PDF mirror)](https://www.musikding.rocks/index.php?file-download%2F22077%2F=) — component labels and values, 5751 stages, 300 mH inductor, four 6L6GC valves.
- [Colgan's 2019 revision discussion](https://ampgarage.com/forum/viewtopic.php?f=5&start=15&t=32047) — high shunt capacitor revision from 3 nF to 2 nF and presence modification. 
- [Colgan's 2021 mid-accent update](https://ampgarage.com/forum/viewtopic.php?p=428260) — 1 µF bypass of 270 ohm driver-feedback resistor; Colgan reports using 1 µF. 
- [Independently annotated #002 preamp/filter reconstruction](https://bench.swellamps.com/preamp-filter-sss002/) — topology cross-check for the tone stack, dual filter paths, resistor ladder, and recovery stages. This is a draft reconstruction and has differences from Colgan's component values (e.g. an inferred 5 H coil vs 300 mH on Colgan's sheet). We adopt the 300 mH coil. The switch wiring and some cap values remain provisional.

No audio samples, NAM captures, logos, or schematic assets taken from these sources have been bundled.

## Implemented signal path

Input -> 5751-inspired V1a load-line -> tone-stack / Volume / mode switches -> 5751-inspired V1b with AC local feedback -> High and Low filter network -> 7025-style recovery -> cathode-follower / dry mixer -> Level -> reduced-order phase/driver and push-pull output -> existing lane cabinet/IR, effects, output and routing.

Every lane has its own independent processing state. Existing 4x nonlinear oversampling and 32-sample rig latency are retained. The model uses precomputed reduced conductance matrices rather than solving a full nonlinear amplifier at every sample.

| Section | Source / values | Implementation / qualification |
|---|---|---|
| Input | 68 kΩ, 1 MΩ, 5751 | Explicit resistor/Miller pole and grid leak scaling; effective Miller capacitance estimated. |
| V1 input and second voltage gain | 100 kΩ plates, 1.5 kΩ cathode resistors; 100 Ω / 1 kΩ unbypassed portions | 5751-inspired analytic current law at mu=70, interpolated load-line table, approximate cathode bypass, bias and interstage loading. No measured 5751 valve curves. B+=280 V assumed. |
| Tone stack | 100 kΩ slope, 360 pF treble, 100 nF bass, 47 nF mid (draft); 250 kΩ treble/bass, 100 kΩ mid and 100 kΩ Volume; 1.8 kΩ lower resistor and 100 kΩ Jazz link | Trapezoidal companion nodal network including pot loading, Jazz alternative, 250 pF bright branch. The 47 nF mid value and precise bright placement require layout confirmation. Knob tapers assumed. |
| Deep | 270 kΩ feeds, 10 nF, 1 MΩ, 10 kΩ (draft topology) | Switched passive feedback/shunt network in the same node matrix; placement provisional. |
| Low filter | 10 nF input, 300 mH, 39/68/100/180/270/390 kΩ ladder, 12 kΩ termination, 270 kΩ mix resistor | Explicit trapezoidal capacitor/inductor companions and selected ladder tap, two equivalent resistor sums. 500 Ω coil loss and 10 nF ladder bypass are estimates/draft values. |
| High filter | 1 nF feed, 470 kΩ link, 2 nF shunt per Colgan's revision, 820 kΩ mix resistor | Provisional seven-detent capacitor map: 10 nF, 1 nF, 510 pF, 330 pF, 240 pF, 150 pF, open. Several capacitor values appear on Colgan's PDF; exact order and two larger caps require verification from the actual drawing. This is not a claim of exact switch frequencies. |
| Local negative feedback | 1 MΩ / 100 Ω and 470 kΩ / 1 kΩ taps with coupling caps | Ratio-based dynamic AC feedback with a one-sample delay, rather than full simultaneous valve/network solve. |
| Recovery and Level | 100 kΩ plate, 1 kΩ cathode, 1 µF, 220 kΩ dry/reverb mixer | Analytic 7025-like recovery, reduced-order follower, dry mixer loading, Level taper. |
| Output | Four 6L6GC, driver/PI feedback, 8 Ω load in Colgan's LTspice | Symmetric two-pair push-pull current approximation with bias, feedback, supply sag and transformer rolloff. Post-stage signal normalization of 4× brings typical DI levels into the existing plugin range without modifying the feedback loop; it is an engineering calibration, not measured gain. Direct-coupled follower stages, screen-grid dynamics, exact transformer and reactive load not fully modeled. |
| Mid accent | 1 µF bypass on 270 Ω feedback resistor, 2021 author update | Frequency-dependent change to feedback, using that RC time constant but fitted shelf amount. |
| Reverb | Separate reverb driver and tube return in hardware | Existing plugin's independent downstream spring/spatial reverb retained; exact #002 reverb circuit, tank and wet/dry interaction not implemented in this revision. |

## Parameter compatibility

The DAW's existing eight-value amp model parameter has not been extended, so normalized automation continues to map to the same original models. A separate `circuitX_sss002` choice activates #002 while native amp selection is Steel String Clean (index 5). The menu presents a distinct model; selecting an original model disables the extension. NAM takes priority if enabled and its capture is valid. All newly added choices appear at the end of the layout. Parallel clean blend is ignored in #002 and retained for other models. No changes to old factory patches. Save user presets in the normal way.

## Remaining circuit-accuracy work

1. Obtain the actual downloadable schematic/layout/netlist from the latest GitHub revision or a user-provided PDF/DIYLC/ASC file. Create a version-pinned component/connectivity manifest and compare each switch position, bright, deep, mid and guitar/mic wiring.
2. Export the reference LTspice AC response (all 49 filter combinations and several tone/volume settings) and transient levels/sweeps to establish objective targets. Compare in-amp transfer curves before cabinet processing, including gain, harmonics, overload and recovery. Tune model parameters against those data.
3. Model the directly coupled cathode-follower output drivers, grid conduction, screen current, supply rails and feedback/transformer interaction with appropriate 6L6GC valve curves and loading. Add the FET input, exact onboard reverb path and reverb tank model.
4. Compare against an actual #002-style amp-only NAM capture or measured DI recordings level-matched through the same IR. The project currently has no #002 audio reference measurement. A schematic alone is not a guarantee that the software reproduces the real amp or a Stevie Ray Vaughan recording exactly.


## v0.9.1 correction and verification

The earlier source accidentally joined the 2 nF shunt-capacitor comment with
the following 820 kΩ high-path mixing-resistor stamp. The documented resistor
therefore did not exist in the v0.7–0.9.0 executable network. The selectable
Refined option now stamps that resistor from white-path node 4 to grid node 6,
in parallel with the selected High capacitor. The Original option retains
the prior topology and is the default. The implementation preserves capacitor
and inductor histories across resistor-only topology changes; the nodal
coefficient matrix is recalculated when the mode changes. The existing amp
detail parameter is reused, with no new automation IDs.

Independent complex frequency-domain nodal calculation (bilinear frequency
mapping; not copied from the instantaneous companion solver) compared every
High/Low detent in each mode at 44.1, 48, 96 and 192 kHz, 400 and 3200 Hz.
Maximum absolute complex transfer error was 9.78e-10. This establishes that
our selected reduced linear network behaves as specified, not that the
provisional circuit accurately represents the original physical #002.
The unresolved component/topology, valve curves and hardware validation
listed above remain outstanding.
