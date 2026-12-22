# Blues Tone Studio v0.17.1 validation

## Lane A noise investigation

The user reported steady hiss/hum with no notes, limited to Tone Lane A. There was no recorded DI or REAPER session for physical reproduction.

- All 95 v0.17.0 factory presets were tested with exact digital silence for 2 seconds at 48 kHz. Ninety were below 1e-7 peak throughout. Four Clapton presets had startup transients; in the second second their peaks were 8.34e-9 to 2.06e-8.
- Riviera Paradise / Clean (program 74): Lane A uses the AB763 Twin circuit, Lane B the legacy Steel String. Isolation detected no generated noise in B. A's peak decayed from 0.106558 in the first second to 3.79265e-5, 1.12901e-6, 2.33503e-8 and 7.28246e-10 in successive seconds. This demonstrates a cold-start transient, not sustained self-generated hum. No definite cause of the user's persistent hiss/hum has been established; high gain, pickup/interface noise, global pedals, an external NAM or user preset are possible contributors. Legacy mode also has a different signal path from Multi-amp.
- The new Idle gate is independent of the installed pedals. It is off by default (-100 dBFS), with a selectable threshold up to -30 dBFS. The envelope is referenced to the signal arriving at that lane (after the global chain); gain is applied after the amp/NAM, before cabinet, rotary, delay and reverb. This suppresses both amplified incoming idle noise and modeled amp noise while the input is below threshold. It uses release smoothing and a short opening time, and does not change the input impedance or cabinet. The gate may affect very quiet guitar decay if set too high.
- Identical synthetic hum/hiss supplied to all four lanes at 44.1, 48, 96 and 192 kHz produced matching ungated peaks within 1e-6. With a -60 dBFS threshold, measured noise was zero after settling in the test. Legacy A also passed. A sustained test signal above threshold matched the ungated peak within 0.2%. This is a controlled synthetic test, not a measurement of the user's audio interface.

## Windows acceptance

1. Install from a fresh extraction with build-windows-x64.bat; verify all 21 CTest suites pass, close REAPER, replace the complete bundle, rescan and check v0.17.1.
2. Save a copy of the affected preset/session. In Mixer, solo A and compare B using the same amp, pedals, cabinet and input settings. Confirm input interface monitoring is not also playing the dry signal. Try disabling Global Pedals, lane pedals, NAM, rotary and FX in sequence to isolate the noise. Note sample rate, buffer, and whether the noise is present on the input meter.
3. In Amplifier set Idle gate to -65 dBFS on A (Off is -100 dBFS); slowly raise if required. Verify low-level notes and decay remain natural and the reverb/delay tails survive. If the noise persists, provide a few seconds of silent DI and the affected exported preset for further diagnosis.
4. In Multi-amp mode select Tone Lane A > Lane Pedals > Independent pedals. Add TS808 Overdrive, then TS808 Overdrive #2. Set the first with low drive/high level, second with more drive; bypass either without removal; drag to change order and verify audible change. Save and reopen a preset/session; both instances and order must restore. Test the same on B, C and D. If more than 12 pedals are installed, use the page buttons; the earlier/later arrows can move pedals across pages.
5. Check 4x12 High Power and 4x12 British in each lane, both Studio and Precision, and both cabinet slots in dual cabinet mode. Verify microphone movement uses the new cabinet face. Single cabinet should not draw B.
6. Select Blackface Twin, British Major, NAM, Steel String #002 and Bluesbreaker repeatedly on each lane, then choose multiple cabinet models. Verify the selected name, image and audible change. Include different desktop DPI/scaling and editor sizes. Open/cancel IR or NAM selection and confirm the previous selection returns. Full rig NAM intentionally bypasses and disables native cabinet selection; switch to Amp only to use a separate cabinet. Do not double-cab an already captured full rig inadvertently.
7. Inspect paired pedal controls at minimum and maximum editor size. Text boxes should be separated, stay within the enclosure, and remain editable.

## Compatibility and verification

- 95 factory presets bit-for-bit equal to the v0.17.0 reference render (4,096 stereo samples per preset at 48 kHz). This is not evidence of exact analog circuit matching.
- All 20 preceding portable DSP/geometry suites plus new test_v0171 passed using g++ C++17 -O2 on Linux. The legacy text/asset/static wiring audit passed. Windows/MSVC/JUCE/REAPER are not installed in the test environment, so native x64 compilation, DPI behavior and subjective listening remain unverified.
- 248 append-only host parameters (62 per lane) preserve the existing 811 IDs, ranges and index order. New switches are boolean. The 13 second-instance placement integers and split installation masks are exactly representable, with independent circuit memory. The original 13-device order is preserved; zero new ordering fields append copies. Old schema-14 state reads with the gate off and no second instances installed. Version 0.17.1 uses schema 15.
- The 4x12 asset additions are generated generic-style visuals, not measured speaker/cabinet/IR models. Existing DSP unchanged.
