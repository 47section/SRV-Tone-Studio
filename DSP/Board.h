#pragma once
#include "Parameters.h"
#include "CircuitModels.h"
#include "SteelString002.h"
#include "Bluesbreaker.h"
#include "DrivePedals.h"
#include "VintageAmps.h"
#include "VintagePedals.h"
#include <array>
#include <string>

namespace srv {
enum BoardParam:size_t {
    modularBoard,gateOn,gateThresh,compOn,compAmount,
    wahOn,wahPos,wahAuto,wahWet,wahOrder,
    octOn,octAmount,octLevel,octOrder,
    geOn,geFuzz,geLevel,geOrder,
    siOn,siFuzz,siLevel,siOrder,
    ts808On,ts808Drive,ts808Tone,ts808Level,ts808Order,
    ts9On,ts9Drive,ts9Tone,ts9Level,ts9Order,
    boostOn,boostLevel,boostOrder,
    ts10On,ts10Drive,ts10Tone,ts10Level,ts10Order,boardLayout,boardMask,boardSequence,boardFullSequence,extraMask,extraSequence,bbPedalOn,bbPedalGain,bbPedalTone,bbPedalVol,timmyOn,timmyGain,timmyBass,timmyTreble,timmyVol,timmyClip,gladioOn,gladioGain,gladioTone,gladioClean,gladioVol,gladioComp,
    duplicateMask,duplicatePos0,duplicatePos1,duplicatePos2,duplicatePos3,duplicatePos4,duplicatePos5,duplicatePos6,duplicatePos7,duplicatePos8,duplicatePos9,duplicatePos10,duplicatePos11,duplicatePos12,copy_gateOn,copy_gateThresh,copy_compOn,copy_compAmount,copy_wahOn,copy_wahPos,copy_wahAuto,copy_wahWet,copy_octOn,copy_octAmount,copy_octLevel,copy_geOn,copy_geFuzz,copy_geLevel,copy_siOn,copy_siFuzz,copy_siLevel,copy_ts808On,copy_ts808Drive,copy_ts808Tone,copy_ts808Level,copy_ts9On,copy_ts9Drive,copy_ts9Tone,copy_ts9Level,copy_boostOn,copy_boostLevel,copy_ts10On,copy_ts10Drive,copy_ts10Tone,copy_ts10Level,copy_bbPedalOn,copy_bbPedalGain,copy_bbPedalTone,copy_bbPedalVol,copy_timmyOn,copy_timmyGain,copy_timmyBass,copy_timmyTreble,copy_timmyVol,copy_timmyClip,copy_gladioOn,copy_gladioGain,copy_gladioTone,copy_gladioClean,copy_gladioVol,copy_gladioComp,idleGateDb,wahCircuit,fuzzCircuit,boostCircuit,copy_wahCircuit,copy_fuzzCircuit,copy_boostCircuit,octCircuit,siCircuit,copy_octCircuit,copy_siCircuit,vibeOn,vibeRate,vibeDepth,vibeMode,vibeInstall,vibePos,vibeVolume,BoardCount
};
inline constexpr size_t baseBoardCount=duplicateMask;
inline constexpr int laneDeviceCount=26;
inline constexpr std::array<Spec,BoardCount> boardSpecs{{
    {"modular","Pedalboard",Group::Pedals,0,1,1,0,"","Original fixed pedals|Independent pedals"},
    {"gateOn","Gate switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"gateThreshold","Threshold",Group::Pedals,0,100,1,18,"%",nullptr},
    {"compOn","Compressor switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"compAmount","Sustain",Group::Pedals,0,100,1,25,"%",nullptr},
    {"wahOn","Wah switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"wahPosition","Treadle",Group::Pedals,0,100,1,50,"%",nullptr},
    {"wahMode","Wah mode",Group::Pedals,0,1,1,0,"","Manual|Envelope"},
    {"wahWet","Mix",Group::Pedals,0,100,1,100,"%",nullptr},
    {"wahOrder","Position",Group::Pedals,1,7,1,1,"",nullptr},
    {"octOn","Octave switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"octAmount","Octave",Group::Pedals,0,100,1,70,"%",nullptr},
    {"octLevel","Level",Group::Pedals,-12,12,.1f,0,"dB",nullptr},
    {"octOrder","Position",Group::Pedals,1,7,1,2,"",nullptr},
    {"geOn","Germanium switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"geFuzz","Fuzz",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"geLevel","Volume",Group::Pedals,-18,12,.1f,-2,"dB",nullptr},
    {"geOrder","Position",Group::Pedals,1,7,1,3,"",nullptr},
    {"siOn","Silicon switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"siFuzz","Fuzz",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"siLevel","Volume",Group::Pedals,-18,12,.1f,-2,"dB",nullptr},
    {"siOrder","Position",Group::Pedals,1,7,1,4,"",nullptr},
    {"808On","808 switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"808Drive","Drive",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"808Tone","Tone",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"808Level","Level",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"808Order","Position",Group::Pedals,1,7,1,5,"",nullptr},
    {"9On","9 switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"9Drive","Drive",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"9Tone","Tone",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"9Level","Level",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"9Order","Position",Group::Pedals,1,7,1,6,"",nullptr},
    {"boostOn","Boost switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"boostLevel","Boost",Group::Pedals,0,18,.1f,3,"dB",nullptr},
    {"boostOrder","Position",Group::Pedals,1,7,1,7,"",nullptr},
    {"10On","10 switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"10Drive","Drive",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"10Tone","Tone",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"10Level","Level",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"10Order","Position",Group::Pedals,1,8,1,6,"",nullptr},
    {"layout8","Chain layout",Group::Pedals,0,1,1,0,"","Original positions|Custom chain"},
    {"mask8","Installed pedals",Group::Pedals,0,1023,1,1023,"",nullptr},
    {"sequence8","Chain sequence",Group::Pedals,0,40319,1,0,"",nullptr},
    {"sequence10","Full chain sequence",Group::Pedals,0,3628800,1,0,"",nullptr},
    {"extraMask","Additional installed pedals",Group::Pedals,0,7,1,0,"",nullptr},
    {"extraSequence","Additional pedal positions",Group::Pedals,0,1715,1,0,"",nullptr},
    {"bbPedalOn","Bluesbreaker switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"bbPedalGain","Gain",Group::Pedals,0,10,.01f,4,"",nullptr},
    {"bbPedalTone","Tone",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"bbPedalVol","Volume",Group::Pedals,0,10,.01f,8,"",nullptr},
    {"timmyOn","Timmy switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"timmyGain","Gain",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"timmyBass","Bass cut",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"timmyTreble","Treble cut",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"timmyVol","Volume",Group::Pedals,0,10,.01f,7,"",nullptr},
    {"timmyClip","Clipping",Group::Pedals,0,2,1,0,"","Open|Symmetric|Asymmetric"},
    {"gladioOn","Gladio SC switch",Group::Pedals,0,1,1,0,"","Off|On"},
    {"gladioGain","Gain",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"gladioTone","Tone",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"gladioClean","Clean",Group::Pedals,0,10,.01f,4,"",nullptr},
    {"gladioVol","Volume",Group::Pedals,0,10,.01f,7,"",nullptr},
    {"gladioComp","Compression",Group::Pedals,0,1,1,0,"","Open|Comp"},
    {"duplicateMask","Second pedal installation",Group::Pedals,0,8191,1,0,"",nullptr},
    {"duplicatePos0","Second pedal 1 position",Group::Pedals,0,13,1,0,"",nullptr},
    {"duplicatePos1","Second pedal 2 position",Group::Pedals,0,14,1,0,"",nullptr},
    {"duplicatePos2","Second pedal 3 position",Group::Pedals,0,15,1,0,"",nullptr},
    {"duplicatePos3","Second pedal 4 position",Group::Pedals,0,16,1,0,"",nullptr},
    {"duplicatePos4","Second pedal 5 position",Group::Pedals,0,17,1,0,"",nullptr},
    {"duplicatePos5","Second pedal 6 position",Group::Pedals,0,18,1,0,"",nullptr},
    {"duplicatePos6","Second pedal 7 position",Group::Pedals,0,19,1,0,"",nullptr},
    {"duplicatePos7","Second pedal 8 position",Group::Pedals,0,20,1,0,"",nullptr},
    {"duplicatePos8","Second pedal 9 position",Group::Pedals,0,21,1,0,"",nullptr},
    {"duplicatePos9","Second pedal 10 position",Group::Pedals,0,22,1,0,"",nullptr},
    {"duplicatePos10","Second pedal 11 position",Group::Pedals,0,23,1,0,"",nullptr},
    {"duplicatePos11","Second pedal 12 position",Group::Pedals,0,24,1,0,"",nullptr},
    {"duplicatePos12","Second pedal 13 position",Group::Pedals,0,25,1,0,"",nullptr},
    {"copy_gateOn","Gate switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_gateThreshold","Threshold #2",Group::Pedals,0,100,1,18,"%",nullptr},
    {"copy_compOn","Compressor switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_compAmount","Sustain #2",Group::Pedals,0,100,1,25,"%",nullptr},
    {"copy_wahOn","Wah switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_wahPosition","Treadle #2",Group::Pedals,0,100,1,50,"%",nullptr},
    {"copy_wahMode","Wah mode #2",Group::Pedals,0,1,1,0,"","Manual|Envelope"},
    {"copy_wahWet","Mix #2",Group::Pedals,0,100,1,100,"%",nullptr},
    {"copy_octOn","Octave switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_octAmount","Octave #2",Group::Pedals,0,100,1,70,"%",nullptr},
    {"copy_octLevel","Level #2",Group::Pedals,-12,12,.1f,0,"dB",nullptr},
    {"copy_geOn","Germanium switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_geFuzz","Fuzz #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_geLevel","Volume #2",Group::Pedals,-18,12,.1f,-2,"dB",nullptr},
    {"copy_siOn","Silicon switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_siFuzz","Fuzz #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_siLevel","Volume #2",Group::Pedals,-18,12,.1f,-2,"dB",nullptr},
    {"copy_808On","808 switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_808Drive","Drive #2",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"copy_808Tone","Tone #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_808Level","Level #2",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"copy_9On","9 switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_9Drive","Drive #2",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"copy_9Tone","Tone #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_9Level","Level #2",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"copy_boostOn","Boost switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_boostLevel","Boost #2",Group::Pedals,0,18,.1f,3,"dB",nullptr},
    {"copy_10On","10 switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_10Drive","Drive #2",Group::Pedals,0,10,.01f,2,"",nullptr},
    {"copy_10Tone","Tone #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_10Level","Level #2",Group::Pedals,-18,12,.1f,2,"dB",nullptr},
    {"copy_bbPedalOn","Bluesbreaker switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_bbPedalGain","Gain #2",Group::Pedals,0,10,.01f,4,"",nullptr},
    {"copy_bbPedalTone","Tone #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_bbPedalVol","Volume #2",Group::Pedals,0,10,.01f,8,"",nullptr},
    {"copy_timmyOn","Timmy switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_timmyGain","Gain #2",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"copy_timmyBass","Bass cut #2",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"copy_timmyTreble","Treble cut #2",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"copy_timmyVol","Volume #2",Group::Pedals,0,10,.01f,7,"",nullptr},
    {"copy_timmyClip","Clipping #2",Group::Pedals,0,2,1,0,"","Open|Symmetric|Asymmetric"},
    {"copy_gladioOn","Gladio SC switch #2",Group::Pedals,0,1,1,0,"","Off|On"},
    {"copy_gladioGain","Gain #2",Group::Pedals,0,10,.01f,3,"",nullptr},
    {"copy_gladioTone","Tone #2",Group::Pedals,0,10,.01f,5,"",nullptr},
    {"copy_gladioClean","Clean #2",Group::Pedals,0,10,.01f,4,"",nullptr},
    {"copy_gladioVol","Volume #2",Group::Pedals,0,10,.01f,7,"",nullptr},
    {"copy_gladioComp","Compression #2",Group::Pedals,0,1,1,0,"","Open|Comp"},
    {"idleGateDb","Idle gate",Group::Amp,-100,-30,1,-100,"dBFS",nullptr},
    {"wahCircuit","Wah circuit",Group::Pedals,0,3,1,0,"","Legacy|Clyde McCoy|V846|Cry Baby"},
    {"fuzzCircuit","Fuzz circuit",Group::Pedals,0,2,1,0,"","Legacy|Fuzz Face Ge|Tone Bender MkII"},
    {"boostCircuit","Boost circuit",Group::Pedals,0,1,1,0,"","Clean boost|Rangemaster"},
    {"copy_wahCircuit","Wah circuit #2",Group::Pedals,0,3,1,0,"","Legacy|Clyde McCoy|V846|Cry Baby"},
    {"copy_fuzzCircuit","Fuzz circuit #2",Group::Pedals,0,2,1,0,"","Legacy|Fuzz Face Ge|Tone Bender MkII"},
    {"copy_boostCircuit","Boost circuit #2",Group::Pedals,0,1,1,0,"","Clean boost|Rangemaster"},
    {"octCircuit","Octave circuit",Group::Pedals,0,1,1,0,"","Original|Transformer Octavia 1967"},
    {"siCircuit","Silicon circuit",Group::Pedals,0,1,1,0,"","Original|BC108 Fuzz Face"},
    {"copy_octCircuit","Octave circuit #2",Group::Pedals,0,1,1,0,"","Original|Transformer Octavia 1967"},
    {"copy_siCircuit","Silicon circuit #2",Group::Pedals,0,1,1,0,"","Original|BC108 Fuzz Face"},
    {"vibeOn","Uni-Vibe",Group::Pedals,0,1,1,0,"","Standby|Active"},
    {"vibeRate","Vibe speed",Group::Pedals,.2f,8.f,.01f,1.5f,"Hz",nullptr},
    {"vibeDepth","Vibe intensity",Group::Pedals,0,100,1,50,"%",nullptr},
    {"vibeMode","Vibe mode",Group::Pedals,0,1,1,0,"","Chorus|Vibrato"},
    {"vibeInstall","Uni-Vibe installation",Group::Pedals,0,2,1,0,"","Automatic|Installed|Removed"},
    {"vibePos","Uni-Vibe order",Group::Pedals,0,26,1,0,"",nullptr},
    {"vibeVolume","Vibe volume",Group::Pedals,-24,6,.1f,0,"dB",nullptr}
}};
using BoardValues=std::array<float,BoardCount>;
inline BoardValues boardDefaults(){
    BoardValues r{};for(size_t i=0;i<BoardCount;++i)r[i]=boardSpecs[i].def;return r;
}
inline float boardValue(const BoardValues& v,BoardParam p){
    auto& s=boardSpecs[p];float f=v[p];if(!std::isfinite(f))return s.def;
    f=std::clamp(f,s.min,s.max);return s.choices||s.step==1?std::round(f):f;
}
inline std::string boardId(int lane,size_t param){
    return std::string(lane<0?"boardGlobal_":std::string("board")+char('A'+lane)+"_")+boardSpecs[param].id;
}
enum CircuitParam:size_t {ampCircuit,ampChannel,ampBright,ampInput,sss002Mode,sssHigh,sssLow,sssJazz,sssBright,sssDeep,sssAccent,bbMode,bbJack,bbNormalVolume,bbBrightCap,bbSpeed,bbIntensity,eraAmp,eraChannel,eraNormalVolume,eraBright,eraLowInput,eraHalfPower,rotaryCircuit,rotaryDirect,rotaryAzimuth,rotaryHeight,rotaryRoom,hendrixAmp,midCenturyAmp,filmoTone,silverChannel,silverVol,silverBass,silverTreble,silverReverb,silverSpeed,silverDepth,rotaryMicType,rotaryMicMode,rotaryHornMicType,rotaryHornAzimuth,rotaryHornHeight,rotaryHornDistance,rotaryDrumLevel,rotaryHornLevel,rotaryDrumPan,rotaryHornPan,chainLevelTrim,acousticFeedback,feedbackHz,loopFeedback,loopDelay,CircuitCount};
inline constexpr std::array<Spec,CircuitCount> circuitSpecs{{
    {"engine","Amp circuit",Group::Amp,0,1,1,0,"","Legacy voicing|AB763 circuit"},
    {"channel","Channel",Group::Amp,0,1,1,1,"","Normal|Vibrato"},
    {"bright","Bright switch",Group::Amp,0,1,1,1,"","Off|On"},
    {"input","Input jack",Group::Amp,0,1,1,0,"","1 High|2 Low"},
    {"sss002","Steel String #002",Group::Amp,0,1,1,0,"","Legacy Steel String|Circuit #002"},
    {"sssHigh","High filter",Group::Amp,0,6,1,3,"","1|2|3|4|5|6|7"},
    {"sssLow","Low filter",Group::Amp,0,6,1,2,"","1|2|3|4|5|6|7"},
    {"sssJazz","Rock / Jazz",Group::Amp,0,1,1,0,"","Rock|Jazz"},
    {"sssBright","Bright",Group::Amp,0,1,1,0,"","Off|On"},
    {"sssDeep","Deep",Group::Amp,0,1,1,0,"","Off|On"},
    {"sssAccent","Mid accent",Group::Amp,0,1,1,0,"","Off|On"},
    {"bbMode","Bluesbreaker circuit",Group::Amp,0,1,1,0,"","Off|1962 KT66 circuit"},
    {"bbJack","Input routing",Group::Amp,0,5,1,0,"","I High|I Low|II High|II Low|Jumped High|Jumped Low"},
    {"bbNormalVol","Normal volume",Group::Amp,0,10,.01f,5,"",nullptr},
    {"bbBrightCap","100p bright cap",Group::Amp,0,1,1,1,"","Removed|Fitted"},
    {"bbSpeed","Tremolo speed",Group::Amp,0,10,.01f,5,"",nullptr},
    {"bbIntensity","Tremolo intensity",Group::Amp,0,10,.01f,0,"",nullptr},
    {"eraAmp","Vintage amp",Group::Amp,0,7,1,0,"","Legacy|JTM45/100 KT66|Champ 5F1|HD-130 Reverb|AC30 Top Boost|Dual Showman Reverb|Super Lead 100 EL34|Blackface / Silverface Champ"},
    {"eraChannel","Channel routing",Group::Amp,0,2,1,0,"","Bright / Top boost|Normal|Jumped"},
    {"eraNormalVol","Normal volume",Group::Amp,0,10,.01f,5,"",nullptr},
    {"eraBright","Bright cap",Group::Amp,0,1,1,1,"","Off|On"},
    {"eraLowInput","Input",Group::Amp,0,1,1,0,"","High|Low"},
    {"eraHalfPower","Power",Group::Amp,0,1,1,0,"","130 W|65 W"},
    {"rotaryCircuit","Rotary cabinet model",Group::Effects,0,2,1,0,"","Original|Leslie 16 / Vibratone|Leslie dual rotor"},
    {"rotaryDirect","Direct mix",Group::Effects,0,100,1,35,"%",nullptr},
    {"rotaryAzimuth","Mic azimuth",Group::Effects,-180,180,1,0,"deg",nullptr},
    {"rotaryHeight","Mic height",Group::Effects,0,100,1,50,"%",nullptr},
    {"rotaryRoom","Port reflection",Group::Effects,0,100,1,20,"%",nullptr},
    {"hendrixAmp","Hendrix revision amplifier",Group::Amp,0,4,1,0,"","Off|Early KT66|Black Flag EL34|Super Lead 1969-70|Non-reverb Showman"},
    {"midCenturyAmp","Mid-century amplifier",Group::Amp,0,2,1,0,"","Off|Filmosound 385|Silvertone 1484"},
    {"filmoTone","Tone",Group::Amp,0,10,.01f,5,"",nullptr},
    {"silverChannel","Channel",Group::Amp,0,1,1,0,"","1|2"},
    {"silverVol","Ch 2 Vol",Group::Amp,0,10,.01f,5,"",nullptr},
    {"silverBass","Ch 2 Bass",Group::Amp,0,10,.01f,5,"",nullptr},
    {"silverTreble","Ch 2 Treble",Group::Amp,0,10,.01f,5,"",nullptr},
    {"silverReverb","Reverb",Group::Amp,0,10,.01f,0,"",nullptr},
    {"silverSpeed","Speed",Group::Amp,0,10,.01f,5,"",nullptr},
    {"silverDepth","Strength",Group::Amp,0,10,.01f,0,"",nullptr},
    // v0.21.4: opt-in microphone profiles, and split drum/horn pickup.
    {"rotaryMicType","Microphone",Group::Effects,0,3,1,0,"","Original response|Dynamic|Ribbon|Condenser"},
    {"rotaryMicMode","Mic arrangement",Group::Effects,0,1,1,0,"","Shared|Separate horn/drum"},
    {"rotaryHornMicType","Horn microphone",Group::Effects,0,3,1,0,"","Original response|Dynamic|Ribbon|Condenser"},
    {"rotaryHornAzimuth","Horn azimuth",Group::Effects,-180,180,1,0,"deg",nullptr},
    {"rotaryHornHeight","Horn height",Group::Effects,0,100,1,50,"%",nullptr},
    {"rotaryHornDistance","Horn distance",Group::Effects,.08f,1.8f,.01f,.35f,"m",nullptr},
    {"rotaryDrumLevel","Drum level",Group::Effects,-60,6,.1f,0,"dB",nullptr},
    {"rotaryHornLevel","Horn level",Group::Effects,-60,6,.1f,0,"dB",nullptr},
    {"rotaryDrumPan","Drum pan",Group::Effects,-100,100,1,0,"%",nullptr},
    {"rotaryHornPan","Horn pan",Group::Effects,-100,100,1,0,"%",nullptr},
    {"chainLevelTrim","Level match trim",Group::Effects,-30,18,.1f,0,"dB",nullptr},
    {"acousticFeedback","Acoustic feedback",Group::Effects,0,100,1,0,"%",nullptr},
    {"feedbackHz","Acoustic resonance",Group::Effects,90,1600,1,440,"Hz",nullptr},
    {"loopFeedback","Loop return",Group::Effects,0,100,1,0,"%",nullptr},
    {"loopDelay","Loop delay",Group::Effects,35,250,1,50,"ms",nullptr}
}};
using CircuitValues=std::array<float,CircuitCount>;
inline CircuitValues circuitDefaults(){CircuitValues v{};for(size_t i=0;i<CircuitCount;++i)v[i]=circuitSpecs[i].def;return v;}
inline float circuitValue(const CircuitValues& v,CircuitParam p){
    auto& s=circuitSpecs[p];return std::isfinite(v[p])?(s.choices?std::round(std::clamp(v[p],s.min,s.max)):std::clamp(v[p],s.min,s.max)):s.def;
}
inline std::string circuitId(int lane,size_t param){return std::string("circuit")+char('A'+lane)+"_"+circuitSpecs[param].id;}
inline circuit::AmpConfig ampConfig(const CircuitValues& v,int model){
    circuit::AmpConfig c;c.use=circuitValue(v,ampCircuit)>.5f&&(model==0||model==1||model==6);
    c.model=model;c.normal=circuitValue(v,ampChannel)<.5f;c.bright=circuitValue(v,ampBright)>.5f;c.lowInput=circuitValue(v,ampInput)>.5f;return c;
}

inline sss002::Config sssConfig(const CircuitValues& v,int model){
    sss002::Config c;c.use=model==5&&circuitValue(v,sss002Mode)>.5f;
    c.high=int(circuitValue(v,sssHigh));c.low=int(circuitValue(v,sssLow));
    c.jazz=circuitValue(v,sssJazz)>.5f;c.bright=circuitValue(v,sssBright)>.5f;c.deep=circuitValue(v,sssDeep)>.5f;c.midAccent=circuitValue(v,sssAccent)>.5f;return c;
}

inline bluesbreaker::Config bbConfig(const CircuitValues& v,int model){
    bluesbreaker::Config c;c.use=model==7&&circuitValue(v,bbMode)>.5f;
    c.jack=int(circuitValue(v,bbJack));c.brightCap=circuitValue(v,bbBrightCap)>.5f;
    c.normalVolume=circuitValue(v,bbNormalVolume)*.1;c.speed=circuitValue(v,bbSpeed)*.1;
    c.intensity=circuitValue(v,bbIntensity)*.1;return c;
}

inline int effectiveVintageModel(const CircuitValues& v){const int mc=int(circuitValue(v,midCenturyAmp));if(mc>0)return 11+mc;const int h=int(circuitValue(v,hendrixAmp));return h>0?7+h:int(circuitValue(v,eraAmp));}
inline vintage::Config vintageConfig(const CircuitValues& v){
    vintage::Config c;c.model=effectiveVintageModel(v);c.channel=int(circuitValue(v,eraChannel));
    c.normal=circuitValue(v,eraNormalVolume)*.1;c.bright=circuitValue(v,eraBright)>.5;
    c.low=circuitValue(v,eraLowInput)>.5;c.halfPower=circuitValue(v,eraHalfPower)>.5;
    c.filmoTone=circuitValue(v,filmoTone)*.1;c.silverChannel=int(circuitValue(v,silverChannel));
    c.silverVol=circuitValue(v,silverVol)*.1;c.silverBass=circuitValue(v,silverBass)*.1;c.silverTreble=circuitValue(v,silverTreble)*.1;
    c.silverReverb=circuitValue(v,silverReverb)*.1;c.silverSpeed=circuitValue(v,silverSpeed)*.1;c.silverDepth=circuitValue(v,silverDepth)*.1;return c;
}
struct DeviceDescription {const char* title;BoardParam on,order;std::array<BoardParam,5> params;int count;};
inline constexpr std::array<DeviceDescription,13> devices{{
    {"Gate",gateOn,BoardCount,{gateThresh,BoardCount,BoardCount},1},
    {"Compressor",compOn,BoardCount,{compAmount,BoardCount,BoardCount},1},
    {"Wah",wahOn,wahOrder,{wahPos,wahAuto,wahWet},3},
    {"Octave fuzz",octOn,octOrder,{octAmount,octLevel,BoardCount},2},
    {"Germanium fuzz",geOn,geOrder,{geFuzz,geLevel,BoardCount},2},
    {"Silicon fuzz",siOn,siOrder,{siFuzz,siLevel,BoardCount},2},
    {"808 Overdrive",ts808On,ts808Order,{ts808Drive,ts808Tone,ts808Level},3},
    {"9 Overdrive",ts9On,ts9Order,{ts9Drive,ts9Tone,ts9Level},3},
    {"Clean boost",boostOn,boostOrder,{boostLevel,BoardCount,BoardCount},1},
    {"10 Overdrive",ts10On,ts10Order,{ts10Drive,ts10Tone,ts10Level},3},
    {"Bluesbreaker OD",bbPedalOn,BoardCount,{bbPedalGain,bbPedalTone,bbPedalVol},3},
    {"Timmy V2",timmyOn,BoardCount,{timmyGain,timmyVol,timmyBass,timmyTreble,timmyClip},5},
    {"Gladio SC",gladioOn,BoardCount,{gladioGain,gladioVol,gladioTone,gladioClean,gladioComp},5}
}};
inline constexpr std::array<BoardParam,baseBoardCount> duplicateParamMap=[]{
    std::array<BoardParam,baseBoardCount> a{};
    for(size_t i=0;i<a.size();++i)a[i]=BoardCount;
    a[gateOn]=copy_gateOn;
    a[gateThresh]=copy_gateThresh;
    a[compOn]=copy_compOn;
    a[compAmount]=copy_compAmount;
    a[wahOn]=copy_wahOn;
    a[wahPos]=copy_wahPos;
    a[wahAuto]=copy_wahAuto;
    a[wahWet]=copy_wahWet;
    a[octOn]=copy_octOn;
    a[octAmount]=copy_octAmount;
    a[octLevel]=copy_octLevel;
    a[geOn]=copy_geOn;
    a[geFuzz]=copy_geFuzz;
    a[geLevel]=copy_geLevel;
    a[siOn]=copy_siOn;
    a[siFuzz]=copy_siFuzz;
    a[siLevel]=copy_siLevel;
    a[ts808On]=copy_ts808On;
    a[ts808Drive]=copy_ts808Drive;
    a[ts808Tone]=copy_ts808Tone;
    a[ts808Level]=copy_ts808Level;
    a[ts9On]=copy_ts9On;
    a[ts9Drive]=copy_ts9Drive;
    a[ts9Tone]=copy_ts9Tone;
    a[ts9Level]=copy_ts9Level;
    a[boostOn]=copy_boostOn;
    a[boostLevel]=copy_boostLevel;
    a[ts10On]=copy_ts10On;
    a[ts10Drive]=copy_ts10Drive;
    a[ts10Tone]=copy_ts10Tone;
    a[ts10Level]=copy_ts10Level;
    a[bbPedalOn]=copy_bbPedalOn;
    a[bbPedalGain]=copy_bbPedalGain;
    a[bbPedalTone]=copy_bbPedalTone;
    a[bbPedalVol]=copy_bbPedalVol;
    a[timmyOn]=copy_timmyOn;
    a[timmyGain]=copy_timmyGain;
    a[timmyBass]=copy_timmyBass;
    a[timmyTreble]=copy_timmyTreble;
    a[timmyVol]=copy_timmyVol;
    a[timmyClip]=copy_timmyClip;
    a[gladioOn]=copy_gladioOn;
    a[gladioGain]=copy_gladioGain;
    a[gladioTone]=copy_gladioTone;
    a[gladioClean]=copy_gladioClean;
    a[gladioVol]=copy_gladioVol;
    a[gladioComp]=copy_gladioComp;
    return a;
}();
inline constexpr DeviceDescription deviceDescription(int i,bool period=true){
    auto d=devices[size_t(i%13)];
    if(i>=13){d.on=duplicateParamMap[d.on];d.order=BoardCount;
        for(int k=0;k<d.count;++k)d.params[k]=duplicateParamMap[d.params[k]];}
    if(period){
        const int type=i%13;BoardParam variant=BoardCount;
        if(type==2)variant=i<13?wahCircuit:copy_wahCircuit;
        if(type==4)variant=i<13?fuzzCircuit:copy_fuzzCircuit;
        if(type==8)variant=i<13?boostCircuit:copy_boostCircuit;
        if(type==3)variant=i<13?octCircuit:copy_octCircuit;
        if(type==5)variant=i<13?siCircuit:copy_siCircuit;
        if(variant!=BoardCount)d.params[d.count++]=variant;
    }
    return d;
}
// Factoradic permutation in one automatable integer: all 8! possible orders,
// so changing the chain is atomic and legacy normalized positions are intact.
using PedalOrder=std::array<int,8>;
inline PedalOrder decodePedalOrder(int rank) noexcept {
    rank=std::clamp(rank,0,40319);PedalOrder pool{{0,1,2,3,4,5,6,7}},out{};
    constexpr int facts[]{5040,720,120,24,6,2,1,1};
    for(int i=0;i<8;++i){int index=rank/facts[i];rank%=facts[i];out[i]=pool[index];
        for(int j=index;j<7-i;++j)pool[j]=pool[j+1];}
    return out;
}
inline int encodePedalOrder(const PedalOrder& order) noexcept {
    PedalOrder pool{{0,1,2,3,4,5,6,7}};constexpr int facts[]{5040,720,120,24,6,2,1,1};int rank=0;
    for(int i=0;i<8;++i){int index=0;while(index<8-i&&pool[index]!=order[i])++index;if(index==8-i)return 0;
        rank+=index*facts[i];for(int j=index;j<7-i;++j)pool[j]=pool[j+1];}
    return rank;
}
inline bool customBoard(const BoardValues& v) noexcept {return boardValue(v,boardLayout)>.5f;}
inline bool pedalInstalled(const BoardValues& v,int device) noexcept {
    if(device<0||device>=laneDeviceCount)return false;
    if(device>=13)return (int(boardValue(v,duplicateMask))&(1<<(device-13)))!=0;
    if(device>=10)return (int(boardValue(v,extraMask))&(1<<(device-10)))!=0;
    return !customBoard(v)||(int(boardValue(v,boardMask))&(1<<device))!=0;
}
inline bool pedalEnabled(const BoardValues& v,int device) noexcept {
    return pedalInstalled(v,device)&&boardValue(v,deviceDescription(device).on)>.5f;
}
inline int displayedPedalMask(const BoardValues& v) noexcept {
    if(customBoard(v))return int(boardValue(v,boardMask))|(int(boardValue(v,extraMask))<<10)|(int(boardValue(v,duplicateMask))<<13);
    int mask=0;for(int i=0;i<laneDeviceCount;++i)if(pedalEnabled(v,i))mask|=1<<i;return mask;
}
inline PedalOrder pedalOrder(const BoardValues& v) noexcept {
    if(customBoard(v))return decodePedalOrder(int(boardValue(v,boardSequence)));
    PedalOrder order{{0,1,2,3,4,5,6,7}};
    auto position=[&](int d){return boardValue(v,devices[size_t(d+2)].order);};
    for(int i=1;i<8;++i){int key=order[i],j=i-1;while(j>=0&&position(order[j])>position(key)){order[j+1]=order[j];--j;}order[j+1]=key;}
    return order;
}
// Extended 10-device order. Zero is the original input-dynamics topology;
// 1..10! are the complete permutations, including Gate and Compressor.
using FullPedalOrder=std::array<int,10>;
inline constexpr int fullOrderCount=3628800;
inline constexpr int fullFacts[]{362880,40320,5040,720,120,24,6,2,1,1};
inline FullPedalOrder decodeFullPedalOrder(int rank) noexcept {
    rank=std::clamp(rank,0,fullOrderCount-1);FullPedalOrder pool{{0,1,2,3,4,5,6,7,8,9}},out{};
    for(int i=0;i<10;++i){int k=rank/fullFacts[i];rank%=fullFacts[i];out[i]=pool[k];for(int j=k;j<9-i;++j)pool[j]=pool[j+1];}return out;
}
inline int encodeFullPedalOrder(const FullPedalOrder& order) noexcept {
    FullPedalOrder pool{{0,1,2,3,4,5,6,7,8,9}};int rank=0;
    for(int i=0;i<10;++i){int k=0;while(k<10-i&&pool[k]!=order[i])++k;if(k==10-i)return 0;
        rank+=k*fullFacts[i];for(int j=k;j<9-i;++j)pool[j]=pool[j+1];}return rank;
}
inline bool freeDynamics(const BoardValues& v) noexcept {return boardValue(v,boardFullSequence)>.5f;}
inline FullPedalOrder fullPedalOrder(const BoardValues& v) noexcept {
    if(freeDynamics(v))return decodeFullPedalOrder(int(boardValue(v,boardFullSequence))-1);
    FullPedalOrder out{{0,1,2,3,4,5,6,7,8,9}};auto o=pedalOrder(v);for(int i=0;i<8;++i)out[i+2]=o[i]+2;return out;
}
inline int activePedalMask(const BoardValues& v) noexcept {
    int mask=0;for(int i=0;i<laneDeviceCount;++i)if(pedalEnabled(v,i))mask|=1<<i;return mask;
}
inline void setFullPedalOrder(BoardValues& v,const FullPedalOrder& o) noexcept {
    // Keep the exact original base-rate dynamics path for the usual first-two
    // order; only use freely positioned oversampled dynamics when necessary.
    v[boardLayout]=1;
    PedalOrder old{};int n=0;for(int i:o)if(i>=2&&i<10)old[n++]=i-2;
    if(n==8)v[boardSequence]=float(encodePedalOrder(old));
    v[boardFullSequence]=o[0]==0&&o[1]==1?0.f:float(encodeFullPedalOrder(o)+1);
}
// The old 10! rank and its automation range never change. The new
// insertion code represents 11*12*13 possibilities in a second exact
// integer. Zero appends all new devices to the old order.
using ExtendedPedalOrder=std::array<int,13>;
inline ExtendedPedalOrder extendedPedalOrder(const BoardValues& v) noexcept {
    ExtendedPedalOrder o{};auto old=fullPedalOrder(v);
    std::copy(old.begin(),old.end(),o.begin());
    int rank=int(boardValue(v,extraSequence));
    for(int n=10;n<13;++n){int p=n-rank%(n+1);rank/=n+1;
        for(int j=n;j>p;--j)o[j]=o[j-1];o[p]=n;}
    return o;
}
inline void setExtendedPedalOrder(BoardValues& v,ExtendedPedalOrder o) noexcept {
    int rank=0;constexpr int mult[]{1,11,132};
    for(int n=12;n>=10;--n){int p=0;while(p<=n&&o[p]!=n)++p;if(p>n)return;
        rank+=(n-p)*mult[n-10];for(int j=p;j<n;++j)o[j]=o[j+1];}
    FullPedalOrder old{};std::copy_n(o.begin(),10,old.begin());
    setFullPedalOrder(v,old);v[extraSequence]=float(rank);
}
using CompletePedalOrder=std::array<int,laneDeviceCount>;
inline CompletePedalOrder completePedalOrder(const BoardValues& v) noexcept {
    CompletePedalOrder out{};auto base=extendedPedalOrder(v);std::copy(base.begin(),base.end(),out.begin());
    for(int n=13;n<laneDeviceCount;++n){int p=n-int(boardValue(v,BoardParam(duplicatePos0+n-13)));
        for(int j=n;j>p;--j)out[j]=out[j-1];out[p]=n;}
    return out;
}
inline void setCompletePedalOrder(BoardValues& v,CompletePedalOrder o) noexcept {
    for(int n=laneDeviceCount-1;n>=13;--n){int p=0;while(p<=n&&o[p]!=n)++p;if(p>n)return;
        v[duplicatePos0+n-13]=float(n-p);for(int j=p;j<n;++j)o[j]=o[j+1];}
    ExtendedPedalOrder base{};std::copy_n(o.begin(),13,base.begin());setExtendedPedalOrder(v,base);
}
// Append-only independent optical pedal. Legacy masks/order retain their exact encoding.
inline constexpr int vibeDevice=laneDeviceCount,uiDeviceCount=laneDeviceCount+1;
using StudioPedalOrder=std::array<int,uiDeviceCount>;
inline bool vibeInstalled(const BoardValues& v) noexcept {
    const int state=int(boardValue(v,vibeInstall));
    return state==1||(state==0&&boardValue(v,vibeOn)>.5f);
}
inline bool vibeActive(const BoardValues& v) noexcept {return vibeInstalled(v)&&boardValue(v,vibeOn)>.5f;}
inline int studioPedalMask(const BoardValues& v) noexcept {return displayedPedalMask(v)|(vibeInstalled(v)?1<<vibeDevice:0);}
inline StudioPedalOrder studioPedalOrder(const BoardValues& v) noexcept {
    StudioPedalOrder out{};auto old=completePedalOrder(v);
    const int at=laneDeviceCount-int(boardValue(v,vibePos));
    for(int i=0,j=0;i<uiDeviceCount;++i)out[i]=i==at?vibeDevice:old[j++];
    return out;
}
inline void setStudioPedalOrder(BoardValues& v,const StudioPedalOrder& o) noexcept {
    CompletePedalOrder old{};int n=0;
    for(int i=0;i<uiDeviceCount;++i)if(o[i]==vibeDevice)v[vibePos]=float(laneDeviceCount-i);else if(n<laneDeviceCount)old[n++]=o[i];
    if(n==laneDeviceCount)setCompletePedalOrder(v,old);
}
inline int freePedalSlot(int mask,int family,bool duplicates) noexcept {
    if(family<0||family>=13)return -1;
    if(!(mask&(1<<family)))return family;
    if(duplicates&&!(mask&(1<<(family+13))))return family+13;
    return -1;
}
inline bool positionedBoardDynamics(const BoardValues& v) noexcept {
    if(freeDynamics(v))return true;
    if(vibeInstalled(v)&&boardValue(v,vibePos)>0){bool seen=false;for(int d:studioPedalOrder(v)){if(d==vibeDevice)seen=true;else if(seen&&d<=1)return true;}}
    if(boardValue(v,extraMask)==0&&boardValue(v,duplicateMask)==0)return false;
    for(int d:completePedalOrder(v)){if(d==1)return false;if(d>=10&&pedalInstalled(v,d))return true;}
    return false;
}
inline void setInstalledMask(BoardValues& v,int mask) noexcept {
    v[boardMask]=float(mask&1023);v[extraMask]=float((mask>>10)&7);v[duplicateMask]=float((mask>>13)&8191);
}
// Fixed-type independent devices, reorderable slots; deterministic ties.
class PedalCore {
    BoardValues target{},smooth{};
    std::array<int,8> order{};ExtendedPedalOrder fullOrder{};bool free=false,extras=false;
    float dynGateEnv=0,dynCompEnv=0,dynGain=1,dynAttack=0,dynRelease=0,dynOpen=0,dynClose=0;
    std::array<float,11> wet{},gains{};bool moving=false,refinedTS=false;
    circuit::TubeScreamer tsA,tsB,tsC;
    vintagepedal::InductorWah vintageWah;vintagepedal::Germanium vintageFuzz;vintagepedal::Rangemaster rangemaster;vintagepedal::SiliconFace silicon;vintagepedal::TransformerOctave transformerOctave;
    drivepedals::BluesBreaker bb; drivepedals::Timmy timmy; drivepedals::GladioSC gladio;
    circuit::RC geHP,geLP,siHP,siLP,octHP,octLP;
    float fs=192000,coef=0,env=0,w1=0,w2=0,wg=0,wa1=1,wa2=0,wa3=0;
    unsigned tickCount=0;
    bool first=true;
    float wah(float x,float pos) noexcept {
        if((tickCount++&15u)==0){
            float hz=320*std::pow(6.1f,std::clamp(pos,0.f,1.f));
            wg=std::tan(float(circuit::pi)*hz/fs);wa1=1/(1+wg*(wg+.333f));wa2=wg*wa1;wa3=wg*wa2;
        }
        float v3=x-w2,v1=wa1*w1+wa2*v3,v2=w2+wa2*w1+wa3*v3;
        w1=2*v1-w1;w2=2*v2-w2;return v1*2.15f;
    }
    static float db(float v){return std::pow(10.f,v*.05f);}
public:
    void prepare(float rate){
        fs=rate;coef=1-std::exp(-1.f/(.005f*fs));first=true;wet.fill(0);gains.fill(1);
        auto pole=[&](float hz){return 1.f-std::exp(-2.f*float(circuit::pi)*hz/fs);};
        dynAttack=pole(70);dynRelease=pole(5);dynOpen=pole(140);dynClose=pole(16);
        dynGateEnv=dynCompEnv=0;dynGain=1;
        vintageWah.prepare(fs);vintageFuzz.prepare(fs);rangemaster.prepare(fs);silicon.prepare(fs);transformerOctave.prepare(fs);bb.prepare(fs);timmy.prepare(fs);gladio.prepare(fs);tsA.prepare(fs);tsB.prepare(fs);tsC.prepare(fs);geHP={};geLP={};siHP={};siLP={};octHP={};octLP={};env=w1=w2=wg=0;tickCount=0;
    }
    void configure(const BoardValues& v,bool refined=false) noexcept{
        refinedTS=refined;
        for(auto p:{wahCircuit,fuzzCircuit,boostCircuit,octCircuit,siCircuit})target[p]=boardValue(v,p);
        moving=false;for(size_t i=0;i<boardLayout;++i)target[i]=boardValue(v,static_cast<BoardParam>(i));
        for(size_t i=bbPedalOn;i<baseBoardCount;++i)target[i]=boardValue(v,static_cast<BoardParam>(i));
        for(int i=0;i<13;++i)if(!pedalInstalled(v,i))target[devices[size_t(i)].on]=0;
        for(size_t i=0;i<boardLayout;++i)moving|=target[i]!=smooth[i];
        for(size_t i=bbPedalOn;i<baseBoardCount;++i)moving|=target[i]!=smooth[i];
        order=pedalOrder(v);free=positionedBoardDynamics(v);extras=boardValue(v,extraMask)>0||wet[8]>1e-5f||wet[9]>1e-5f||wet[10]>1e-5f;if(free||extras)fullOrder=extendedPedalOrder(v);
        if(first){smooth=target;moving=false;for(int j=0;j<11;++j)wet[j]=target[devices[j+2].on];first=false;}
    }
    const auto& signalOrder()const noexcept{return order;}
    void advance() noexcept{
        // Device on/off envelopes, plus smoothing for all continuous knobs.
        if(moving){moving=false;for(size_t i=0;i<boardLayout;++i){float diff=target[i]-smooth[i];if(std::abs(diff)>1e-4f){smooth[i]+=coef*diff;moving=true;}else smooth[i]=target[i];}
            for(size_t i=bbPedalOn;i<baseBoardCount;++i){float diff=target[i]-smooth[i];if(std::abs(diff)>1e-4f){smooth[i]+=coef*diff;moving=true;}else smooth[i]=target[i];}}
    }
    float runDrive(int d,float x) noexcept{
            wet[d]+=coef*(target[devices[d+2].on]-wet[d]);if(wet[d]<1e-5f&&target[devices[d+2].on]==0)return x;
            float y=x;
            switch(d){
                case 0:{
                    env+=.0006f*(std::abs(x)-env);
                    const float pos=target[wahAuto]>.5f?std::clamp(env*5,0.f,1.f):smooth[wahPos]*.01f;
                    y=x+((target[wahCircuit]>.5f?vintageWah.tick(x,pos,int(target[wahCircuit])):wah(x,pos))-x)*smooth[wahWet]*.01f;break;
                }
                case 1:{
                    if(target[octCircuit]>.5f){y=transformerOctave.tick(x,smooth[octAmount]*.01f)*db(smooth[octLevel]);break;}
                    double o=octHP.hp(x,fs,10000,88e-9);o=octLP.lp(std::abs(o)*1.9,fs,10000,6.1e-9);
                    y=float(x+(o-x)*smooth[octAmount]*.0084f)*db(smooth[octLevel]);break;
                }
                case 2:{
                    if(target[fuzzCircuit]>.5f){y=vintageFuzz.tick(x,smooth[geFuzz]*.1,int(target[fuzzCircuit]))*db(smooth[geLevel]);break;}
                    double z=geHP.hp(x,fs,10000,120e-9);y=float((std::tanh((x+.2*z)*(3+smooth[geFuzz]*1.05)+.23)-std::tanh(.23))*.82);
                    y=float(geLP.lp(y,fs,10000,5e-9))*db(smooth[geLevel]);break;
                }
                case 3:{
                    if(target[siCircuit]>.5f){y=silicon.tick(x,smooth[siFuzz]*.1f)*db(smooth[siLevel]);break;}
                    double z=siHP.hp(x,fs,10000,120e-9);y=float((std::tanh((x+.2*z)*(3+smooth[siFuzz]*1.05)+.095)-std::tanh(.095))*.82);
                    y=float(siLP.lp(y,fs,10000,3e-9))*db(smooth[siLevel]);break;
                }
                case 4:y=tsA.tick(x,smooth[ts808Drive]*.1,smooth[ts808Tone]*.1,smooth[ts808Level],0,refinedTS);break;
                case 5:y=tsB.tick(x,smooth[ts9Drive]*.1,smooth[ts9Tone]*.1,smooth[ts9Level],1,refinedTS);break;
                case 6:y=target[boostCircuit]>.5f?rangemaster.tick(x,smooth[boostLevel]/18.f)*db(smooth[boostLevel]*.45f):x*db(smooth[boostLevel]);break;
                case 7:y=tsC.tick(x,smooth[ts10Drive]*.1,smooth[ts10Tone]*.1,smooth[ts10Level],2,refinedTS);break;
                case 8:y=bb.tick(x,smooth[bbPedalGain]*.1,smooth[bbPedalTone]*.1,smooth[bbPedalVol]*.1);break;
                case 9:y=timmy.tick(x,smooth[timmyGain]*.1,smooth[timmyBass]*.1,smooth[timmyTreble]*.1,smooth[timmyVol]*.1,int(target[timmyClip]));break;
                case 10:y=gladio.tick(x,smooth[gladioGain]*.1,smooth[gladioTone]*.1,smooth[gladioClean]*.1,smooth[gladioVol]*.1,target[gladioComp]>.5f);break;
            }
            x=std::clamp(x+(y-x)*wet[d],-8.f,8.f);
        return x;
    }
    float runOne(int dev,float x) noexcept {
        if(dev>=2)return runDrive(dev-2,x);
            const float av=std::abs(x);
            if(dev==0){
                dynGateEnv+=(av>dynGateEnv?dynAttack:dynRelease)*(av-dynGateEnv);
                const float amount=smooth[gateOn]*smooth[gateThresh];
                const float threshold=.0005f+.03f*amount*.01f;
                const float request=amount<=.01f?1.f:std::clamp((dynGateEnv-threshold)/(threshold+.00001f),0.f,1.f);
                dynGain+=(request>dynGain?dynOpen:dynClose)*(request-dynGain);x*=dynGain;
            }else{
                dynCompEnv+=(av>dynCompEnv?dynAttack:dynRelease)*(av-dynCompEnv);
                x/=1.f+smooth[compOn]*smooth[compAmount]*.08f*std::max(0.f,dynCompEnv-.075f);
            }

        return x;
    }
    bool dynamicsPositioned() const noexcept{return free;}
    bool hasWet() const noexcept{
        if(smooth[gateOn]>1e-5f||smooth[compOn]>1e-5f)return true;
        for(float w:wet)if(w>1e-5f)return true;
        return false;
    }
    float tick(float x) noexcept{
        advance();
        if(!free){if(extras){for(int dev:fullOrder)if(dev>=2)x=runDrive(dev-2,x);}else{for(int d:order)x=runDrive(d,x);}}
        else for(int dev:fullOrder)x=runOne(dev,x);
        return x;
    }
};
class PedalBoard {
    PedalCore primary,secondary;
    StudioPedalOrder order{};
    bool moved=false;
    bool copies=false,secondaryReady=false;vintagepedal::OpticalVibe vibe;
    float rate=192000;
public:
    void prepare(float fs){rate=fs;primary.prepare(fs);vibe.prepare(fs);copies=secondaryReady=false;}
    void configure(const BoardValues& v,bool refined=false) noexcept {
        primary.configure(v,refined);
        vibe.configure(vibeActive(v),boardValue(v,vibeRate),boardValue(v,vibeDepth)*.01f,int(boardValue(v,vibeMode)),boardValue(v,vibeVolume));
        moved=vibeInstalled(v)&&boardValue(v,vibePos)>0;order=studioPedalOrder(v);
        const int mask=int(boardValue(v,duplicateMask));
        copies=mask!=0||(secondaryReady&&secondary.hasWet());
        if(!copies)return;
        if(!secondaryReady){secondary.prepare(rate);secondaryReady=true;}
        auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;
        b[boardMask]=float(mask&1023);b[extraMask]=float((mask>>10)&7);
        for(size_t i=0;i<baseBoardCount;++i)if(duplicateParamMap[i]!=BoardCount)b[i]=v[duplicateParamMap[i]];
        b[wahCircuit]=v[copy_wahCircuit];b[fuzzCircuit]=v[copy_fuzzCircuit];b[boostCircuit]=v[copy_boostCircuit];b[octCircuit]=v[copy_octCircuit];b[siCircuit]=v[copy_siCircuit];
        secondary.configure(b,refined);
    }
    const auto& signalOrder()const noexcept{return primary.signalOrder();}
    float tick(float x) noexcept {
        if(!copies&&!moved)return vibe.tick(primary.tick(x));
        primary.advance();if(copies)secondary.advance();
        for(int d:order){
            if(d==vibeDevice){if(moved)x=vibe.tick(x);continue;}
            if(d>=13){if(copies)x=secondary.runOne(d-13,x);}
            else if(d>=2||primary.dynamicsPositioned())x=primary.runOne(d,x);
        }
        return moved?x:vibe.tick(x);
    }
};
}
