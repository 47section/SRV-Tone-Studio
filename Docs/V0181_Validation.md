# v0.18.1 — Consolidation and Tone Lane artwork

## Scope and compatibility

No factory program, amp model, cabinet model, pedal model, user preset,
external NAM/IR setting, or favorite key was deleted. Raw slot indices 0–111
and their stable IDs are unchanged. 20 new slots (112–131) supply separately
selectable revisions. The browser presents the canonical version in the normal
artist menus and keeps the 59 superseded versions in each artist's Legacy
archive. The original 39 archive candidates from the prior audit plus 20
sources of new revisions account for 59 archived slots. Every archive entry
loads its original raw slot, not a redirect. Browsing/searching/Favorites do
not change the actual audio. The host may still expose every program in its
own program selector; this is intentional for session compatibility.

| Artist | Existing slots | Added revision slots | Primary | Archive |
|---|---:|---:|---:|---:|
| Stevie Ray Vaughan | 77 | 14 | 51 | 40 |
| Eric Clapton | 35 | 6 | 22 | 19 |
| Total | 112 | 20 | 73 | 59 |

Primary SRV groups: 26 researched songs (four with updated rotary), six
modern live/signature rigs, 11 alternate multi-amp rigs, six circuit rigs,
two measured-reference presets. Clapton: 18 song/era tones, four optional
experiments. The full 132-row map is in V0181_Preset_Map.csv, with both raw
index and stable ID, old and primary names, revision kind and trim.

## Changes and limitations

- Six previously unmatched SRV legacy presets move to the four-lane engine
  with one active lane, the same underlying amp and cab models, and the
  equivalent independent pedals. The three Blackface 0/1 cases engage the
  existing AB763 circuit solver. The original Tweed, Club and germanium fuzz
  voicings remain rather than assuming that unrelated new models are accurate
  replacements. The existing Raw Blues Fuzz is NOT replaced by the Fuzz Face:
  a trial showed materially different dynamics and output.
- Eight SRV rotary rigs enable the existing Leslie 16 / Vibratone algorithm;
  route, speed, cab and mic choices are maintained, with 25% Direct where
  crossover is selected and 0% on dedicated rotary-only lanes. This is an
  acoustic model, not a measured cabinet capture.
- Primary Clapton presets prefer the new era amp/cab and wah variants already
  present in v0.18.0. Four Beano songs retain the existing Bluesbreaker 1962
  circuit and its 4x12 substitute; no unsupported cabinet substitution.
  Why Does Love Got to Be So Sad now has a separate Champ 5F1/1x8 preset.
- Five Clapton presets were adjusted for significant synthetic level mismatch.
  These adjustments use mixer/output gain, not amplifier Drive or guitar
  input gain. All prior proxy and pre-calibration versions remain archived.
- No silent substitution of SRV's Steel String Clean/Dumbleland stand-in with
  SSS #002, British Major with Super Lead, or silicon fuzz with germanium.
  The global wah topology remains unchanged; dedicated period wahs are lane
  devices. The evidence label explains estimates versus calibration.
- Seven additional preview faceplates are embedded as lossless PNGs. They
  are newly generated artwork depicting equipment-style hardware, not exact
  photos. The real controls and model name remain in the existing UI. The
  photographs are fitted without stretch and the power-off lens is masked.

## Reproducible level calibration

Two distinct 48 kHz synthetic stereo guitar-like inputs were used: a 4096
sample 110/870 Hz two-tone signal and a 0.5 second decaying 147/220/660/1320 Hz
signal. Left/right input ratio was 1:0.8, as in earlier regression checks.
The mean of both old-to-new RMS discrepancies determined trim (0.1 dB steps)
with a test-input peak bound; large compensation is split between main and
lane faders. The revised presets were tested again at 3x input amplitude.
The table is nominal output trim, not a tonal accuracy measurement.

| Prior tone | New revision | Trim dB | Note |
|---|---|---:|---|
| Tales of Brave Ulysses | JTM45/100 + Clyde McCoy | +11.3 | Level calibration |
| Badge | JTM45/100 + dual rotor | +4.4 | Live-style estimate |
| Presence of the Lord | Dual Showman + V846 | +23.8 | Level calibration |
| Layla | Champ 5F1 + 1x8 | +10.9 | Level calibration |
| Bell Bottom Blues | Blackface Champ + 1x8 | +24.8 | Level calibration |
| Why Does Love Got to Be So Sad | Champ 5F1 + 1x8 | +10.8 | New amp/cab interpretation |

The new offline test verifies every revision's RMS difference stays within
1.5 dB against its selected reference on both calibration signals, normal
input peak below 0.86 FS, 3x test input peak below 0.98 FS, and finite audio
at 44.1, 48, 96 and 192 kHz. These are bounded tests, not guarantees at every
signal level or in all host conditions. No recorded DI or hardware capture
was supplied for listening matching in this release.

## Windows acceptance checklist

1. Back up the previously installed VST3 and important saved sessions.
2. Extract into a new directory and run build-windows-x64.bat; install the
   complete built VST3 bundle. Rescan in REAPER, verify the header says v0.18.1.
3. Open a prior project containing an original song, confirm its settings
   remain unchanged, and check a saved favorite pointing to an archived tone.
4. On Mixer select each of the seven new amp models on each Tone Lane; confirm
   the correct panel, on/off pilot, clean photo contrast, and resize up/down
   without clipping. The summary knobs are intentionally non-interactive.
5. Navigate artist groups, search for archived and current versions of a
   song, audition them with the same recorded DI at matched monitor level,
   and save a new user preset. Favorites may contain both versions.
6. Compare the six Clapton revisions above and SRV rotary at matched level.
   Report any tonal differences that need correction before considering
   permanent deletion. No permanent deletion is recommended without listening
   approval. Keep the original hardware-family models available for user rigs.

The Linux workspace has no MSVC/JUCE Windows build toolchain or running DAW;
native Windows compilation, live GUI rendering, and subjective guitar/recording
tone verification must be performed on the target system.

## Actual automated validation results

- 23 independent C++ test executables passed (22 earlier suites and the new
  test_v0181). The UI source/asset audit passed.
- All 112 v0.18.0 factory outputs, rendered with the same 48 kHz 4096-sample
  stimulus, match exactly byte-for-byte in the first 3,670,016 bytes of the
  v0.18.1 regression export. Baseline SHA-256:
  1c77b74bcf5fe19a593aa79b4f82a3d950e8510388cec7ed15c198738e98cebf.
- New revisions: two synthetic level measurements per preset and four
  sample rates passed; peak and gain checks also passed. See
  V0181_Revision_Test_Results.txt for per-preset measurements.
- Source tests validate stable program ID round-tripping, all primary/legacy
  mappings, 73 primary rigs in Multi-amp mode and each of the seven new
  panel/lens mappings and aspect-fit bounds.
