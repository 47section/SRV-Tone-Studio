# v0.14.0 validation

## Implementation
- Photo-source mappings for all ten lane pedal types, all 1--10 installed counts, and original fixed-topology lane pedal groups.
- Five photo-derived case masks, two photographed rotating knob styles and two metal footswitch styles. Independent board LEDs read real toggle state. The original APVTS attachments, installed-device masks, drag ordering and bypass/standby remain intact. Case backgrounds cache by device/size/title/control mode; no new image processing on the audio thread. Legacy selectors retain their existing control behavior.
- When Condenser is selected, the Studio renderer draws the actual supplied condenser picture (lossless PNG with geometric clip mask) instead of the former illustrated fallback. The photo crop dimensions and relative grille capsule and suspension mount anchors are shared with the portable geometry. Drag and distance calculations still reference identical capsule parameters. Both slots orient the side mount toward the respective stand. Precision microphone photos remain removed.
- Global rack, Effects, Mixer, Amplifier, DSP, processing, plugin identity, 715 parameter IDs and schema 12 unchanged. No claims of new circuit emulation. All four supplied pedal-reference attachments were read; the two finished-pedal photos were byte-identical and are embedded once.

## Portable verification
- All prior audio and layout suites plus v0.14 test target (17 suites total).
- 10,660 board layouts, 586,300 device/card placements, 25,584 legacy card layouts checked at all supported editor sizes; crop regions constrained to original image dimensions; title/knob/button regions do not overlap; every pedal can occupy every chain position.
- 4,500 Studio microphone poses (all three types), 27,000 relative drag/clamp checks, 64 independent parameter IDs and 1,066 Studio layouts.
- Source audit verifies embedded image assets, live parameter attachment, standby, condenser rendering path and existing rack/Precision behavior.
- DSP directory and PluginProcessor.cpp/.h are byte-identical to v0.13.1. Factory render 77 programs, identical 2,523,136-byte sample stream; SHA-256 1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8.

## Native acceptance (pending)
This environment has g++ but no Windows MSVC/JUCE/CMake build toolchain. The portable tests do not validate native JUCE compilation, photograph appearance or precise mouse interaction in REAPER; user should run the provided build and acceptance checklist. Photo masks are manually fitted to the actual supplied source geometry; exact appearance at individual Windows display-scaling settings should be verified. 
