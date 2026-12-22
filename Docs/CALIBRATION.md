# SRV calibration workflow — REAPER

The listener's reference rig can be useful for comparison. Neither a Fractal
AM4 preset nor Mad Professor Super Black is a verified capture of Vaughan's
historical equipment. Begin with controlled clean DI.

## Record a repeatable dry input
- Use an instrument/Hi-Z input from the Strat-style guitar.
- Disable all hardware amp/cab modeling on this recording path. If using a
  modeler as USB interface, verify that the selected USB recording channel
  is a dry guitar DI and that you hear only the DAW return while monitoring.
- Record 30–60 seconds of your own playing: low E shuffle, clean chords with
  varying pick strength, open-string single notes, sustained bends and a
  few notes with guitar volume backed off. No need to recreate a copyrighted
  recording.
- Peaks around -18 to -9 dBFS; do not clip. Save one clean, unprocessed
  mono WAV, and note guitar, pickups, input calibration and sample rate.

## Repeatable A/B
1. Duplicate the same DI to two tracks; insert v0.2 (if available in a
   separate DAW session) and v0.3 or two v0.3 instances.
2. Choose 0.2 Legacy Cold Shot on one and Cold Shot - Vibratone Crossover
   on the other. Compare within the same monitoring setup at matched RMS/
   perceived volume. Avoid mistaking higher level for a better tone.
3. Try Dedicated Rotary Driver, isolate rotary lane, and compare the speed
   modes with sustained single notes and chords.
4. Adjust mic angle, spread, distance, rotor depth and crossover one variable
   at a time, recording settings in a saved .srvtone.
5. Render both comparison tracks as WAV files. If something is wrong,
   share your dry DI and the renders, note the reference track/era, describe
   the mismatch (speed, Doppler, thinness, excess bass, pulse, stereo, gain),
   and include the preset file if possible.

## Subsequent circuit milestone
Build measured/circuit-informed AB763-family Super Reverb and Vibroverb stages
first; test gain/frequency sweeps, harmonic response versus input amplitude,
power supply sag/recovery, guitar-volume cleanup and reactive speaker load.
Do not call a model "exact" without circuit documentation, measured hardware
and listening-validation evidence.
