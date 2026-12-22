# Circuit fidelity register — version 0.4.0

This release is a schematic-derived / behavioral hybrid. It is not a
component-for-component SPICE emulation, a measured capture of SRV's specific
hardware, or an authenticated reproduction of any recorded performance.
The status page in the editor says so. Original circuit values below are a
reference configuration, not proof of an individual amp's modifications.

| Device | Implemented | Remaining work before an exactness claim |
|---|---|---|
| Blackface Super (AB763 family) | 6-node trapezoidal capacitor MNA tone stack; 250 pF, 0.1 uF, 0.022 uF, 100k slope, 250k pots, 10k vibrato-channel mid; 1M volume; nominal 120 pF bright branch; 3/2-power triode load line and cathode state; normal/vibrato paths, high/low input; reduced-order push-pull + sag/NFB | Verify specific schematic revision and hardware values; measured 12AX7/12AT7/6L6GC curves, parasitics, exact channel mixing and reverb recovery, transformer/load model, power supply, supply rails, noise, tolerances, real hardware calibration |
| Blackface 15 (AB763 Vibroverb family) | Distinct 0.047 uF mid capacitor; fixed 6.8k mid, distinct nominal load; same modeling approach | Same limitations; specific 15-inch driver, transformer, modifications and actual pickup/input loading not measured |
| 808 and 9 overdrives | Ideal-op-amp virtual-short, 51k+500k feedback network, 51pF cap, 4.7k/47nF frequency-dependent leg, antiparallel diode KCL iteration; output network variants 100 ohm/10k and 470 ohm/100k; reduced-order active tone stage and buffers | Explicit op-amp dynamics, transistor input/output buffers, bypass switching and input impedance, 9V bias and battery behavior, exact active tone netlist, actual component variants; check against SPICE/hardware curves |
| Other six amps, fuzzes, wah, octave, gate, compressor, boost | Original or independent behavioral DSP | Individual schematics/netlists, device measurements and real-device comparison |
| Cabinets/mics | Existing parametric speaker and mic response | Measured cabinet/driver/mic IRs |
| Vibratone | Existing slot-rotor model from v0.3, with independent crossover and motor modes | Measured rotor angular response, room/mic geometry, driver curves, recording reference calibration |

The input is normalized to a nominal voltage relationship, not a calibrated
physical input impedance. Volume and tone settings use pot taper assumptions.
Power trim, response trim, sag, bias and parallel clean are extra studio
controls, not claims that the original blackface amp had those knobs.
Mid is fixed on the Vibroverb and Super normal channel. The bright path and
power-stage transfer are reduced-order. Amp circuit mode is available for the
two AB763 profiles in Multi-amp mode; others retain the legacy voicing.
The two stompbox circuit implementations are used only by Independent pedals.
Other effects remain modeled rather than circuit-exact.

## Reference schematics and analysis
- Fender Super Reverb AB763: https://www.thevintagesound.com/ffg/schem/super_reverb_ab763_schem.gif
- Fender Vibroverb AB763: https://www.thevintagesound.com/ffg/schem/vibroverb_ab763_schem.gif
- AB763 circuit and tone stack discussion: https://robrobinette.com/AB763_Model_Differences.htm
- TS808/TS9 analysis and schematic: https://www.electrosmash.com/tube-screamer-analysis

These are engineering references for the selected topology and values, not
evidence of exact vintage device or artist-specific unit equivalence.
No original manufacturer artwork is copied.

## Next fidelity milestones
1. Compare simulated sweeps and transfer curves with independently solved
   netlists and then measured hardware at multiple drive levels.
2. Match calibrated guitar/DI levels, pickup position and reference gain.
3. Measure and model the phase inverter, output stage, sag and transformer
   as an interacting circuit, then compare transient response.
4. Model complete 808/9 active tone/buffer stages and other pedals.
5. Capture or license actual cabinet and rotary responses; level-match
   blind tests for clean, pushed, fuzz, lead and rotary tone families.
