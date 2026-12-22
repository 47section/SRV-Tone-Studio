# Vibratone V2 — development model

## Intended geometry

The original Fender Vibratone used a stationary guitar speaker feeding a
slotted rotating drum. The nominal two motor speeds were 40 RPM and
approximately 340 RPM. The historical evidence informs this model, but
implementation dimensions, filters and dynamics are adjustable approximations.

References:
- Fender, Vintage Fender Effects From the 1950s–1980s:
  https://www.fender.com/articles/behind-the-scenes/vintage-fender-effects-from-the-1950s-1980s
- Original Vibratone manual, including description of the crossover:
  https://schematicsonline.com/wp-content/uploads/2022/12/Fender_vibratone_manual.pdf
- Guitar Player, interview describing Cold Shot and the two-mic technique:
  https://www.guitarplayer.com/guitarists/stevie-ray-vaughan-on-jimi-hendrix-bb-king

## Processing architecture
The new rotary receives the amplified signal before ordinary cabinet filtering.
For Crossover, complementary first-order splits separate low and high bands
from the middle. The middle band is routed through a separate speaker
voicing and rotor. The stationary portion passes through the normal cabinet
simulator. The remaining routes are Off, full-band Parallel and Rotary Only.
Rotary Only ignores the blend amount and routes the rotary at unity mix;
other routes use the Rotary mix control. The fixed nominal speeds correspond
to 0.667 Hz and 5.667 Hz. Custom uses the former Rotary rate control.

A rotary mic models:
- varying acoustic path distance (speed of sound set to 343 m/s);
- time-varying directivity and harmonic shape of the slot;
- frequency-dependent acoustic shadow;
- a colored, delayed secondary cabinet reflection;
- side-specific mic angles, stereo spread and distance;
- finite motor acceleration/deceleration with adjustable times to about 95%
  of a target speed; Stop decelerates instead of freezing instantly.

The motor starts at the selected nominal speed for the initial preset, then
ramps between settings. Animation is driven by the model's audio thread angle.
The display is sampled at UI refresh rate and is not a mechanical simulation.

## What is not modeled yet
No measured 10-inch speaker IR, rotor-phase-dependent measured IR grid,
reactive original crossover component network, microphone polar-pattern
measurements, room capture, or instrument-specific exact recording data.
Speaker and mic responses are original filter approximations. Stereo input
uses separate signal paths; mono-to-stereo feeds both mic perspectives from
the same source signal. The mic distance affects both time and level.
Continuous mic settings and motor speeds are smoothed; route/coefficient
changes can still be abrupt. Custom crossover frequencies are not historical
component values.

## Calibration plan
1. Measure speed, motor transition time and modulation depth against a
   real unit or authorized raw recordings.
2. Measure frequency response and amplitude at multiple rotor angles with
   matched mic pairs, plus stationary cabinet response.
3. Refine dynamic directivity, shadow, crossover phase and reflection.
4. Compare the same DI through raw, rotary-only, crossover and combined rigs.
5. Validate mono compatibility and stereo field, then refine Cold Shot presets
   at level-matched listening volume.
