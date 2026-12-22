# Vintage Blues Tone Studio v0.21.0 — artist framework and blank startup preset selector

## Release scope
Shared VST3/native editor: the first selector still opens on Artists; the second opens blank with no preset placeholder or automatic selected name. The actual tone, host factory program and stored/loaded session are not modified. With a new editor, even a late DAW state restore or filter refresh leaves the text blank. Explicit factory selection or a successful user preset load/save enables the name until the editor is closed. If subsequently filtered out, the selection is blank until the filter admits it again. Host changes after an explicit selection continue to refresh the display. Failed user file loads restore the previous display. The internal default factory index 49 is deliberately unchanged; this is a user-interface change, not a new empty audio rig. Standalone session restore and monitor safety behavior are unchanged.

The Jimi Hendrix artist selector and Artists submenu are available. The disabled research-only notice is not a host program or a preset, including in Favorites. The 25 proposed songs and 20 revision-specific reference records are maintained in JSON engineering manifests; all new models, new artwork and actual song presets await the next phases. No new runtime model IDs, parameters, preset indices or state-schema changes were made. 112 explicitly catalogued permanent original IDs plus 20 inherited revision records cover all 132 existing presets (91 SRV, 41 Clapton; 73 primary and 59 archive). Existing SRV Voodoo Child covers remain SRV. The old artist order, favorite keys, settings directories and archive navigation are retained. An unclassified future original is not silently attributed to another artist.

## Verification performed
- All 32 portable C++ tests/standalone audits compiled with GCC -O2 -std=c++17, assertions active, and exited successfully (31 previous suites plus Tests/test_v021.cpp).
- Tests/audit_ui_text.py, Tests/audit_native_source.py, Tests/audit_branding.py and Tests/audit_v021_framework.py all passed.
- New tests cover unique permanent metadata IDs, all legacy sources and revisions, exact artist/primary/archive assignments, user/favorites filters, disabled research notice, blank/reopened/filter state, explicit preset selection, manifest referential integrity and no premature runtime IDs.
- Every DSP source file and existing artwork asset is byte-identical to v0.20.5. The processor source/header, persisted state and factory data are unchanged.
- Rendered all 132 factory presets at 48 kHz using Tests/render_all.cpp. Output size 4,325,376 bytes; exact byte comparison against v0.20.5 passed. SHA-256: e5c0893309aab34c176c21a949b1d9b8f8b25f168b93ae5544d09097f1ad473e.
- Build-script names, VST3/vendor/bundle identity and standalone entry point are preserved. New C++ test is included in each CMake/CTest build with assertions enabled. The local portable environment lacks CMake, JUCE and Windows/MSVC runtime; CMake/CTest orchestration, compiled Windows plugin/native app and live JUCE UI are **not tested here**. Portable C++ tests and source wiring audits are not a substitute for Windows acceptance.

## Windows acceptance checklist
Extract to a fresh directory. Back up old bundle, DAW projects and user application data. Run build-windows-x64.bat and build-native-windows-x64.bat as appropriate. Generated names are unchanged from v0.20.5: dist/Vintage Blues Tone Studio.vst3 and dist-native/Vintage Blues Tone Studio Standalone.exe. Avoid simultaneous copies of the same-ID VST3 under scanned folders. Check in the host and native app:

1. Fresh app launch: first selector Artists; second empty; no Texas Flood / Studio or "Select preset" placeholder text. Confirm audio is still the existing default/session-restored rig; standalone starts muted.
2. Restore a prior DAW project/standalone session; reopen editor independently; second selector remains blank even after timer refresh.
3. Search and browse artist or user/favorites bank before selecting: still blank; no change to sound. Hendrix bank provides a disabled research-only notice; no factory sound is loaded by the notice.
4. Explicitly choose Texas Flood / Studio or any factory from its submenu: name appears; intended rig and controls load; filter by another artist then return to see its name again. Try a restored user preset and save/export; name appears. Failed user file load does not activate a new selection.
5. Confirm factory archive and favorites still address the original IDs and NAM captures/user files are available. Check old project automation and audio, with the original Gemini rotary images.
6. Close/reopen app or VST3 editor: name blank again, existing audio preserved. Test both WASAPI/ASIO and DAW playback on Windows. See existing standalone guide and v0.20.5 install/rollback notes.

Next engineering release: v0.21.1 Hendrix-era amplifier, speaker and pedal circuit implementation. Exact hardware matching requires the independent source/netlist/bench gates documented in the circuit reference manifest; no claim of matching has been made.
