# v0.10.0 — hardware UI, active chains, and full independent ordering

## Changes and decisions

- Default factory global rack: 73 bypassed fronts are explicitly empty and independent. The four active front chains are unchanged; active old-format racks require explicit approximate conversion to independent to reorder, preventing a silent change to their sound.
- GUI derives visible chain from installed/on device masks. Effects additionally require a nonzero mix and an active reverb algorithm/type. Removed or bypassed modules are available in Add, and re-add powers them on. If an effect's wet mix is zero the new instance receives 25% tremolo/reverb or 20% delay. Zero-mix removal happens after mouse release. The Add selector is a same-size labeled toolbar cell.
- One new rank parameter per independent pedalboard (0 = original dynamics before the oversampler; 1..10! = complete 10-device order). The normal pre-input gate/compressor path is unchanged when they occupy the original first two slots. Arbitrary positions use oversampled reduced-order gate and compressor envelopes inside the independent board. Earlier eight-pedal order and IDs stay intact; no assertion that reordered dynamics are circuit-exact. Deliberate rerouting changes the signal and may cause brief switching transients.
- Four new legacy effect reorder opt-in switches. Old legacy presets and projects keep their original order and earlier rotary behavior; an explicit legacy move opts into the selected FX order, with legacy rotor first when reordered. Multi-amp effects retain original rotor/cab placement.
- All nine new parameters are appended after v0.9.2's 702 IDs. State schema 11 reads 2–11; missing newer parameters default to zero. Older plugins cannot restore schema 11, so preserve existing project backups. Plugin ID, four lanes, output buses, NAM/IR and latency unchanged.
- Native JUCE amp head art and toolbar layout, upper-right red lamp reflecting actual lane power, clickable in multi-amp mode; rack ears, metal and recessed slots; original artwork rather than proprietary panel images.

## Portable tests

All eleven standalone C++ suites pass with g++ -std=c++17 -O2 and assertions enabled. Test_circuits initially asserted the old global board type (legacy) for bypassed presets; its assertion was updated to verify the intentional independent empty default, while also verifying that active legacy fronts and all old lane amp/pedal modes were retained. Rerun passed. The new tests verify:

- 125,132 deterministic sample ranks plus final rank of 10! order encodings; round-trip.
- Installed versus powered mask and re-add visibility criteria.
- Original order retains exact base-rate topology; gate and compressor movement changes real audio across four sample rates.
- Legacy FX sequence ignored until explicit opt-in; then order alters actual rendered signal.
- 73 empty global independent factory boards, four active fronts unchanged.
- 711 unique IDs across the parameter families (test_v09), routing, previous circuit/IR/NAM checks retained.

## Preset audio regression

Built the same Tests/render_all.cpp against v0.9.2 and the final v0.10.0 native DSP with g++ -std=c++17 -O2. 77 × 4096 × 2 float samples at 48 kHz, 2,523,136 bytes. Every byte identical.

SHA-256 (both files): 1a1894df070aafb9af148061aabbc1cec1a2dfec12d848a42115838d7b1b3cd8

This is not a claim of bit-level equivalence for arbitrary explicitly reordered custom chains or different compilers. The old base topology remains available.

## Target Windows validation still required

No installed JUCE SDK, CMake executable, Windows MSVC, VST3 host or native plugin GUI render was available in the execution workspace. Source and portable audio tests are verified; full Windows build, actual GUI behavior, scaling, drag/drop and audio quality on the user's machine remain to be checked. See README acceptance checklist. Previous optional benchmark target remains excluded from default builds and retains its explicit DSP include path.
