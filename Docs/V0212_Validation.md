# Vintage Blues Tone Studio v0.21.2 — Standalone and VST3 release

## Scope and compatibility
- Windows x64 native and VST3 source, using the exact same shared Source, DSP and Assets as the previously verified standalone v0.21.2 edition. Restored the v0.21.1 VST3 target, build script and Windows CI workflow without changing the existing VST3 identity. The shared Blackface switch correction is present in both builds.
- All 132 existing factory programs, permanent IDs and their render outputs are preserved. Existing parameter creation order, names, choices and state schema are preserved. New amplifier and cabinet selectors plus new controls are appended (44 new IDs across four chains). New choices are independently selectable; choose the corresponding new cab in the Cabinet/Mic tab. Older versions ignore these new IDs, so exporting a new rig to v0.21.1 will not reproduce its new models.
- ASIO is ON by default alongside WASAPI. The vendor ASIO driver is still separately installed (for example Fractal AM4's driver). The native executable starts muted as previously. No installation of a VST3 is needed.
- Keep a backup of the last-session.srvtone, your existing source/package and custom presets before trying the new version.

## Blackface switch fix
The Super, 15 and Twin previously found the visible physical switches disabled whenever the amp was using the original voicing. Now the modern rig allows explicit clicks even in that mode. Clicking Channel, Bright or Input activates the existing AB763 circuit parameter for that signal chain, so the switched parameter is interpreted by the DSP. There is deliberately no automatic switch to AB763 when selecting/loading a preset. The previous voicing can still be selected using the Amp circuit option. Old single-engine archive states retain internal compatibility and do not silently migrate to a different processing architecture. A physical switch has no effect on a genuinely unsupported legacy-engine state. All knob, toggle and preset IDs remain unchanged.

## Rotary
Removed spin-direction ring paths and arrow segments in the original, single and dual rotor artwork paths. The user-supplied Gemini rotor photo atlas still uses independent horn and drum DSP phase telemetry; original image frames and the source's partial-turn limitations are unchanged. RPM readouts, stop/slow/fast, bypass, the optional draggable MIC placement handle, and mic parameters remain. No rotary audio algorithm or stored settings changed.

## New amplifier references and limitations
| Model | Reference | Implemented model features |
| --- | --- | --- |
| Filmosound 385 | Bell & Howell 385 M1 08855, US 6V6GT version; 5879 gain stage, 12AX7 phase/preamp stages, 2x6V6GT push-pull output, 5Y3 rectifier | Approximate pentode gain/cathode state, volume, opposing tone shelves, triode load-line stage, coupling, cathode-biased push-pull stage, sag, output/bias trim. Projector oscillator and projector-specific circuits excluded. |
| Silvertone 1484 Twin Twelve | Sears chassis 185.11040; 12AX7 preamp, 6CG7/6FQ7 stage, 6L6GC pair, silicon rectification | Channel-selectable separate settings, independent volume/bass/treble, Channel 2 reverb and tremolo, approximate preamp/driver and fixed-bias push-pull stage. Output trim, sag and bias are software-only. |
| American 1x12 P12Q | Proposed Filmosound guitar conversion cabinet, not an assertion of projector-original speaker | Separate parametric speaker/enclosure voicing, existing single-speaker photograph reused as proxy. |
| Silvertone 2x12 C12Q | Original-style Twin Twelve pair of 8-ohm Jensen C12Q ceramic speakers | Separate parametric speaker/enclosure voicing; existing vintage 2x12 photograph reused as proxy. |

These are **circuit-informed reduced-order prototypes**, not validated exact circuit solutions. The Filmo dual-ganged passive network is represented by shelves rather than a solved original network; actual transformer, pentode and phase-inverter response, Silvertone channel and reverb transducer behavior, rail dynamics, loudspeaker impedance and measured cabinet IRs are not established. Reverb is a simple feedback delay proxy. The user-supplied head and close-up panel photos are included with live controls, including the distinctive exposed Filmo chassis. They are not measurement evidence. The 25 Hendrix song plans remain research-only; no song presets were added or replaced.

Primary references:
- Bell & Howell service manual: https://www.film-tech.com/warehouse/manuals/BH384385398399.pdf#page=32
- Bell & Howell bulletin: https://www.film-tech.com/warehouse/manuals/BHSERVSCHE.pdf#page=6
- Sears original schematic: https://el34world.com/charts/Schematics/Files/Silvertone/Silvertone.pdf#page=7
- Corrected revision (requires full component reconciliation): https://www.silvertoneworld.net/amplifiers/1484/1484_schematic.html
- Surviving original C12Q cabinet example: https://2kool4skool.com/guitar-bass/amplifiers/electric-guitar-amplifiers/guitar-amplifier-heads/tube-guitar-amplifier-heads/1963-silvertone-1484-twin-twelve-tube-amplifier-head-and-2x12-cab-with-original-jensen-c12q-c7506-2-speakers/

## Verification
- All 132 preset renders compared with the previous build, 4,325,376 bytes identical. SHA-256 e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e.
- Both new amplifier models passed finite output, silence, tone and switch-response checks at 44.1, 48, 96 and 192 kHz. Both cabinets are exercised in the rig engine using dual-cab routing, and the new faceplate geometry is checked at supported sizes. CPU latency and circuit matching are not established.
- All 34 portable C++ test programs and all six static Python source audits passed. Automated source checks verify legacy voicing activation only on explicit switch click, rotary MIC-only guide retention, version, default ASIO, all six original-photo/derived-shell assets, and append-only parameter creation.
- Windows VST3/native compilation, DAW state restoration, GUI rendering, click hit testing, native ASIO and listening through physical hardware require validation on the target PC. The combined source packaging is additionally checked for both build paths, stable plugin identifiers, identical shared source and all input assets.

## Target PC acceptance checklist
1. Extract to a fresh directory; close the running standalone and run build-native-windows-x64.bat. Confirm that compilation, CTest and native --self-test all pass; then run dist-native/Vintage Blues Tone Studio Standalone.exe.
2. Confirm v0.21.2 in the header. Select the Fractal ASIO driver, correct dry input and output pair. Verify restored session and blank preset dropdown.
3. Select Blackface Super, 15 and Twin in each signal chain. With an Original/Legacy voicing, click Channel, Bright and Input, confirm respective lever/text movement and switch to AB763 mode. Confirm settings persist on navigation and saving/reopening. Return to original voicing and verify that untouched older factory presets load as before.
4. In Vibratone, select Original, Leslie 16 and Dual Rotor, including Slow/Fast/Stop. Verify there are no spin lines even with Guides on; the MIC placement handle remains available on supported rotary models.
5. Select each new amp and matching cabinet; operate both Silvertone channel settings, reverb and tremolo, and Filmo volume/tone. Verify panel alignment, control response, standby and state restoration. Listen at safe volume, beginning on a single chain and increasing the buffer if needed.

## VST3 target PC acceptance
Run build-windows-x64.bat, back up and replace the complete prior VST3 bundle in the scanned folder, rescan the DAW, and verify 0.21.2. Test saved sessions, existing parameter automation, all four stereo stem buses, the new amp and cab selections, Blackface toggles and rotary graphics. The native ASIO driver is managed by the DAW when using VST3.
