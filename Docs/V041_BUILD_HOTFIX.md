# v0.4.1 — MSVC build hotfix

Reported failure: C2666 in Source/DeviceArt.h, where the dynamic microphone
drawing mixed float coordinates with integer dimensions in a call to
Graphics::fillRect. Either the int or float overload could be selected.

Old:
    g.fillRect(x-6,y-9,12,2);

Corrected:
    g.fillRect(juce::Rectangle<float>(x-6.0f,y-9.0f,12.0f,2.0f));

The other fillRect call (PluginEditor.cpp, all four arguments int) is
unambiguous. No other mixed-type fillRect calls were found. Version number
updated in CMake and UI. DSP code, presets, parameters, plugin identity and
serialization schema are unchanged.

Verification:
- Minimal C++17 overload test: old expression rejected as ambiguous;
  corrected expression compiled against representative int/float rectangle
  overloads. This is an overload check, not a real JUCE or MSVC build.
- All DSP files byte-identical to v0.4.0.
- All three DSP test executables rebuilt with g++ C++17 -O3 and passed.
  Windows VST3 compilation and REAPER loading remain to be verified.

Extract the hotfix into a fresh directory and run build-windows-x64.bat.
Alternatively, apply the one-line change in your existing source directory
and rerun the same command to reuse the existing JUCE checkout and build cache.
