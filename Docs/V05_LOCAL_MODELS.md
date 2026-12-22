# v0.5 — Local NAM and impulse response loading (experimental)

## Usage
1. Select lane A–F, then NAM / IR tab.
2. Click Load from PC under Neural Amp Model; select a compatible .nam. Load activates that lane, Multi-amp mode and NAM switch. Failed new load leaves old model intact.
3. Select Amp only for an amp/preamp capture, or Full rig when the capture already contains speaker/cabinet/mic. Full rig bypasses native/user cabinet and rotary to avoid double filtering. Other lane effects and mixer still work.
4. For a separate cabinet, click Load from PC under Cabinet Impulse Response. Use IR switch to return to the native cab without forgetting its file. Unload removes path and turns off switch. Native cabinet/mic controls don't shape the user IR.
5. Stop playback before replacing captures/IRs; model swaps are block-boundary handoffs without crossfade. Complex models or many lanes may be CPU-intensive.
6. User presets and host state store absolute local paths, not the file bytes; keep assets in place or reselect if moved. Missing/incompatible paths fall back to native amp/cab and show unavailable status in the tab.

## NAM support limitations
Original C++ inference implementation of a bounded subset of the public NAM file format. Not the official NeuralAmpModelerCore runtime or a guarantee of arbitrary .nam compatibility / sample-exact parity.

- Classic mono WaveNet with Tanh activation, 1–4 layer arrays, channels 1–64, kernel 1–8, 1–32 dilations per layer array, gated or ungated, classic skip/residual/head layout. No separate head network, newer advanced architectures, conditioning DSP, groups, alternative activations or slimmable models.
- Mono LSTM, input size 1, 1–4 layers, hidden size 1–64, classic gate/weight layout.
- DAW sample rate must match capture. Missing rate field assumes 48 kHz, consistent with public format. Mismatch is rejected instead of played at wrong pitch/time. No NAM rate conversion.
- JSON max 64 MB, weights max 2,000,000; bounded dimensions, finite weights and exact count checked. Large captures can still require substantial CPU. No metadata loudness normalization; calibrate input/level yourself.
- Synthetic reference networks tested; real third-party captures and Windows file chooser/decoder path require validation.
- Explicit Full rig vs. Amp only choice; no automatic detection.
- References: https://github.com/sdatkinson/neural-amp-modeler/blob/main/docs/source/model-file.rst ; public reference architecture/weight order https://github.com/sdatkinson/NeuralAmpModelerCore/blob/main/NAM/wavenet/model.cpp and https://github.com/sdatkinson/NeuralAmpModelerCore/blob/main/NAM/lstm.cpp .

## IR support
WAV, AIFF, FLAC via JUCE readers, mono/stereo, max 32,768 samples at project sample rate (~683 ms at 48 kHz), 262,144 source sample limit. Offline bandlimited resampling; original amplitude and stereo retained, no automatic loudness normalization. Direct 128-tap head plus FFT overlap-add tail, zero additional processing latency. No intra-lane IR blending; use different lanes and Mixer.

## Fixtures
Tests/Fixtures contains two synthetic diagnostic .nam files and a short stereo WAV diagnostic IR, not gear captures. At 48 kHz, test WaveNet and IR, bypass/unload, LSTM, then switch to 44.1 kHz and observe NAM mismatch reporting. Load your own captures for guitar tone.
