# Blues Tone Studio v0.15.0 validation

## Graphics

User screenshot showed washed-out case and knob photos, while LED and metal footswitch were clearer. The prior case renderer used a black fill with 0.35 alpha for a shadow, then drew the original photo without changing graphics opacity; the knob renderer similarly drew its photo after a 0.29-alpha shadow. The compositing pass also inherited the parent graphics state. The new renderer explicitly sets 1.0 opacity for photo draws, wraps photo/control drawing in scoped graphics state, and uses high-quality resampling of the original masked image directly into the device context rather than a cached editor-resolution plate. Original PNG assets and mask/geometry data are unchanged. There are no changes to pedal parameters, LEDs, bypass, control values, or chain order.

Native Windows display-scale rendering, visual sharpness, and editor CPU usage still require interactive testing. No Windows or JUCE GUI was available in the validation environment.

## Artist organization

- Artists > Stevie Ray Vaughan: Original rigs (original song tones, multi-amp rigs, circuit rigs), Researched songs (existing album submenus), Measured references.
- Artists > Eric Clapton: empty factory bank, with an explicit open-bank navigation item that changes only the browser. No fabricated Clapton model or preset was added.
- User and Favorites continue to load existing files and stable factory IDs. Factory menu ID remains host index + 1.
- The independent browser test verifies 77 existing factory indices / stable IDs, artist filters, user/favorites inclusion, and the non-program navigation ID. Text/source audit checks UI wiring and image opacity reset.

## Compatibility

The display name, product/bundle filename, and vendor display name are rebranded. Original CMake target, VST manufacturer code SRVT, plugin code SRV1, bundle identifier com.srvtonestudio.plugin, parameter IDs, data schema and preset directory/extension are retained. DSP and PluginProcessor.h/.cpp are unchanged from v0.14.0. A DAW may still cache the old module filename. Back up projects and test the renamed plugin with a single bundle installed before replacing production sessions.

See V015_TEST_LOG.txt for the actual portable test results. The native Windows x64 VST3 build, REAPER project restore and appearance have not yet been verified.
