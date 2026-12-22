# Blues Tone Studio - Eric Clapton, 1960-1979
## Evidence and tone-development roadmap (v0.17.0)

This is a historical gear study and original set of tone starting points, not a claim of measured waveform matching or recovered studio knob settings. Many songs have no surviving track-by-track session records. The names are for identification. Distinguish recording equipment from concert equipment and Clapton's guitar from other guitarists' parts.

| Era and record | Documented/significant equipment | Song candidates and settings direction | Current implementation |
|---|---|---|---|
| 1963-65, Yardbirds | Fender Telecaster and Vox AC30 documented in period gear histories | Smokestack Lightning (1964 live); I Ain't Got You (1964 recording): bright single coils; moderate drive; no unverified pedals | British Club Clean / American 2x12, proxy only; AC30 Top Boost and alnico 2x12 needed |
| 1966, John Mayall Blues Breakers with Eric Clapton ("Beano") | Gibson Les Paul, early Marshall 1962/JTM45 2x12 KT66 combo pushed loudly; producer Mike Vernon disputes use of pedals | All Your Love; Hideaway; Steppin' Out; Double Crossing Time. Pickup and EQ suggestions differ by part; no booster by default | Existing v0.16 1962 KT66 circuit; British 4x12 provisional; substitute your own 2x12 British alnico/ceramic IR |
| 1966-69, Cream | 100W Marshall JTM45/100 and later Marshall stacks, 4x12 cabinets; period Vox wah; SG/Les Paul/ES-335 | Sunshine of Your Love (1967): normal channel, neck humbucker, rolled-down guitar tone; Tales of Brave Ulysses (1967) and White Room (1968): manual wah; Crossroads (1968 live): driven stack; Badge (1969): optional 1970s live-style rotary, studio bridge part not attributed | 1962 KT66 model with 4x12 as related but lower-powered proxy. Two 4x12 stacks are not equivalent to two separate amp recordings. British Major is 200W, NOT the JTM45/100 |
| 1969, Blind Faith | Fender Dual Showman heads documented in tour gear/provenance; exact studio rig uncertain | Presence of the Lord: clear wah-driven solo; Had to Cry Today: electric rock tone candidate, not a proven amp chain | Twin AB763 family substitute; manual wah; 2x12 American provisional |
| 1970, Derek and the Dominos | Clapton recounts Fender Champs in the Layla studio sessions; Brownie Strat; producer Tom Dowd remembered small Fenders. Exact Champ revision and speaker not consistently established; Duane Allman's guitar is separate | Layla, Bell Bottom Blues, Why Does Love Got to Be So Sad: small driven amp and single coils. Other candidates: Little Wing, Key to the Highway, Have You Ever Loved a Woman | Tweed 4x10 / 2x12 as proxy only. Need 5F1 and later Champ variants, single 8-inch speaker (and a 12-inch option for reported modified amps) |
| 1970-74 solo | Fender-era stage and studio rigs varied; public evidence does not establish one amplifier for every song | After Midnight, Let It Rain (1970); I Shot the Sheriff (1974). Focus on single-coil response, moderate drive, sparse effects | I Shot the Sheriff uses Twin family as era proxy; no assumed modern overdrive |
| 1976-79 solo and tours | Clapton named Music Man HD-130 Reverb as a favorite in his 1976 interview. Modified HD-130, open-back cabinets and Leslie with JBL components, footswitch fast/slow or direct blend and Crybaby wah reported by Where's Eric! | 1977 Slowhand: Cocaine, Wonderful Tonight, Lay Down Sally, The Core, Mean Old Frisco. Music Man is an era rig, not proof of each recorded chain. Later live Badge rotary approach. | Cocaine and Wonderful Tonight in current bank use Twin-family proxy; no claim on precise track amp. HD-130 circuit and JBL open-back 2x12 are missing |

## Equipment gap analysis in priority order

1. **Marshall JTM45/100 (KT66)**: dedicated circuit and 1960B 4x12 greenback/period speakers. Later 100W EL34 Super Lead option as separate variant, not 200W Major.
2. **Fender Champ**: early 5F1 single-ended 6V6 and later black/silverface Champ as separate circuits, 1x8 cabinet; use measured or licensed user IR/captures. Brownie/Layla priority.
3. **Music Man HD-130 Reverb**: hybrid solid-state preamp and tube output, early phase-inverter variant vs later revision, master gain, mid-boost modification only when documented, open-back JBL cabinet. Prioritize 1976-79. 
4. **Vox AC30**: period non-Top Boost and Top Boost variation, EL84 output, 2x12 alnico. Yardbirds recordings are less certain than period rig.
5. **Fender Dual Showman Reverb**: high-power clean Fender circuit, 2x15 JBL or period 2x12. Current Twin is a related approximation, not exact.
6. **British 2x12 open-back period speakers**: Beano; the precise speaker complement is disputed. Add multiple measured cabinet IRs and avoid declaring a specific one definitive without evidence.

Pedals/effects:
- **Vox-style early wah** (top priority): existing manual/envelope wah is a simplified SVF, not yet a measured Vox Clyde McCoy/V846 circuit. Implement inductor, transistor stages, treadle pot loading, adjustable sweep, real manual controller. Cry Baby variant for late 1970s; use documented circuit revisions. No envelope wah in factory Clapton rigs.
- **Dallas Rangemaster germanium treble booster**: optional experiment with input/pickup interaction, treble-biased filter, transistor bias and clipping. Beano producer disputes pedals. Do not assign to Beano or Cream by default.
- **Period fuzz**: germanium and silicon fuzz already available, but simplified nonlinear approximations. Historical gear chronology reports occasional fuzz without proving brand or track. Fuzz Face and Tone Bender variant circuit models are optional research targets, not default Clapton gear.
- **Rotary/Leslie**: existing processor/rotary path available. Improve model for full Leslie vs Vibratone, dual path and JBL response; calibrate against actual live-era cabinet/capture. Keep separate from generic chorus.
- **Tape echo, spring/room reverb**: existing effects useful as studio ambience. No unsupported claims that a particular unit was on a given original track. Boss chorus and MXR delay are documented in a 1982 rig article, outside this 1960-79 scope, so not retroactively attributed here.
- Do not make the three modern pedals below period defaults. They are optional modern tools for attaining driven blues feel at lower input/amp levels.

## v0.17.0 program bank

Artists > Eric Clapton > era. 18 appended starting-point presets; 77 SRV entries unchanged. Preset evidence tooltip states model limitations. The only existing directly relevant new circuit is the 1962 KT66 amp; its cabinet is a substitute. "Proxy" means the named amp/speaker is still missing or artist attribution is uncertain. All presets enable one lane initially; user can add a second lane for stage-rig experiments, measure level/phase, or choose a matching NAM capture. Manual wah presets require movement of the treadle and do not pretend to replicate Clapton's performance.

## Evidence sources

- Eric Clapton, Guitar World interview, "Blues Power": direct account of Fender Champ during Layla, 1967 wah purchase/use on Tales of Brave Ulysses, and guitar tone control technique. https://www.guitarworld.com/features/eric-clapton-blues-power
- Guitar.com, "Guitar Legends: Eric Clapton - the birth of a legend": Yardbirds AC30, Beano 1962, 100W Cream backline, Vox wah and Mike Vernon's rejection of Beano pedal use. https://guitar.com/features/guitar-legends-eric-clapton-part-1/
- Where's Eric!, historical rig chronology: https://whereseric.com/faq/eric-claptons-guitar-amp-and-equipment-set-historical/
- Guitar World, Chris Gill, Sunshine of Your Love tone analysis: https://www.guitarworld.com/features/eric-clapton-cream-sunshine-of-your-love-tone
- Christie's, 1964 SG "The Fool" lot provenance: https://www.christies.com/lot/eric-clapton-a-gibson-sg-standard-guitar-known-as-the-fool--6573397
- Guitar World, track discussions including White Room: https://www.guitarworld.com/artists/ec-listening-eric-claptons-50-greatest-guitar-moments
- Louder, Presence of the Lord track discussion: https://www.loudersound.com/features/the-20-best-eric-clapton-songs
- GuitarPlayer, Layla oral history and uncertain amp details: https://www.guitarplayer.com/players/an-oral-history-of-derek-and-the-dominos-layla
- Guitar World, 1970s history/engineer interview: https://www.guitarworld.com/features/eric-clapton-in-the-1970s
- GuitarPlayer, published 1976 Clapton interview: https://www.guitarplayer.com/guitarists/eric-clapton-revealed-why-hed-grown-tired-of-endless-guitar-solos-in-this-1976-interview-youre-just-repeating-yourself-over-and-over-again
- MusicRadar, auction of Music Man amps, mods and provenance: https://www.musicradar.com/news/guitars/eric-claptons-charity-guitar-auction-raises-2-15-million-396357
- Rock Hall, Slowhand record credits and 1977 recording date: https://catalog.rockhall.com/rrhof-ais/Details/fullCatalogue/200002563

Confidence levels: first-person use of rig or wah = strong evidence for era/session; guitar auction, gear chronology, editorial technical account = secondary evidence; song settings and amp/cab substitutions = estimates; no original recordings, proprietary amp captures or schematic drawings distributed.
