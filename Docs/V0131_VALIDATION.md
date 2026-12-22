# v0.13.1 validation
## Implementation
- Main bus DSP gains use mainLeft, mainRight, existing mainLevel, and legacyMainLevel. Independent trims and the master are smoothed over the existing 14 ms time constant. The original legacy engine ignored mainLevel; its new master starts at unity. A shared limiter/headroom stage remains in multi mode; boosting either side may engage shared stereo protection. Main bus meters capture peaks **after** final output processing, not lane peaks. Legacy master uses the existing bounded soft ceiling when a gain is non-unity.
- All independent board displays use displayedPedalMask and FX displays use fxMask. Add/Remove act on installed masks rather than on the active wet mix. The switch preserves the install mask. The old fixed global rack gains an optional saved install mask (-1 = old inferred behavior); its switch does not remove a card. Fixed legacy lane pedal selection remains a compatibility mode.
- The Precision view uses StudioRoomArt::paintCabinet with the same decoded transparent cabinet sprites as the Studio renderer. Unsupplied high-power/British cabinets retain illustrated fallbacks. No microphone thumbnails are loaded in Precision. The old source photos remain in Assets/CabMic but are not embedded as a second image bank.
- Appended four host parameters after the existing 711; schema 12 restores schema 2–11 with neutral new gains and automatic inferred old rack mask. Existing schema 11 states keep their explicit installation masks; previous hidden but installed cards may now appear. Factory recall materializes only the used devices and original signal order. Old fixed-topology board mode is not automatically converted to a different sounding circuit.
- VST3 ID, existing parameter ranges, 32 samples rig latency, four stereo stems, factory ordering and NAM/IR state unchanged.

## Verification
- 77 factory renders at 48 kHz: original v0.13.0 reference and final v0.13.1 output SHA-256 checked against prior digest; identical sample stream (2,523,136 bytes).
- v0.13.1 portable tests: stereo gains, relative balance, unchanged separate stems, mono behavior, stem-only routing, installed-versus-active masks, reordering standby devices, legacy rack configured/installed behavior, 2,132 mixer layouts at all supported editor sizes, 44.1/48/96/192 kHz.
- Precision geometry tests cover 224 cabinet/IR/NAM states and 1,066 layout sizes. Studio mic position/drag tests remain unchanged.
- ASCII and static editor attachment / mask / meter / image wiring audit.
- Windows build and visual/audio acceptance are pending: this Linux workspace has the portable C++ compiler but no MSVC, JUCE or CMake. Run build-windows-x64.bat with the existing Windows toolchain. See README checklist and V0131_TEST_LOG.txt for recorded output.
