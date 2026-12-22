# Vintage Blues Tone Studio v0.21.7 — Standalone Edition
## Windows x64 native application

### 1. Scope

The native desktop executable embeds the shared v0.21.7 processor, editor and assets. It does not scan, load or depend on a VST3 file. This separates the audio-device/monitoring layer from the shared rig engine. All existing DAW automation IDs, factory program positions, existing native amp tones except for corrected fuzz paths, state schema, and original VST3 identity are retained. The 16 per-chain NAM tone IDs added in v0.20.2 remain appended. The v0.20.3 and v0.20.4 rotary artwork updates add no parameters. The same source package also builds the matching v0.21.7 VST3 separately. The shared v0.21.7 amplifier artwork layout uses transparent, model-registered amp enclosures, smaller chassis spacing, and tightly grouped Filmosound-scale potentiometers on their actual blank faceplates. The corrected fuzz, slant cabinet artwork, optional feedback and measured fixed level trims, MIDI wah control, and NAM Captures preset folder introduced in v0.21.5 remain available. All 157 factory programs are preserved.

Included: native audio-device selection, mono instrument input, stereo main output (or mono fold), hardware device restart, host rate/buffer and driver-reported latency, independent monitor trim/mute, resizing/scaling, session/device recall, existing named preset files, external NAM/IR references, and all four internal Signal Chains.

Not included in this first edition: WAV/DI recording, standalone backing-track player, tuner/looper, general-purpose MIDI foot controller mapping, independent physical stem outputs, plugin hosting, installer/signing, macOS/iOS build, or verified hardware latency. There is no requirement for the Amp Validation Lab or a DAW.

### 2. Signal flow

    Guitar / audio interface (one selected dry input)
                    |
             Native input adapter
                    |
               Global Pedals
                    |
       A -------- B -------- C -------- D
       |          |          |          |
       Each chain: pedals, amplifier/NAM,
          cabinet/mic, rotary and effects
                    |
        Shared reverb aux / main stereo mixer
                    |
         Native monitor trim and mute
                    |
           Stereo hardware output pair
          (or summed mono when selected)

The existing engine is authoritative for all processing order, including rotary route settings, and the graphic above is a simplified overview. The native monitor limiter only clamps non-finite/out-of-range digital samples at the hardware boundary. It is not a new saved tone parameter or a hearing-protection system. It does not change the rig's Master, left/right faders, or DSP. The native monitor defaults to -12 dB and starts OFF every time the app or audio device is opened/restarted; unmute ramps in. Mute takes effect at the callback processing boundary, including while a rig remains active. A driver error or an invalid callback channel configuration clears hardware outputs and disarms until a restart. Hardware direct monitoring, Windows system audio and the audio settings panel's explicitly requested test tone are separate from the rig monitor.

The native processor is configured with one mono input and one stereo master bus. The four DAW-only stem buses are disabled in the standalone host, not removed from the VST3. Saved Main+Stem or Stem Only parameters still play through the main stereo fallback when a host stem bus is unavailable. The Mixer > Routing choices are read-only in the app, preserving the stored DAW values for import into the VST3.

### 3. Windows build

- Visual Studio 2022: Desktop development with C++, Windows SDK and CMake tools.
- Git for Windows if JUCE is fetched; alternatively supply a local JUCE 8.0.11+ source checkout for default ASIO.
- Use a fresh extracted directory.

Run `build-native-windows-x64.bat`.

After a successful compile, all portable tests and the Windows executable's hardware-free smoke test, run:

    dist-native\Vintage Blues Tone Studio Standalone.exe

The default CMake configuration in this native source edition is a standalone build. For an explicit manual build from a VS Developer Command Prompt:

    cmake -S . -B build-native -G "Visual Studio 17 2022" -A x64 -DSRV_BUILD_PLUGIN=OFF -DSRV_BUILD_STANDALONE=ON
    cmake --build build-native --config Release --parallel
    ctest --test-dir build-native -C Release --output-on-failure

To build the matching VST3 rather than the native executable, run build-windows-x64.bat (separate build directory).

### MIDI wah and optional level matching

- In Audio Settings, enable the desired MIDI input device. In Mixer > MIDI Wah, configure the channel and the CC for Global or a signal chain. Use the controller's actual transmitted CC (commonly 11 or 4); set -1 to disable. Turn the wah on in Manual mode. The live treadle indication should follow the controller. Duplicate wah mapping and automatic MIDI learn are not provided.
- Mixer > Levels / Feedback: activate at least two chains, leave their amp/pedal settings untouched and click Match levels. Play a representative passage for two seconds of detected signal. Fixed output trims are applied before the existing faders; trim ranges are -30 to +18 dB. Reset trims returns all four to 0 dB. This is optional relative RMS matching, not absolute perceived loudness or a circuit change. Acoustic feedback and loop return are separate and default to zero. Use low monitoring levels while exploring them.
- Save as opens the NAM Captures folder by default when a NAM is selected; presets reference the capture files, so keep them in their existing locations.

### 4. Audio settings

First launch opens Audio Settings unless a previously saved audio setup is usable. Select the desired driver type, physical input device, one instrument input channel and one or two output channels. Use a dry guitar or DI signal rather than an already-amplified/processed output if the interface exposes both. Select the main hardware outputs connected to your speakers or headphones; outputs are ordered by the selected physical channel indexes. If using just one output the stereo mix is folded to mono. There is no dry signal passthrough in the monitor adapter.

For an interface with a vendor ASIO driver (such as Fractal), start with ASIO, 48 kHz, 128 or 256 samples if supported; use Windows Audio/WASAPI otherwise. If CPU dropouts occur, choose a larger buffer. For a USB audio device such as a Fractal AM4, select its dry USB guitar signal, select the output pair the interface routes to your monitoring, and disable its unnecessary hardware/direct monitoring path if you hear both a dry/processed signal and the app. Exact channels are interface/driver specific. For a simple external analog mixer with USB, select the channel containing the guitar input rather than a main mix that also contains the app return (avoid a feedback loop).

Use wired monitoring for low latency. Keep physical monitor level low at first. The native app opens a device muted; it does not change hardware volume or OS permissions. Windows may ask for microphone/input access. Select Back to studio, verify the input meter reacts to guitar notes, then click Enable monitor. The Audio Settings button mutes the main rig monitor before changes. Restart audio reopens the selected driver/setup and deliberately leaves the monitor muted. If a device is not ready, check channel selection, availability and driver permissions; close competing audio clients if exclusive access is required.

The title bar shows driver type, sample rate, buffer size, and the driver-reported input/output latency plus the engine's reported DSP latency (not measured end-to-end or guaranteed round-trip latency). This figure may not include all system/device buffers. Hardware channel/device names are shown in the status row and tooltips.

### 5. ASIO enabled by default

Default Windows builds enable both ASIO and WASAPI. ASIO support is compiled into the standalone executable, not into the VST3 or a downloaded driver. With the pinned JUCE bundled headers no SDK override is needed. For an alternative local ASIO SDK, run from a Command Prompt:

    set "SRV_ENABLE_ASIO=ON"
    set "SRV_ASIO_SDK_DIR=C:\path\to\asiosdk"
    build-native-windows-x64.bat

If your selected JUCE source already has bundled ASIO headers, the separate SDK path is optional. Default Windows native builds fetch JUCE 8.0.11, which introduced bundled ASIO headers. Older local checkouts require a separate compatible SDK; CMake checks common include locations. This source ZIP does not redistribute JUCE or Steinberg SDK files. Review JUCE and ASIO licensing before any distribution of resulting binaries; the bundled headers are GPLv3. The ASIO-enabled variant needs a local Windows build and hardware acceptance test. To build WASAPI-only, set SRV_ENABLE_ASIO=OFF and rebuild. Install the interface vendor’s Windows ASIO driver separately (for example, the Fractal driver), then select it in Audio Settings.

If using local JUCE:
    set "SRV_JUCE_DIR=C:\path\to\JUCE"
    build-native-windows-x64.bat

Technical references (JUCE audio device API):
- https://docs.juce.com/master/classjuce_1_1AudioDeviceManager.html
- https://docs.juce.com/master/classjuce_1_1AudioDeviceSelectorComponent.html
- https://docs.juce.com/master/classjuce_1_1AudioIODeviceCallback.html
- https://docs.juce.com/master/juce__audio__devices_8h.html

### 6. Preset and session storage

The existing shared preset directory remains:
    %APPDATA%\SRV Tone Studio\Presets

The desktop host stores its own files separately:
    %APPDATA%\SRV Tone Studio\Standalone\audio-device.xml
    %APPDATA%\SRV Tone Studio\Standalone\last-session.srvtone

The last session is saved on clean exit or Save session. Device settings are saved after explicit selection and exit when the JUCE device manager has a saved device configuration. The app never saves the armed monitor state; startup always resets to -12 dB and muted. This does not replace the VST3/DAW's saved state or overwrite named user presets. If the last session is invalid, it is backed up with a unique last-session-invalid name; auto-save is prevented if backup fails. NAM/IR models follow existing behavior: referenced files stay at their existing local paths, and missing assets use the native fallback. Preserve external model files if moving to another computer.

### 7. Native verification

The portable native adapter test includes sparse physical channel pointers, fail-closed extra/missing inputs and outputs, restart muting, independent monitor volume and ramp, stereo/mono output, oversized buffers, non-finite samples, aliased input/output buffers, display fitting and four-chain main fallback verified against the direct v0.20.0 engine at 44.1, 48, 96 and 192 kHz.

All 26 portable C++ assertion suites (25 previous plus the native adapter suite) and the previous original-pedal migration audit passed. Both static source audits also passed.

The initial standalone v0.20.0 release retained the old DSP and asset trees byte-for-byte. v0.20.1 retains DSP while changing visual assets; see V0201_Validation.md. Re-rendering all 132 factory programs at 48 kHz with the existing 4096-sample stereo regression yields the identical 4,325,376-byte output SHA-256:
    e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e

A Windows-specific smoke test, invoked by the build script after compilation, creates two real JUCE processors, configures the native bus layout, round-trips a preset state, processes a deterministic guitar input through the monitor adapter and compares its post-ramp output with the same processor directly. It needs no hardware device or saved user session. The command is:
    "Vintage Blues Tone Studio Standalone.exe" --self-test
Exit 0 is success; nonzero is failure. This smoke test and the actual Windows executable build cannot be run in the current portable Linux validation environment. Windows live WASAPI and ASIO, UI graphics, scaling and physical audio latency are unverified.

### 8. First Windows acceptance checklist

1. Successful build and hardware-free smoke test. Launch app without Reaper or other DAW. Confirm all four Signal Chain cards and v0.20.2 visuals display and scale properly.
2. Connect USB guitar interface. Verify Audio Settings lists available drivers/devices, one input and desired stereo outputs; try 48 kHz/128 or 256 samples.
3. With low physical monitor volume, verify initial mute, input meter, Enable monitor, the Master/left/right faders, monitor trim and separate mute. No dry output should be supplied by the app itself.
4. Test guitar through all four chains, artist presets, distinct NAM and two IRs per chain, drag-and-drop pedals, rotary controls, and stereo reverb.
5. Reopen Audio Settings, change buffers/rate, restart audio, unplug/reconnect driver; confirm mute is reasserted and explicit enable is required. Verify mono output and stereo output on appropriate hardware.
6. Save a named preset in either edition, open it in the other; compare actual tones and check the shared preset directory. Save a last session, close and reopen; verify recalled settings and muted startup.
7. Confirm saved stem-only VST3 routing does not silence the native master mix; reload the same named rig in the VST3 with stems enabled.
8. Check CPU, output and signal integrity using your specific interface. If ASIO is built, repeat the driver acceptance checks with the vendor driver.

