# Offline tone calibration (v0.9.1)
 
This optional local workflow proposes a native amp starting point from a known
DI and target amp/cab response. It does not load recordings into the VST or
automatically apply suggestions. It is not historical artist tone identification
or a sample-accurate NAM conversion. No Internet access is required after installing
Python and NumPy. The Windows build also produces `build/Release/srv_calibrate.exe`.

## Windows command examples
Open PowerShell in the extracted source folder after running the build script.
Install NumPy for the local Python environment if it is not already installed.

    py -m pip install numpy
    py Calibration/prepare_reference.py nam "C:/captures/your-capture.nam" pair.txt --quality full
    .\build\Release\srv_calibrate.exe pair.txt 48000 0 0

The NAM generator is limited to the validated mono SlimmableContainer WaveNet
format with one layer array and its supported activation/projection options.
It refuses unsupported configurations instead of approximating unknown models.
Use the sample rate printed by the preparer (not always 48000).
The generator uses a deterministic synthetic multi-tone, stepped-level signal,
not a song file. The target output is computed by NumPy causal convolution with
the capture weights. It is a native-to-capture comparison, not proof that the
capture reproduces a physical amplifier accurately.

For an actual recorded amplifier or a different NAM architecture, reamp the
same dry DI through your reference amp/cab or NAM plugin. Export matched mono
PCM WAVs at the same sample rate with no normalization, master effects or
different takes. Include at least 0.765 seconds (nine 85 ms windows), preferably 4–8 seconds of varied
dynamics and notes. If one is shifted by a known number of samples, use the
reference-delay argument. Do not use a full commercial song mix as the target
for a matched-DI fit: it contains unknown performances, mic chain and other
instruments.

    py Calibration/prepare_reference.py wav "my-DI.wav" "my-reference.wav" pair.txt --reference-delay 0
    .\build\Release\srv_calibrate.exe pair.txt 48000 0 0

Inputs: amp index 0 Super Reverb, 1 Vibroverb, 2 Bassman, 3 Boutique Overdrive,
4 Major, 5 Steel String Singer #002, 6 Twin Reverb, 7 British Club Clean.
Cab index 0 4x10 American, 1 1x15 American, 2 4x12 High Power, 3 2x12 American,
4 4x12 British, 5 rotating 1x10, 6 bypass. For amp-only pair use cabinet bypass.
For full rig choose the appropriate native cabinet. Use the same rate, input
gain calibration and chosen amp/cab while auditioning.

The search uses the raw native Engine path; it disables pedals, rotary, delay,
reverb, tremolo/gate/comp and clean blend. For models 0/1/6 it uses AB763 mode,
Vibrato channel, bright on and high input. For 5 it uses #002 with High 4/Low 3.
Other models use their existing voicing. The diagnostic compensates the native
16-sample Engine latency (full plugin rig latency remains 32 samples). It measures
eight Hann-windowed FFT power bands (40 Hz to 0.47 × sample rate), overall RMS,
crest factor and early/late envelope energy in complete 85 ms windows. The
first up-to-128 samples of each window are excluded. The synthetic NAM
diagnostic contains 30 windows with varied pitch, amplitude and envelope.
The first third is training, second third is validation, and last third is
final test. Candidate coordinate descent and output gain adjustment use
training only; the baseline and two rounds of fittings are compared on
validation, and final-test error is computed only after selection is frozen.
The score is a weighted RMS of feature errors expressed in dB, not a percent
match or phase/waveform error. Bands below the available spectrum are excluded
and very quiet bands downweighted.

The search varies drive/master/B/M/T/presence, input trim, native cab mic
off-axis (where applicable), original/refined circuit and AB763 bright/channel.
It holds other controls at defaults and does not estimate circuit component
values from audio. Calibration is not a complete system identification or
listening test. The raw native Engine has 16 samples latency; full rig 32.

Record the baseline and candidate errors on independently captured DI before
accepting changes; listen for pick attack, touch sensitivity, sustain and decay.
Level match; apply reported gain trim with lane fader/output, check clipping.
If the held-out error worsens, do not assume the fitted setting generalizes.

## v0.9.1 measured runs

See Docs/V091_NAM_CALIBRATION.txt for both independent diagnostics.
The supplied model identifies a 1965 Super Reverb and gear_type=amp_cab,
while its filename says CAB FREE. We therefore ran the native 4x10 and
cab-bypass hypotheses separately; the score does not establish the actual
capture configuration. Both improved final-test error relative to their own
baseline, and both settings are appended as separate Measured references
factory presets. The 4x10 preset is a finished native-cab starting point;
the bypass preset is intended for direct analysis or a matched user IR.
The original 75 presets are unchanged. The gain trims are rounded to the
nearest 0.1 dB fader step. The measured reference score is not an SRV song
measurement. None of the private NAM, IR, paired signal or weights are shipped.
