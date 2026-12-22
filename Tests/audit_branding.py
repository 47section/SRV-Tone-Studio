"""Check product naming, old identity and standalone state path."""
from pathlib import Path
r = Path(__file__).resolve().parents[1]
def s(f): return (r/f).read_text()
cm = s("CMakeLists.txt")
editor = s("Source/PluginEditor.cpp")
app = s("Source/Native/StandaloneApp.cpp")
assert 'VERSION 0.21.10' in cm
assert 'PRODUCT_NAME "Vintage Blues Tone Studio"' in cm
assert 'PRODUCT_NAME "Vintage Blues Tone Studio Standalone"' in cm
assert 'COMPANY_NAME "Blues Tone Studio"' in cm
for identity in ('BUNDLE_ID "com.srvtonestudio.plugin"', 'BUNDLE_ID "com.srvtonestudio.standalone"', 'PLUGIN_MANUFACTURER_CODE SRVT', 'PLUGIN_CODE SRV1'):
    assert identity in cm
assert 'return "Vintage Blues Tone Studio"' in s("Source/PluginProcessor.h")
assert 'g.drawText("Vintage Blues Tone Studio",24,12,440,35' in editor
assert 'v0.21.10  |' in editor and 'Rectangle<float>(470,15,430,30)' in editor
assert 24+440 < 470 and 470+430 < 1013
assert 'getChildFile("SRV Tone Studio").getChildFile("Presets")' in editor
assert 'getChildFile("SRV Tone Studio").getChildFile("Standalone")' in app
assert 'Vintage Blues Tone Studio - Standalone v0.21.10' in app
assert 'return "Vintage Blues Tone Studio Standalone"' in app and 'return "0.21.10"' in app
assert 'Vintage Blues Tone Studio Standalone.exe' in s("build-native-windows-x64.bat")
assert 'Vintage Blues Tone Studio Standalone.exe' in s(".github/workflows/windows-native.yml")
assert "Vintage Blues Tone Studio.vst3" in s("build-windows-x64.bat")
assert "Vintage Blues Tone Studio.vst3/Contents/x86_64-win/Vintage Blues Tone Studio.vst3" in s(".github/workflows/windows-vst3.yml")
assert "standalone-only release" not in cm
print("v0.21.10 branding, identity, header bounds, state paths, Windows scripts and CI paths passed.")
