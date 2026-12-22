# DSP architecture and limitations

## Signal path
Input trim + DC removal -> gate -> compressor -> 4x oversampling -> wah ->
octave fuzz -> chosen drive pedal -> boost -> nonlinear amp and clean amp
(parallel pre-pedal feed) -> clean blend -> DC removal -> 4x downsampling ->
original cabinet filters and microphone voicing -> tremolo -> modulated
short-delay rotary model -> feedback delay -> algorithmic reverb -> output
trim and bounded soft ceiling.

The FIR interpolation and decimation each have a 32-high-rate-sample delay.
Total FIR latency is 16 host-rate samples (about 0.36 ms at 44.1 kHz).
The host can compensate that fixed latency, not the intentional ambient effects
or frequency-dependent phase response of the cabinet/tone filters.

## Intent and limits

- Each amplifier has individual gain staging, preamp filtering, tone response,
  asymmetric clipping, power-stage drive and envelope-dependent sag. None is
  validated against a specific tube circuit, component values or amplifier capture.
- The parallel clean stage is independent of dirt clipping and has its own
  filter/envelope history. Both channels share the same control settings and the
  dirt/clean blend uses the selected common cabinet. This is not yet two fully
  independent miced rigs.
- The overdrives use frequency-selective clipping approximations; the two fuzzes
  use distinct asymmetry and gain; octave fuzz is rectification-based and is
  best suited to single notes. These are not transistor- or op-amp-level models.
- Cabinets/microphones are parametric filter voicings, not recorded IRs.
  Cabinet Off permits an external impulse-response plug-in in the DAW.
- The rotating speaker uses Doppler-like delay modulation and amplitude
  modulation with different stereo phases; not a measured rotary cabinet.
- Spring is a filtered, diffuse algorithmic network. It is not a dispersive
  physical spring/transducer simulation. Room uses a related network.
- Continuous controls principally use a roughly 18 ms smoothing time constant.
  Filter coefficient updates currently occur once per block, and discrete model
  changes are not crossfaded. Abrupt preset switches can click/change level.
- The output limiter is a soft ceiling, not a mastering limiter. Lower volume
  before auditioning changes. Presets are not yet level-matched.
- The DSP processes in float; "64-bit VST3" means native 64-bit process
  architecture, not double-precision DSP.
- Real-time callback avoids heap allocation and locks in the DSP engine.
  Test coverage does not yet include host-specific program switching,
  CPU profiling in a loaded DAW or long-session stress.
- The v0.2 schema uses a number of new controls and percentage units. The
  v0.1 draft had not been distributed as a binary; importing draft v0.1
  session/preset files is deliberately not supported.

## Tone-calibration roadmap
1. Windows compilation and pluginval/DAW verification; evaluate GUI at 100% and
   high DPI. Collect diagnostics for any build/API issues.
2. Capture a level-calibrated dry DI of the player's guitar. Render the same
   DI through clean, breakup, drive, rotary, wah and fuzz settings; compare at
   matched loudness against permitted reference material.
3. Add licensed or user-supplied cabinet IR loading, per-amp cabinet and mix
   controls, optional stereo multi-amp routing.
4. Improve circuit-informed preamps, tone stacks, power stage/transformer,
   speaker load and dynamic impedance.
5. Refine pedal tone, spring dispersion and rotor acceleration/braking.
6. Expand and calibrate patches using documented era/song variants; assess
   clean-to-dirty guitar-volume response and pickup sensitivity.
7. Host validation, CPU/latency stress, automation transitions and release
   packaging. Sign and distribute the installer only after testing.
