# Rotary cabinet artwork (v0.20.4)
 
The default Dual Rotor view preserves the user's original Gemini GIF artwork,
replacing the v0.20.3 3D reconstruction. The original GIF is included as
Source/Gemini_Rotary_Original.gif (360 x 640, 30 frames, 100 ms per frame).
 
- The stationary photo is original frame 0, cropped y=62..586; an anti-aliased
  silhouette removes the plain background. No replacement cabinet or motor
  geometry is introduced.
- The horn strip is 30 original 238 x 158 crops in a 6 x 5 atlas, origin
  (49,44) in the 360 x 524 canvas. The drum is 30 original 235 x 158 crops
  in a 6 x 5 atlas, origin (54,272). Both are feathered only around the
  edges so the stationary cabinet and speaker remain intact. All visible
  source RGB values in the tiles were verified against the GIF.
- Both assemblies independently select their source poses from actual DSP
  motor phase. Because the footage shows incomplete turns, a 58-step
  forward/reverse loop avoids an abrupt final-to-first cut. It does not
  portray literal full rotations and may have original internal pose changes.
  The precise phase and RPM guides continue to use live DSP values.
- The 60 Hz visual timer only runs on the Vibratone page; actual update rate
  depends on the host/message thread. Bypass freezes the last displayed
  phase; full-rig NAM still bypasses the rotary. MIC controls are unchanged.
- The source image and atlases load on demand. The previous 3D reconstruction atlases
  are not embedded in this release; earlier classic dual-rotor assets remain
  a fallback should the Gemini base fail to decode. Single rotor artwork is
  unchanged. The user can rebuild the photo assets with ImageMagick 7 by
  running Source/rebuild_photo.sh, but this is not needed to compile.
- Native resolution is intentionally retained, allowing normal interface
  resampling without introducing synthetic image detail.

This artwork change does not modify audio, signal flow, or parameters.
