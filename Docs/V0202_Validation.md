# Blues Tone Studio v0.20.2 — NAM tone, rotary animation, aligned amplifier faces

## Scope

This is the shared Windows x64 standalone and VST3 source tree, based on v0.20.1. No factory preset, existing parameter index, numeric choice range, circuit model, plugin identity, bus order, rotary DSP, or existing NAM/IR import capability was removed.

### NAM signal path and new controls

```
Input -> chain pedals -> NAM capture -> NAM volume + 3-band EQ
          -> amp-only: cabinet/IR + optional rotary
          -> full-rig: no extra cabinet/rotary
          -> existing post-cab effects -> mixer
```

The control stage is post-capture and does not modify the neural weights or the input to the captured amp. There is one volume and one 3-band EQ per Signal Chain, with independent stereo filter states, a 12 ms coefficient/gain ramp, and exact digital bypass at the all-zero default. The bass shelf is centered at 180 Hz, the mid bell at 750 Hz (Q 0.8), treble shelf at 2.8 kHz. Volume is -24 to +12 dB and the three EQ gains are -12 to +12 dB. DSP executes only when the actual external amp is available. Native amp and unavailable-capture fallback use the existing path. The 16 new automation IDs follow the entire existing parameter layout. Schema 16 is kept as an additive extension: existing sessions restore missing trims as neutral; older versions ignore any new values. Back up a session before using an older version, because it cannot reproduce non-neutral capture EQ.

### Image registration and animation

The dedicated NAM summary is a compact metal faceplate with no picture crop or side tolex. All 18 live amplifier selections have a uniform outer 1200 x 357 logical maximum and the exact same normalized 1080 x 174 live faceplate (x=60, y=124 at 1200-pixel width). Knobs keep the same 92 x 74 logical control region; labels, numeric readouts and switch sizes remain uniform. Amp_Faceplate_Alignment.png is a static proof of the common rectangle against all nine one-piece shell files (not an application screenshot). The photo shells themselves are retained as their continuous full enclosure images.

The compiled rotary asset pack contributes a cropped alpha base and two independent alpha atlases (24 horn + 32 drum frames). Every atlas cell was compared pixel-for-pixel against its source frame. The DSP's actual horn/drum phase independently selects each frame; no GIF wall clock determines speed. The image follows the separate slow/fast/stop motor phases, and bypass holds the last visible phase. Single-rotor Vibratone remains distinct. The existing guides, mic gestures, DSP and full-rig routing are preserved.

## Verified in portable environment

- 29 independent C++ executables (28 functional/regression suites, plus the original-pedal migration audit) built and ran successfully with g++ C++17. All assertion checks active.
- NAM neutral and gain behavior, bass/middle/treble frequency response, independent stereo state, parameter automation and safe invalid-value handling passed at 44.1, 48, 96 and 192 kHz.
- Engine-level mock capture verified post-NAM/pre-cabinet EQ; full-rig route skipped external cabinet processing; native fallback ignored capture tone controls; four independent chains had independently measured output gains.
- 19,188 amp layout cases across all 18 selections passed. All nine 1200x357 shells were visually reviewed with the same registered faceplate, retaining the original control and switch-size bounds.
- 56 animation cells verified by pixel comparison; sprite phase mapping, wraparound and bypass phase-hold passed. The existing rotary motor tests at all four sample rates passed.
- The prior parameter-layout prefix is byte-for-byte identical. UI/static source audit and native source audit passed. The native --self-test has been extended to verify new parameter state round-trip when executed on Windows.
- All 132 factory programs were rendered at 48 kHz, 4,096 stereo samples each. Binary comparison against v0.20.1 passed, 4,325,376 bytes and SHA-256:
  e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e

## Windows acceptance (pending)

The portable environment does not have the JUCE/Visual Studio Windows toolchain or guitar interface. The source package is not a compiled installer. Final JUCE drawing, DAW automation/session save and live listening require a Windows build.

1. Extract to a fresh directory and run build-native-windows-x64.bat for the standalone or build-windows-x64.bat for VST3. The native script runs the extended self-test.
2. Load a supported NAM capture on each chain. Verify the summary photo shows no cabinet sides; select the four controls. Compare 0 dB against the prior release, change each EQ and volume, switch chains, save and reload. Confirm native models do not respond to the NAM values and a missing file disables the controls.
3. In Vibratone, select Dual Rotor, turn on rotary with enabled Signal Chain; check slow, fast, stop, ramping and bypass. Try Guides on/off and mic gestures. Confirm a full-rig capture bypasses the rotary processor and holds animation. Single rotor retains its separate art.
4. Cycle through all 18 amplifier choices at the minimum and maximum app sizes; verify faceplates, knob and switch sizing and proper lamp alignment. Check Windows DPI 100%, 125%, and 150%.
5. Confirm the factory presets and DAW routing remain correct, and verify a previously saved .srvtone session, including one saved with an original fixed pedal configuration.
