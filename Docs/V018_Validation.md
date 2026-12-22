# v0.18.0 validation

**Result:** 22 portable independent C++ tests passed with GNU C++ 14.2.0; static UI wiring and ASCII audit passed. The environment does not have CMake, JUCE headers or the Windows x64 MSVC toolchain; therefore neither the actual VST3 nor the native editor was built or opened. The Windows build script and CI workflow are included.

## Regression

All 112 factory programs rendered. First 95 (77 SRV and 18 pre-existing Clapton) compared byte-for-byte with v0.17.1 using the same canonical render harness and compiler; 3,112,960 bytes, SHA-256:

`e7624488cb3e408c121bdc831468cf5534e50c4084f7fb422afa1dc0b8a08d00`

No difference in this specific input/render test. Program IDs and host parameter ranges are append-only. Existing 1,059 parameters plus 76 new parameters (11 circuit, 2 cabinet, 6 pedal variants per lane) = 1,135. State schema 16 can read schemas 2–15. This is not a Windows DAW automation/session roundtrip proof.

## New tests

- Seven amplifiers and six new cabinet models tested individually at 44.1, 48, 96 and 192 kHz. Finite nonzero outputs and distinct cabinet responses, including dual-cab selection.
- Every new wah/fuzz/boost circuit differs from the original and from preceding variants; duplicate variant, bypass and installed state tested. Existing pedal and effect ordering tests preserved.
- Amp master/output, low input, and applicable treble controls produce audible numerical response differences. The seven new amplifiers passed the settled zero-input check; peak at or below 2.53e-44 float (effectively zero). No artificial noise source introduced. The plugin uses ScopedNoDenormals in the audio thread.
- Enhanced rotary modes: direct-only parallel, wet/stereo differences, simulated rotor spin-up/down, dual horn speed, wet-only routing tested at all four sample rates.
- 17 appended preset audio checks and native amp/cab mapping; cabinet face geometry and live control partition checked at supported sizes. Static code audit verified named selectors, asset files and state append wiring.
- Four active modern lanes at 48 kHz, 128-sample blocks and mono DI ran approximately 0.34 s per 1 second of audio in this native throughput test. This is average engine performance on the test host, not a Windows ASIO deadline guarantee.

RMS test values are synthetic input-dependent, not calibrated amplifier SPL, output levels, reference-song tone matches, or measured distortion characteristics. Listening comparisons with representative guitar DI recordings, hardware captures and measured IRs remain necessary.

See V018_TEST_LOG.txt for collected test output. See V018_Vintage_Circuits.md for references, fidelity and acceptance checklist.
