# v0.5.0 — gear evidence and song-bank audit

The 26 added programs are authored starting points, NOT recovered session presets or exact record matches. Earlier 50 programs retain their names, indices and configurations. Researched songs groups new presets by album; Original rigs retains earlier presets. Header notes describe confidence. Actual input voltage, guitar, speakers, mic geometry, production and exact dial settings remain uncertain.

| Recorded context / songs | Evidence | v0.5 implementation and limitation |
|---|---|---|
| Texas Flood sessions: Texas Flood, Pride and Joy, Love Struck Baby, Tell Me, Testify, Rude Mood, Mary Had a Little Lamb, Lenny | Two Fender Vibroverbs and Dumbleland Special 150W into EV-loaded 4x12; engineer Richard Mullen recalled miking one Vibroverb and the 4x12 with SM57s and a Tube Screamer. Revision/dials uncertain [1]. | Two recorded paths: AB763 1x15 plus Steel String Clean into high-power 4x12 (a Dumbleland stand-in), dynamic mic models, low-gain TS9. EQ estimated; not exact EV12L IR/mic geometry. |
| Pride and Joy and Mary Had a Little Lamb solos | Studio Dimension D documented [2]. | Amp sounds represented; Dimension D studio modulation not implemented yet. |
| Lenny | Lenny guitar, clean tone; exact track amp allocation not established [1]. | Drive off, clean settings, longer spring approximation. |
| Couldn't Stand the Weather, Cold Shot | Fender Vibratone rotary speaker documented [2]. | AB763 lane driving motorized 1x10 slot rotor in crossover/rotary-only routing, second fixed lane. Driver/speed estimates. |
| Tin Pan Alley | Subtle low Leslie effect in lighter break, custom Wirz guitar [3]. | Slow rotor and restrained depth; static preset rather than track-wide reconstruction. |
| Voodoo Child variants | Vox V846 wah on Hendrix covers [2]. | Global wah, optional octave interpretation; no exact evidence for octave on every section. |
| Scuttle Buttin', The Things That I Used to Do | Period rig documented; exact track allocation unconfirmed. | Vibroverb and Super Reverb-style pairing, estimated EQ. |
| Say What! | Dual wah technique reported [2]. | Single programmable/envelope wah approximation. |
| Look at Little Sister, Ain't Gone 'n' Give Up on Love, Change It, Life Without You | 1985 interview describes multi-Fender, Dumble and Leslie rig, not per-track settings [3]. | Period-based combo settings; optional rotary/delay interpretations. |
| Crossfire, Tightrope, The House Is Rockin', Wall of Denial, Leave My Girl Alone | In Step session amp pool includes Twin, Bassman, Vibroverbs, Dumbles and Marshalls, with many combinations [2]; TS10 in late 1980s [2]. | Late-period variants and TS10; not exact track equipment proof. Major, Steel String Clean and Tweed remain behavioral models. |
| Riviera Paradise | Rene Martinez recalls Lenny guitar on recording [4]; exact amp allocation unverified. | Clean Twin AB763 + Steel String Clean, long spring, estimated settings. |

The stage rig chronology supports TS9 through much of 1982–1987 and TS10 from 1988, rather than TS808 for all periods [2]. First album accounts identify the Tube Screamer family, not the precise revision. Typical early TS9 use was a low-drive boost.

## References
1. GuitarPlayer, Texas Flood band/engineer recollections: https://www.guitarplayer.com/players/stevie-ray-vaughan-double-trouble-texas-flood
2. Chris Gill, Guitar World, in-depth gear guide: https://www.guitarworld.com/magazine/blues-power-depth-guide-amps-and-effect-pedals-stevie-ray-vaughan-s-arsenal
3. Guitar World 1985 artist interview reprint: https://www.guitarworld.com/artists/stevie-ray-vaughan-discusses-fame-hendrix-and-his-new-album-soul-soul-1985-guitar-world-interview
4. MusicRadar, guitar tech Rene Martinez interview: https://www.musicradar.com/news/we-enjoyed-each-others-company-a-lot-we-were-in-it-for-the-duration-of-our-lives-stevie-ray-vaughans-tech-rene-martinez-remembers-his-boss-friend-and-blues-guitar-legend

## Circuit research
- AB763 Twin layout/model differences: https://robrobinette.com/images/Guitar/AB763_Models/AB763_Twin_Reverb_Layout_DIYLC.pdf and https://robrobinette.com/AB763_Model_Differences.htm . Twin uses 0.047uF mid cap and mid control both channels. Four power tubes and supply are approximated with more headroom; no full transformer/tube/supply model.
- TS808/TS9/TS10 comparison: https://schematicheaven.org/effects/ts9_ts10_ts808.pdf ; TS10 schematic transcription https://schematicheaven.net/effects/ibanez_ts10_tubescreamer.pdf . Diode-pair feedback KCL solved; TS10 220-ohm input divider modeled; buffers, tone stage, switching and tolerances remain approximations.
