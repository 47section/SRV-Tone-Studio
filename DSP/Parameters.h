#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <utility>

namespace srv {
enum class Group { Pedals, Amp, Cabinet, Effects };
enum Param : std::size_t {
    input, gate, compression, wahMode, wahPosition, wahMix,
    pedal, pedalDrive, pedalTone, pedalLevel, octave, boost,
    ampModel, drive, master, bass, mid, treble, presence, sag, bias, blend,
    cabModel, microphone, micPosition, cabLowCut, cabHighCut,
    tremolo, tremoloRate, rotary, rotaryRate, delay, delayTime, feedback,
    reverbType, reverb, reverbDecay, output, Count
};

struct Spec {
    const char* id;
    const char* name;
    Group group;
    float min, max, step, def;
    const char* unit;
    const char* choices; // pipe-separated, nullptr for continuous
};

inline constexpr std::array<Spec, Count> specs {{
    {"input", "Input", Group::Pedals, -18,18,0.1f,0,"dB",nullptr},
    {"gate", "Gate", Group::Pedals,0,100,1,0,"%",nullptr},
    {"compression","Compressor",Group::Pedals,0,100,1,10,"%",nullptr},
    {"wahMode","Wah",Group::Pedals,0,2,1,0,"","Off|Manual|Envelope"},
    {"wahPosition","Wah position",Group::Pedals,0,100,1,52,"%",nullptr},
    {"wahMix","Wah mix",Group::Pedals,0,100,1,85,"%",nullptr},
    {"pedal","Drive pedal",Group::Pedals,0,5,1,1,"","Off|808 Overdrive|9 Overdrive|Germanium Fuzz|Silicon Fuzz|Clean Boost"},
    {"pedalDrive","Pedal drive",Group::Pedals,0,10,0.01f,2.4f,"",nullptr},
    {"pedalTone","Pedal tone",Group::Pedals,0,10,0.01f,5.4f,"",nullptr},
    {"pedalLevel","Pedal level",Group::Pedals,-12,18,0.1f,4,"dB",nullptr},
    {"octave","Octave fuzz",Group::Pedals,0,100,1,0,"%",nullptr},
    {"boost","Extra boost",Group::Pedals,0,12,0.1f,0,"dB",nullptr},
    {"ampModel","Amplifier",Group::Amp,0,7,1,0,"","Blackface Super|Blackface 15|Tweed 4x10|Boutique Overdrive|British Major|Steel String Clean|Blackface Twin|British Club Clean"},
    {"drive","Amp drive",Group::Amp,0,10,0.01f,4.2f,"",nullptr},
    {"master","Master",Group::Amp,0,10,0.01f,6.5f,"",nullptr},
    {"bass","Bass",Group::Amp,0,10,0.01f,5.3f,"",nullptr},
    {"mid","Middle",Group::Amp,0,10,0.01f,6.2f,"",nullptr},
    {"treble","Treble",Group::Amp,0,10,0.01f,5.9f,"",nullptr},
    {"presence","Presence",Group::Amp,0,10,0.01f,5.0f,"",nullptr},
    {"sag","Supply sag",Group::Amp,0,100,1,30,"%",nullptr},
    {"bias","Tube bias",Group::Amp,0,100,1,49,"%",nullptr},
    {"blend","Parallel clean",Group::Amp,0,100,1,15,"%",nullptr},
    {"cabModel","Cabinet",Group::Cabinet,0,6,1,0,"","4x10 American|1x15 American|4x12 High Power|2x12 American|4x12 British|Rotating 1x10|Off (external IR)"},
    {"microphone","Microphone",Group::Cabinet,0,2,1,0,"","Dynamic|Ribbon|Condenser"},
    {"micPosition","Mic off-axis",Group::Cabinet,0,100,1,35,"%",nullptr},
    {"cabLowCut","Low cut",Group::Cabinet,35,180,1,72,"Hz",nullptr},
    {"cabHighCut","High cut",Group::Cabinet,3000,10000,10,7200,"Hz",nullptr},
    {"tremolo","Tremolo",Group::Effects,0,100,1,0,"%",nullptr},
    {"tremoloRate","Tremolo rate",Group::Effects,0.5f,10,0.01f,4,"Hz",nullptr},
    {"rotary","Rotary",Group::Effects,0,100,1,0,"%",nullptr},
    {"rotaryRate","Rotor speed",Group::Effects,0.4f,8,0.01f,3.4f,"Hz",nullptr},
    {"delay","Delay",Group::Effects,0,100,1,0,"%",nullptr},
    {"delayTime","Delay time",Group::Effects,45,850,1,300,"ms",nullptr},
    {"feedback","Delay feedback",Group::Effects,0,75,1,25,"%",nullptr},
    {"reverbType","Reverb",Group::Effects,0,2,1,1,"","Off|Spring|Room"},
    {"reverb","Reverb mix",Group::Effects,0,100,1,18,"%",nullptr},
    {"reverbDecay","Reverb decay",Group::Effects,0,100,1,38,"%",nullptr},
    {"output","Output",Group::Effects,-24,6,0.1f,-3,"dB",nullptr}
}};

using Values = std::array<float, Count>;
inline Values defaults() {
    Values p{};
    for (std::size_t i = 0; i < Count; ++i) p[i] = specs[i].def;
    return p;
}
inline float safeValue(std::size_t i, float v) {
    const auto& s = specs[i];
    if (!std::isfinite(v)) return s.def;
    v = std::clamp(v, s.min, s.max);
    return s.choices ? std::round(v) : v;
}
struct Preset { const char* name; const char* pickup; Values values; };
inline Preset makePreset(const char* name, const char* pickup,
                          std::initializer_list<std::pair<Param,float>> edits) {
    Preset p{name, pickup, defaults()};
    for (auto [k,v] : edits) p.values[k] = safeValue(k,v);
    return p;
}
// Independently authored tone targets. These are not recovered historical settings.
inline const std::array<Preset,32>& presets() {
    static const std::array<Preset,32> bank{{
        makePreset("Texas Flood", "Neck", {}),
        makePreset("Pride and Joy", "Neck / middle", {{drive,4.8f},{pedalDrive,1.8f},{mid,6.7f},{bass,4.6f},{reverb,13},{blend,12}}),
        makePreset("Love Struck Baby", "Bridge / middle", {{ampModel,1},{cabModel,1},{drive,5.3f},{pedalDrive,3.5f},{treble,6.5f},{reverb,12}}),
        makePreset("Tell Me", "Neck", {{ampModel,1},{cabModel,1},{drive,4.7f},{pedalDrive,2.8f},{mid,6.8f},{blend,24}}),
        makePreset("Testify", "Neck / bridge", {{ampModel,4},{cabModel,4},{pedal,4},{pedalDrive,5.3f},{drive,5.6f},{octave,20},{reverb,10},{output,-6}}),
        makePreset("Rude Mood", "Neck / middle", {{drive,5.6f},{pedalDrive,2.7f},{bass,4.5f},{treble,6.7f},{reverb,9},{blend,22}}),
        makePreset("Mary Had a Little Lamb", "Neck", {{ampModel,1},{cabModel,1},{drive,4.4f},{pedalDrive,2.4f},{mid,6.5f},{reverb,19}}),
        makePreset("Lenny", "Neck", {{pedal,0},{ampModel,6},{cabModel,3},{drive,1.7f},{master,6.5f},{bass,5.9f},{mid,5.0f},{treble,5.8f},{blend,42},{reverb,38},{reverbDecay,52},{output,0}}),
        makePreset("Couldn't Stand the Weather", "Neck / bridge", {{ampModel,1},{cabModel,1},{drive,5.6f},{pedalDrive,3.6f},{presence,6},{blend,20},{reverb,16}}),
        makePreset("Cold Shot", "Neck / middle", {{ampModel,1},{cabModel,5},{drive,4.0f},{pedalDrive,1.9f},{rotary,77},{rotaryRate,3.5f},{reverb,15},{blend,30}}),
        makePreset("Tin Pan Alley", "Neck", {{pedal,0},{ampModel,5},{cabModel,2},{drive,2.0f},{bass,6.4f},{mid,5.5f},{treble,4.3f},{microphone,1},{micPosition,46},{reverb,33},{output,1}}),
        makePreset("Voodoo Child - Wah", "Neck / bridge", {{ampModel,4},{cabModel,4},{pedal,4},{pedalDrive,5.8f},{drive,6.1f},{wahMode,1},{wahPosition,49},{reverb,11},{blend,5},{output,-7}}),
        makePreset("Voodoo Child - Octave", "Neck", {{ampModel,4},{cabModel,4},{pedal,2},{pedalDrive,4.0f},{octave,78},{drive,5.5f},{wahMode,1},{reverb,12},{output,-7}}),
        makePreset("Scuttle Buttin'", "Neck / middle", {{drive,5.5f},{pedalDrive,3.1f},{bass,4.4f},{mid,6.5f},{treble,6.7f},{blend,17},{reverb,12}}),
        makePreset("The Things That I Used to Do", "Neck", {{ampModel,1},{cabModel,1},{drive,3.7f},{pedalDrive,1.7f},{treble,4.9f},{reverb,26}}),
        makePreset("Say What!", "Neck / bridge", {{ampModel,4},{cabModel,4},{pedal,2},{pedalDrive,5.3f},{wahMode,1},{wahPosition,57},{octave,35},{drive,6},{output,-5}}),
        makePreset("Look at Little Sister", "Bridge / middle", {{ampModel,1},{cabModel,1},{drive,5.1f},{pedalDrive,2.7f},{rotary,57},{rotaryRate,4.2f},{reverb,12}}),
        makePreset("Ain't Gone 'n' Give Up on Love", "Neck", {{ampModel,3},{cabModel,2},{drive,4.3f},{pedalDrive,2.2f},{bass,5.5f},{mid,6.3f},{blend,32},{reverb,24}}),
        makePreset("Change It", "Bridge / neck", {{drive,5.7f},{pedalDrive,4.0f},{presence,5.8f},{reverb,14},{blend,12}}),
        makePreset("Life Without You", "Neck", {{ampModel,5},{cabModel,2},{drive,3.4f},{pedalDrive,2.8f},{blend,35},{reverb,31},{delay,9},{delayTime,320}}),
        makePreset("Crossfire", "Neck / middle", {{ampModel,5},{cabModel,2},{pedal,2},{pedalDrive,3.1f},{drive,4.8f},{mid,6.3f},{blend,32},{output,-2}}),
        makePreset("Tightrope", "Neck / bridge", {{ampModel,4},{cabModel,2},{pedal,2},{pedalDrive,4.2f},{drive,5.7f},{blend,22},{bass,4.8f},{output,-5}}),
        makePreset("The House Is Rockin'", "Bridge / middle", {{ampModel,2},{cabModel,0},{drive,5.8f},{pedalDrive,2.8f},{bias,56},{sag,42},{reverb,11}}),
        makePreset("Wall of Denial", "Neck", {{ampModel,3},{cabModel,2},{drive,4.7f},{pedalDrive,3.6f},{mid,7.0f},{blend,25},{reverb,25}}),
        makePreset("Leave My Girl Alone", "Neck", {{ampModel,1},{cabModel,1},{drive,6.4f},{pedalDrive,4.5f},{mid,7.2f},{reverb,17},{output,-5}}),
        makePreset("Riviera Paradise", "Neck", {{ampModel,5},{cabModel,2},{pedal,0},{drive,1.2f},{master,6.4f},{bass,6.1f},{mid,5.1f},{treble,4.7f},{blend,45},{microphone,1},{reverb,41},{reverbDecay,58},{output,1}}),
        makePreset("Couldn't Stand - Live Stack", "Neck / middle", {{ampModel,0},{cabModel,0},{drive,5.9f},{pedal,2},{pedalDrive,3.4f},{blend,40},{reverb,13},{output,-4}}),
        makePreset("Montreux - Raw Blues", "Neck", {{ampModel,1},{cabModel,1},{drive,6.5f},{pedal,1},{pedalDrive,2.2f},{sag,43},{reverb,12},{output,-5}}),
        makePreset("El Mocambo - Hot Combo", "Neck / bridge", {{ampModel,0},{cabModel,0},{pedal,2},{drive,6.7f},{pedalDrive,3.6f},{bass,5.0f},{mid,7.1f},{blend,19},{output,-5}}),
        makePreset("1990 - Tweed Stack", "Neck / middle", {{ampModel,2},{cabModel,0},{drive,5.4f},{pedal,2},{pedalDrive,2.2f},{sag,46},{blend,30},{reverb,14}}),
        makePreset("Raw Blues Fuzz", "Neck", {{ampModel,2},{cabModel,0},{pedal,3},{pedalDrive,6.4f},{pedalTone,4.4f},{drive,4.4f},{bias,56},{reverb,12},{output,-6}}),
        makePreset("Glass Clean - High Headroom", "Neck / middle", {{ampModel,7},{cabModel,3},{pedal,0},{drive,1.5f},{master,7.1f},{mid,4.9f},{treble,6.4f},{blend,45},{reverb,19},{output,1}})
    }};
    return bank;
}
} // namespace srv
