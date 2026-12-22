#pragma once
#include "Engine.h"
#include "Studio.h"
#include <string>
#include <utility>
namespace srv {
constexpr int laneCount=4;
enum MixParam : size_t {enabled, mute, solo, level, pan, polarity, alignMs, rotaryRoute, motorMode, micAngle, stereoWidth, micDistance, rotorDepth, crossLow, crossHigh, accel, decel, MixCount};
inline constexpr std::array<Spec,MixCount> mixSpecs{{
    {"enabled","Power",Group::Amp,0,1,1,0,"","Off|On"},
    {"mute","Mute",Group::Amp,0,1,1,0,"","Off|On"},
    {"solo","Solo",Group::Amp,0,1,1,0,"","Off|On"},
    {"level","Fader",Group::Amp,-60,12,.1f,-6,"dB",nullptr},
    {"pan","Pan",Group::Amp,-100,100,1,0,"%",nullptr},
    {"polarity","Polarity",Group::Amp,0,1,1,0,"","Normal|Invert"},
    {"align","Alignment",Group::Amp,0,15,.01f,0,"ms",nullptr},
    {"rotaryRoute","Rotary routing",Group::Effects,0,3,1,0,"","Off|Parallel|Crossover|Rotary only"},
    {"motor","Motor",Group::Effects,0,3,1,2,"","Stop|Slow 40 RPM|Fast 340 RPM|Custom"},
    {"micAngle","Mic angle",Group::Effects,0,180,1,90,"deg",nullptr},
    {"stereoWidth","Stereo spread",Group::Effects,0,100,1,90,"%",nullptr},
    {"micDistance","Rotor distance",Group::Effects,.08f,1.8f,.01f,.35f,"m",nullptr},
    {"rotorDepth","Rotor depth",Group::Effects,0,100,1,85,"%",nullptr},
    {"crossLow","Crossover low",Group::Effects,100,800,1,280,"Hz",nullptr},
    {"crossHigh","Crossover high",Group::Effects,1200,6500,10,3700,"Hz",nullptr},
    {"accel","Spin up",Group::Effects,.1f,6,.01f,1.2f,"s",nullptr},
    {"decel","Spin down",Group::Effects,.1f,8,.01f,2,"s",nullptr}
}};
enum MainParam : size_t {rigMode,frontOn,mainLevel,mainLeft,mainRight,legacyMainLevel,legacyRackMask,MainCount};
inline constexpr std::array<Spec,MainCount> mainSpecs{{
    {"rigMode","Engine",Group::Amp,0,1,1,1,"","Legacy 0.2|Multi-amp"},
    {"frontOn","Global pedalboard",Group::Pedals,0,1,1,0,"","Bypassed|Active"},
    {"mainLevel","Rig output",Group::Effects,-24,6,.1f,-3,"dB",nullptr},
    {"mainLeft","Main left",Group::Effects,-60,12,.1f,0,"dB",nullptr},
    {"mainRight","Main right",Group::Effects,-60,12,.1f,0,"dB",nullptr},
    {"legacyMainLevel","Legacy main master",Group::Effects,-24,6,.1f,0,"dB",nullptr},
    {"legacyRackMask","Legacy rack installed",Group::Pedals,-1,15,1,-1,"",nullptr}
}};
constexpr size_t frontCount=12; // same first twelve original params as a shared board
using MixValues=std::array<float,MixCount>;
using MainValues=std::array<float,MainCount>;
struct LaneSettings {CabValues cabExtra=cabDefaults();Values tone{}; MixValues mix{}; BoardValues board=boardDefaults(); CircuitValues circuit=circuitDefaults(); FxValues fx=fxDefaults(); NamToneValues namTone{};};
struct RigSettings {MainValues main{};Values front{};BoardValues frontBoard=boardDefaults();PerfValues performance=perfDefaults();std::array<LaneSettings,laneCount> lanes{};StudioSettings studio{};};
inline float safeSpec(const Spec& s,float v) noexcept {
    if(!std::isfinite(v))return s.def;
    v=std::clamp(v,s.min,s.max);return s.choices?std::round(v):v;
}
inline std::string laneId(int lane,size_t param){
    return lane==0?specs[param].id:std::string("lane")+char('A'+lane)+"_"+specs[param].id;
}
inline std::string mixId(int lane,size_t param){return std::string("mix")+char('A'+lane)+"_"+mixSpecs[param].id;}
inline std::string frontId(size_t param){return std::string("front_")+specs[param].id;}
inline RigSettings rigDefaults(){
    RigSettings r{};
    for(size_t i=0;i<MainCount;++i)r.main[i]=mainSpecs[i].def;
    r.front=defaults(); r.front[pedal]=0;r.front[compression]=0;r.front[pedalLevel]=0;
    for(int l=0;l<laneCount;++l){
        auto& p=r.lanes[size_t(l)]; p.tone=defaults();p.tone[blend]=0;
        // Lane A retains exact legacy defaults until loading a new multi rig.
        if(l==0)p.tone=defaults();
        for(size_t i=0;i<MixCount;++i)p.mix[i]=mixSpecs[i].def;
        p.mix[enabled]=l==0?1.f:0.f;
    }
    return r;
}
// Approximate first-device loads (kohm). This is topology-aware rather than
// an assertion of exact impedance for every real pedal/capture.
inline float firstDeviceLoad(const BoardValues& b,const Values& v,const CircuitValues* circuit=nullptr,bool nam=false) noexcept {
    if(boardValue(b,modularBoard)>.5f){
        constexpr float load[]{1000,1000,68,100,10,20,500,500,1000,500,1000,510,1000};
        for(int i:studioPedalOrder(b)){
            if(i==vibeDevice){if(vibeActive(b))return 100.f;continue;}
            if(!pedalEnabled(b,i))continue;
            if(i%13==8&&boardValue(b,i<13?boostCircuit:copy_boostCircuit)>.5f)return 12.f;
            if(i%13==2&&boardValue(b,i<13?wahCircuit:copy_wahCircuit)>.5f)return 68.f;
            if(i%13==4&&boardValue(b,i<13?fuzzCircuit:copy_fuzzCircuit)>.5f)return boardValue(b,i<13?fuzzCircuit:copy_fuzzCircuit)>1.5f?12.f:8.f;
            if(i%13==5&&boardValue(b,i<13?siCircuit:copy_siCircuit)>.5f)return 8.f;
            if(i%13==3&&boardValue(b,i<13?octCircuit:copy_octCircuit)>.5f)return 22.f;
            return load[i%13];
        }
    }else{
        if(safeValue(wahMode,v[wahMode])>.5f)return 68;
        if(safeValue(octave,v[octave])>.01f)return 100;
        switch(int(safeValue(pedal,v[pedal]))){case 1:case 2:return 500;case 3:return 10;case 4:return 20;case 5:return 1000;}
    }
    if(!circuit)return 0; // no active front device
    if(nam)return 1000;
    if(effectiveVintageModel(*circuit)>0)return circuitValue(*circuit,eraLowInput)>.5f?136.f:1000.f; // nominal vintage high/low input load estimate
    const int model=int(safeValue(ampModel,v[ampModel]));
    if(model==7&&circuitValue(*circuit,bbMode)>.5f){const int jack=int(circuitValue(*circuit,bbJack));return (jack&1)?(jack>=4?68.f:136.f):(jack>=4?500.f:1000.f);}
    if((model==0||model==1||model==6)&&circuitValue(*circuit,ampInput)>.5f)return 136;
    return 1000;
}
inline int legacyGlobalConfiguredMask(const Values& v) noexcept {
    auto a=[&](Param p){return safeValue(p,v[p]);};
    const bool configured[]{a(input)!=0||a(gate)>0||a(compression)>0,
        a(wahMode)>0&&a(wahMix)>0,a(pedal)>0,a(octave)>0||a(boost)>0};
    int mask=0;for(int i=0;i<4;++i)if(configured[i])mask|=1<<i;
    return mask;
}
inline int legacyGlobalDisplayedMask(const RigSettings& r) noexcept {
    const int installed=int(safeSpec(mainSpecs[legacyRackMask],r.main[legacyRackMask]));
    return installed<0?legacyGlobalConfiguredMask(r.front):installed;
}
inline Values legacyGlobalTone(const RigSettings& r) noexcept{
    auto v=r.front;
    if(boardValue(r.frontBoard,modularBoard)<.5f){
        const int mask=int(safeSpec(mainSpecs[legacyRackMask],r.main[legacyRackMask]));
        auto on=[&](int i){return (mask<0||(mask&(1<<i)))&&studioValue(legacySwitchSpec,r.studio.legacyGlobalPower[i])>.5f;};
        if(!on(0)){v[input]=v[gate]=v[compression]=0;}
        if(!on(1))v[wahMode]=0;
        if(!on(2))v[pedal]=0;
        if(!on(3))v[octave]=v[boost]=0;
    }return v;
}
inline float effectiveInputLoadK(const RigSettings& r) noexcept{
    if(iv(r.studio.pickup,loadMode)<.5f)return iv(r.studio.pickup,loadK);
    if(safeSpec(mainSpecs[rigMode],r.main[rigMode])<.5f)
        return firstDeviceLoad(boardDefaults(),r.lanes[0].tone,&r.lanes[0].circuit,fxValue(r.lanes[0].fx,namOn)>.5f);
    if(safeSpec(mainSpecs[frontOn],r.main[frontOn])>.5f){
        auto front=legacyGlobalTone(r);float load=firstDeviceLoad(r.frontBoard,front);if(load>0)return load;
    }
    double g=0;for(auto& l:r.lanes)if(safeSpec(mixSpecs[enabled],l.mix[enabled])>.5f)
        g+=1./firstDeviceLoad(l.board,l.tone,&l.circuit,fxValue(l.fx,namOn)>.5f);
    return g>0?std::max(2.f,float(1/g)):1000;
}
inline RotarySettings rotarySettings(const LaneSettings& l){
    auto v=[&](MixParam p){return safeSpec(mixSpecs[p],l.mix[p]);};
    RotarySettings r;
    r.route=static_cast<RotaryRoute>(int(v(rotaryRoute)));
    r.speed=static_cast<MotorMode>(int(v(motorMode)));
    r.customHz=safeValue(rotaryRate,l.tone[rotaryRate]);r.amount=percent(safeValue(rotary,l.tone[rotary]));
    r.width=percent(v(stereoWidth));r.angleDeg=v(micAngle);r.distance=v(micDistance);
    r.depth=percent(v(rotorDepth));r.lowHz=v(crossLow);r.highHz=v(crossHigh);
    r.rampUp=v(accel);r.rampDown=v(decel);
    r.model=int(circuitValue(l.circuit,rotaryCircuit));r.direct=percent(circuitValue(l.circuit,rotaryDirect));
    r.azimuth=circuitValue(l.circuit,rotaryAzimuth);r.height=percent(circuitValue(l.circuit,rotaryHeight));r.room=percent(circuitValue(l.circuit,rotaryRoom));
    r.micType=int(circuitValue(l.circuit,rotaryMicType));r.separateMics=circuitValue(l.circuit,rotaryMicMode)>.5f;
    r.hornMicType=int(circuitValue(l.circuit,rotaryHornMicType));r.hornAzimuth=circuitValue(l.circuit,rotaryHornAzimuth);
    r.hornHeight=percent(circuitValue(l.circuit,rotaryHornHeight));r.hornDistance=circuitValue(l.circuit,rotaryHornDistance);
    r.drumLevelDb=circuitValue(l.circuit,rotaryDrumLevel);r.hornLevelDb=circuitValue(l.circuit,rotaryHornLevel);
    r.drumPan=circuitValue(l.circuit,rotaryDrumPan)*.01f;r.hornPan=circuitValue(l.circuit,rotaryHornPan)*.01f;return r;
}
struct RigPreset{const char* name;const char* pickup;RigSettings settings;};
inline LaneSettings makeLane(int amp,int cab,float drv,float fader,float stereo,float dirt=0){
    LaneSettings l; l.tone=defaults();l.tone[blend]=0;l.tone[ampModel]=float(amp);l.tone[cabModel]=float(cab);
    l.tone[drive]=drv;l.tone[pedal]=dirt>0?2:0;l.tone[pedalDrive]=dirt;l.tone[pedalLevel]=dirt>0?2:0;l.tone[reverb]=12;l.tone[output]=0;
    for(size_t i=0;i<MixCount;++i)l.mix[i]=mixSpecs[i].def;
    l.mix[enabled]=1;l.mix[level]=fader;l.mix[pan]=stereo;return l;
}
inline const std::array<RigPreset,11>& rigs(){
    static const auto bank=[]{
        std::array<RigPreset,11> a{};
        auto base=[](const char* n,const char* p){return RigPreset{n,p,rigDefaults()};};
        a[0]=base("Texas Flood - Dual Combo","Neck");
        a[0].settings.lanes[0]=makeLane(0,0,4.8f,-7,-22,2.2f);
        a[0].settings.lanes[1]=makeLane(1,1,4.2f,-8,22);
        a[1]=base("Pride and Joy - Clean + Drive","Neck / middle");
        a[1].settings.lanes[0]=makeLane(0,0,5.2f,-7,-18,2);
        a[1].settings.lanes[1]=makeLane(5,2,1.9f,-9,18);
        a[2]=base("Cold Shot - Vibratone Crossover","Neck / middle");
        a[2].settings.lanes[0]=makeLane(1,1,4.0f,-8,0,1.4f);
        a[2].settings.lanes[0].mix[rotaryRoute]=2;
        a[2].settings.lanes[0].tone[rotary]=90;
        a[2].settings.lanes[0].mix[motorMode]=2;
        a[2].settings.lanes[1]=makeLane(0,0,3.6f,-13,0);
        a[3]=base("Cold Shot - Dedicated Rotary Driver","Neck / middle");
        a[3].settings.lanes[0]=makeLane(0,0,4.1f,-9,-10,1.3f);
        a[3].settings.lanes[1]=makeLane(1,1,3.3f,-7,0);
        a[3].settings.lanes[1].mix[rotaryRoute]=3;a[3].settings.lanes[1].tone[rotary]=100;
        a[4]=base("Lenny - Twin / Steel String","Neck");
        a[4].settings.lanes[0]=makeLane(6,3,1.6f,-3,-28);
        a[4].settings.lanes[1]=makeLane(5,2,1.3f,-4,28);
        for(int j=0;j<2;++j){a[4].settings.lanes[j].tone[reverb]=34;a[4].settings.lanes[j].tone[reverbDecay]=52;}
        a[5]=base("1984 - Four Combo Stack","Neck / bridge");
        a[5].settings.lanes[0]=makeLane(0,0,5.0f,-11,-35,2.0f);
        a[5].settings.lanes[1]=makeLane(0,0,2.2f,-12,35);
        a[5].settings.lanes[2]=makeLane(1,1,5.0f,-12,-12);
        a[5].settings.lanes[3]=makeLane(1,1,4.1f,-13,12);
        a[6]=base("1988 - Major / Steel String","Neck / bridge");
        a[6].settings.lanes[0]=makeLane(4,2,4.8f,-8,-24);
        a[6].settings.lanes[1]=makeLane(5,2,2.0f,-7,24);
        a[7]=base("1990 - Double Tweed","Neck / middle");
        a[7].settings.lanes[0]=makeLane(2,0,5.3f,-8,-24,2.1f);
        a[7].settings.lanes[1]=makeLane(2,0,3.4f,-9,24);
        a[8]=base("Voodoo Child - Wah / Dual Stack","Neck / bridge");
        a[8].settings.lanes[0]=makeLane(4,4,5.6f,-9,-22,4);
        a[8].settings.lanes[1]=makeLane(1,1,4.9f,-10,22);
        a[8].settings.main[frontOn]=1;a[8].settings.front[wahMode]=1;a[8].settings.front[octave]=38;
        a[9]=base("Riviera - Spacious Clean","Neck");
        a[9].settings.lanes[0]=makeLane(5,2,1.2f,-3,-32);
        a[9].settings.lanes[1]=makeLane(6,3,1.3f,-5,32);
        for(int j=0;j<2;++j){a[9].settings.lanes[j].tone[reverb]=38;a[9].settings.lanes[j].tone[reverbDecay]=58;}
        a[10]=base("Late 80s - Major / Steel / Rotary","Neck / bridge");
        a[10].settings.lanes[0]=makeLane(4,2,4.6f,-11,-25);
        a[10].settings.lanes[1]=makeLane(5,2,2.1f,-10,25);
        a[10].settings.lanes[2]=makeLane(1,1,3.1f,-11,0);
        a[10].settings.lanes[2].mix[rotaryRoute]=3;a[10].settings.lanes[2].tone[rotary]=100;
        return a;
    }();return bank;
}
// The five-amp preset at old index 42 was retired in v0.6; subsequent
// program indices migrate by stableProgramId/migrateProgramId below.
inline void migratePedalsToBoard(LaneSettings& l){
    l.board=boardDefaults();l.board[modularBoard]=1;
    auto& b=l.board;const auto& v=l.tone;
    if(v[gate]>0){b[gateOn]=1;b[gateThresh]=v[gate];}
    if(v[compression]>0){b[compOn]=1;b[compAmount]=v[compression];}
    if(v[wahMode]>0){b[wahOn]=1;b[wahPos]=v[wahPosition];b[wahAuto]=v[wahMode]==2?1:0;b[wahWet]=v[wahMix];}
    if(v[octave]>0){b[octOn]=1;b[octAmount]=v[octave];}
    switch(int(v[pedal])){
        case 1:b[ts808On]=1;b[ts808Drive]=v[pedalDrive];b[ts808Tone]=v[pedalTone];b[ts808Level]=v[pedalLevel];break;
        case 2:b[ts9On]=1;b[ts9Drive]=v[pedalDrive];b[ts9Tone]=v[pedalTone];b[ts9Level]=v[pedalLevel];break;
        case 3:b[geOn]=1;b[geFuzz]=v[pedalDrive];b[geLevel]=v[pedalLevel];break;
        case 4:b[siOn]=1;b[siFuzz]=v[pedalDrive];b[siLevel]=v[pedalLevel];break;
        case 5:b[boostOn]=1;b[boostLevel]=std::clamp(v[pedalLevel]+v[pedalDrive],0.f,18.f);break;
    }
}
inline const std::array<RigPreset,6>& circuitRigs(){
    static const auto bank=[]{
        std::array<RigPreset,6> a{};
        a[0]={"AB763 - Texas Dual Combo","Neck",rigs()[0].settings};
        a[1]={"AB763 - Pride / TS808","Neck / middle",rigs()[1].settings};
        a[2]={"AB763 - Cold Shot Crossover","Neck / middle",rigs()[2].settings};
        a[3]={"AB763 - Four Combo Stack","Neck / bridge",rigs()[5].settings};
        a[4]={"AB763 - Clean Super / 15","Neck",rigs()[0].settings};
        a[5]={"AB763 - 808 + 9 Stack","Neck",rigs()[0].settings};
        for(auto& preset:a)for(int i=0;i<laneCount;++i){
            auto& l=preset.settings.lanes[i];if(l.mix[enabled]<.5f)continue;
            migratePedalsToBoard(l);l.circuit[ampCircuit]=l.tone[ampModel]<2?1:0;
            l.circuit[ampChannel]=1;l.circuit[ampBright]=1;l.tone[blend]=0;
            if(l.circuit[ampCircuit]>.5f){l.tone[master]=7.5f;l.tone[drive]=std::min(7.5f,l.tone[drive]+1.4f);}
        }
        auto& pride=a[1].settings.lanes[0].board;pride[ts9On]=0;pride[ts808On]=1;pride[ts808Drive]=1.6f;pride[ts808Level]=3;
        for(int i=0;i<2;++i){auto& l=a[4].settings.lanes[i];l.tone[drive]=3;l.board=boardDefaults();l.board[modularBoard]=1;l.tone[reverb]=30;l.mix[level]=-4;}
        auto& stack=a[5].settings.lanes[0].board;stack[ts808On]=stack[ts9On]=1;stack[ts808Drive]=1.2f;stack[ts9Drive]=1.8f;stack[ts808Level]=-1;stack[ts9Level]=0;
        return a;
    }();return bank;
}
// Evidence-backed starting configurations. Specific settings remain
// independently authored, rather than claimed exact studio settings.
inline constexpr int researchCount=26;
inline constexpr std::array<const char*,researchCount> researchNames{{
    "Texas Flood / Studio","Pride and Joy / Studio","Love Struck Baby / Studio","Tell Me / Studio",
    "Testify / Studio","Rude Mood / Studio","Mary Had a Little Lamb / Solo","Lenny / Clean",
    "Couldn't Stand the Weather / Rotary","Cold Shot / Vibratone","Tin Pan Alley / Low Rotor",
    "Voodoo Child / Wah","Voodoo Child / Octave Lead","Scuttle Buttin' / Lead","The Things That I Used to Do / Blues",
    "Say What! / Wah","Look at Little Sister / Rhythm","Ain't Gone 'n' Give Up on Love / Lead",
    "Change It / Drive","Life Without You / Lead","Crossfire / Lead","Tightrope / Lead",
    "The House Is Rockin' / Drive","Wall of Denial / Lead","Leave My Girl Alone / Lead","Riviera Paradise / Clean"
}};
inline const char* researchAlbum(int i){return i<8?"1983 | Texas Flood":i<15?"1984 | Couldn't Stand the Weather":i<20?"1985 | Soul to Soul":"1989 | In Step";}
inline const char* researchNote(int i){
    if(i==1||i==6)return "Session amp rig documented; Dimension D in solo mix documented; pedal revision disputed.";
    if(i==7)return "Lenny Strat documented; session amp choices not isolated for this track.";
    if(i==8||i==9)return "Vibratone documented on recording; amp driver and dial settings estimated.";
    if(i==10)return "Low Leslie effect documented on quiet break; rest of rig estimated.";
    if(i==11||i==12)return "Vox wah used for Hendrix covers; octave variant is an optional interpretation.";
    if(i==15)return "Dual wah technique documented; one envelope/manual wah is an approximation.";
    if(i==25)return "Lenny guitar documented by Rene Martinez; amp combination and settings estimated.";
    if(i<8)return "Texas Flood session Vibroverb + Dumbleland rig documented; track mix and pedal settings estimated.";
    if(i>=20)return "In Step session amp pool documented; this track's specific combination not established.";
    return "Period rig documented; track-specific equipment and control settings estimated.";
}
inline const std::array<RigPreset,researchCount>& researchedRigs(){
    static const auto bank=[]{
        std::array<RigPreset,researchCount> out{};
        for(int j=0;j<researchCount;++j){
            auto r=rigDefaults();r.performance[monoDI]=1;r.performance[autoHeadroom]=1;r.main[mainLevel]=-5;
            auto& a=r.lanes[0];auto& b=r.lanes[1];
            // Preserve useful author-created EQ, pickup and gain targets.
            const auto& old=presets()[size_t(j)].values;
            if(j<8){
                // Mullen miked a Vibroverb and Dumbleland, rather than all
                // three physical amps independently. Steel String Clean
                // is an explicitly approximate Dumbleland stand-in.
                a=makeLane(1,1,j==7?2.3f:5.3f,-7,-10,j==7?0:1.7f);
                b=makeLane(5,2,j==7?1.1f:2.1f,-8,10);
            }else if(j>=20){
                a=makeLane(j==22?2:j==24?1:j==25?6:4,j==22?0:j==24?1:j==25?3:2,j==25?2:5.2f,-8,-14,j==25?0:2.5f);
                b=makeLane(5,2,j==25?1.1f:2.2f,-9,14);
            }else{
                a=makeLane(1,1,j==10?2.6f:5.1f,-8,-12,j==10?0:2.2f);
                b=makeLane(0,0,j==10?2.0f:3.1f,-10,12);
            }
            for(int k=0;k<2;++k){
                auto& l=r.lanes[k];l.tone[bass]=old[bass];l.tone[mid]=old[mid];l.tone[treble]=old[treble];l.tone[reverbDecay]=old[reverbDecay];l.tone[reverb]=std::min(old[reverb],30.f);
                l.tone[master]=7.4f;l.tone[blend]=0;l.tone[microphone]=0;l.tone[micPosition]=55;
                l.fx[spaceType]=1;l.fx[preDelay]=0;l.fx[spaceDamp]=48;
                l.fx[tremOn]=0;l.fx[delayOn]=0;l.fx[rotaryOn]=0;
                l.circuit[ampCircuit]=(l.tone[ampModel]==0||l.tone[ampModel]==1||l.tone[ampModel]==6)?1:0;
                migratePedalsToBoard(l);
                // TS9 documented as the common early/mid-eighties pedal;
                // TS808 remains available where first-album accounts differ.
                if(j>=20&&l.board[ts9On]>.5f){l.board[ts10On]=1;l.board[ts10Drive]=l.board[ts9Drive];l.board[ts10Level]=l.board[ts9Level];l.board[ts9On]=0;}
            }
            if(j==8||j==9||j==10){
                a.fx[rotaryOn]=1;a.mix[rotaryRoute]=2;a.tone[rotary]=j==10?35:90;a.mix[motorMode]=j==10?1:2;
                if(j==9){a.mix[rotaryRoute]=3;a.tone[rotary]=100;b.mix[level]=-13;}
            }
            if(j==11||j==12||j==15){r.main[frontOn]=1;r.frontBoard=boardDefaults();r.frontBoard[modularBoard]=1;r.frontBoard[wahOn]=1;r.frontBoard[wahPos]=49;r.frontBoard[wahAuto]=j==15?1:0;if(j==12)r.frontBoard[octOn]=1;}
            if(j==16){a.fx[rotaryOn]=1;a.mix[rotaryRoute]=2;a.tone[rotary]=45;} // period-appropriate interpretation, not verified
            if(j==19){a.fx[delayOn]=1;a.tone[delay]=9;}
            if(j==7||j==25){for(int k=0;k<2;++k){auto& l=r.lanes[k];l.board=boardDefaults();l.board[modularBoard]=1;l.tone[reverb]=j==25?29:27;l.fx[spaceType]=2;}}
            out[j]={researchNames[j],presets()[size_t(j)].pickup,r};
        }
        return out;
    }();return bank;
}
// v0.5 factory index 42 was the five-amp stack. All later entries shift by one.
inline int stableProgramId(int i){return i>=42?i+1:i;}
inline int migrateProgramId(int i){return i>42?i-1:i==42?37:i;}
inline int legacyProgramCount(){return int(presets().size()+rigs().size());}
inline int previousProgramCount(){return legacyProgramCount()+int(circuitRigs().size());}
inline int historicalProgramCount(){return previousProgramCount()+researchCount;}
inline constexpr int calibratedCount=2;
inline const std::array<RigPreset,calibratedCount>& calibratedRigs(){
    static const auto bank=[]{
        std::array<RigPreset,calibratedCount> a{};
        for(int i=0;i<calibratedCount;++i){
            auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=0;
            r.performance[monoDI]=1;r.performance[autoHeadroom]=0;
            auto& l=r.lanes[0];auto& v=l.tone;
            v[ampModel]=0;v[cabModel]=i?6:0;v[input]=v[output]=0;
            v[gate]=v[compression]=v[pedal]=v[octave]=v[boost]=v[wahMode]=v[blend]=0;
            v[delay]=v[reverb]=v[tremolo]=v[rotary]=0;
            v[drive]=5.5f;v[master]=i?7.5f:8.25f;v[bass]=v[mid]=i?6.5f:7.25f;
            v[treble]=i?5.f:5.75f;v[presence]=i?3.5f:2.75f;v[micPosition]=i?35.f:62.f;
            l.circuit[ampCircuit]=1;l.circuit[ampChannel]=1;l.circuit[ampBright]=1;
            r.studio.ampDetail[0]=1;
            l.mix[level]=i?-9.6f:-10.7f; // training-only reference level, rounded to parameter step
            a[i]={i?"Super Reverb - Reference (cab bypass)":"Super Reverb - Reference (4x10)","Any / matched DI",r};
        }return a;
    }();return bank;
}
inline int srvProgramCount(){return historicalProgramCount()+calibratedCount;}
inline constexpr int claptonCount=35;
inline int claptonEraIndex(int i){
    if(i>=18){constexpr int eras[]{0,0,2,2,2,2,3,4,4,5,5,5,1,2,2,2,5};return eras[std::clamp(i-18,0,16)];}
    return i<2?0:i<6?1:i<11?2:i<12?3:i<15?4:5;
}
inline const char* claptonEra(int i){
    constexpr const char* names[]{"1963-65 Yardbirds","1966 Bluesbreakers","1966-69 Cream","1969 Blind Faith","1970 Derek and the Dominos","1974-79 Solo"};
    return names[claptonEraIndex(i)];
}
inline const char* claptonNote(int i){
    if(i>=18){
        if(i==30)return "Optional Rangemaster experiment; its use on Beano is not confirmed.";
        if(i==31||i==33)return "Germanium fuzz comparison, not a documented Clapton pedal setting.";
        if(i==23)return "Badge live-style rotary interpretation; not a claim about the studio bridge.";
        if(i==24)return "Blind Faith era Dual Showman with wah; exact session amp and settings uncertain.";
        if(i==25||i==26)return "Champ family interpretation of the Layla sessions; exact revision and take settings uncertain.";
        if(i>=27)return "1970s Music Man / Cry Baby tonal interpretation; exact recording setup not verified.";
        return "Period circuit-family interpretation; gain, EQ, cabinet and exact track setup are listening estimates.";
    }
    if(i<2)return "Era proxy: British Club instead of AC30; no track-specific amp proof.";
    if(i<6)return "1966 Beano Les Paul and driven 1962/JTM45 family; suggested settings, British 4x12 substitute for 2x12.";
    if(i==10)return "Badge: 1970s documented live rotary approach, not an attribution of the studio bridge part.";
    if(i<11)return "Cream JTM45/100 / 100W Marshall rig: KT66 1962 and 4x12 tonal proxy; exact model pending.";
    if(i<12)return "Blind Faith era Dual Showman proxy using Twin; wah lead, studio amp uncertain.";
    if(i<15)return "Clapton confirmed Fender Champs on Layla sessions; Tweed 4x10 proxy, not Duane's part.";
    return "1970s Strat tone estimate; Twin circuit proxy for Music Man / Fender rigs; track amp not verified.";
}
inline const std::array<RigPreset,claptonCount>& claptonRigs(){
    static const auto bank=[]{
        std::array<RigPreset,claptonCount> a{};
        // Only historically plausible pedals. The three new modern
        // overdrives are user choices, never represented as 1960s gear.
        auto build=[&](int i,const char* name,const char* pickup,int model,int cab,float gain,float vol,
                       float bassV,float midV,float treb,float pres,float rev,bool wah=false,bool rotaryFX=false){
            auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-3;
            r.performance[monoDI]=1;
            auto& l=r.lanes[0];l=makeLane(model,cab,gain,-10,0);
            auto& v=l.tone;v[input]=v[output]=0;v[master]=vol;
            v[bass]=bassV;v[mid]=midV;v[treble]=treb;v[presence]=pres;
            v[gate]=v[compression]=v[pedal]=v[octave]=v[boost]=v[wahMode]=v[blend]=0;
            v[delay]=v[tremolo]=v[rotary]=0;v[reverb]=rev;
            l.board=boardDefaults();l.board[modularBoard]=1;l.board[boardLayout]=1;
            l.board[boardMask]=wah?(1<<2):0;l.board[wahOn]=wah?1:0;l.board[wahPos]=50;
            l.fx[delayOn]=l.fx[tremOn]=0;l.fx[reverbOn]=rev>0?1:0;
            if(model==7&&i>=2){l.circuit[bbMode]=1;l.circuit[bbJack]=0;l.circuit[bbNormalVolume]=gain;l.circuit[bbIntensity]=0;}
            if(model==6){l.circuit[ampCircuit]=1;l.circuit[ampBright]=0;l.circuit[ampChannel]=1;}
            if(rotaryFX){l.fx[rotaryOn]=1;l.mix[rotaryRoute]=1;l.mix[motorMode]=1;v[rotary]=58;}
            a[i]={name,pickup,r};
        };
        build(0,"1964 - Smokestack Lightning (proxy)","Tele bridge",7,3,3.7f,7,5,5,6.5f,5,4);
        build(1,"1964 - I Ain't Got You (proxy)","Tele bridge",7,3,4.5f,7,5,6,6,5,5);
        build(2,"1966 - All Your Love","Les Paul neck / bridge",7,4,7.6f,8,5,7,6.5f,5,5);
        build(3,"1966 - Hideaway","Les Paul bridge",7,4,8.2f,8,4.8f,6.5f,7,5.5f,4);
        build(4,"1966 - Steppin' Out","Les Paul bridge",7,4,8.8f,8,5,7,6.7f,5,4);
        build(5,"1966 - Double Crossing Time","Les Paul neck",7,4,7.1f,8,5.5f,7,5.5f,4,5);
        build(6,"1967 - Sunshine of Your Love (proxy)","SG neck, tone rolled down",7,4,9.3f,8.5f,7,9,8,5,3);
        a[6].settings.lanes[0].circuit[bbJack]=2;
        build(7,"1967 - Tales of Brave Ulysses (proxy)","SG / manual wah",7,4,7.8f,8.5f,5,7,6.5f,5,4,true);
        build(8,"1968 - White Room (proxy)","SG / manual wah",7,4,8.2f,8.5f,5,7,6.8f,5,4,true);
        build(9,"1968 - Crossroads Live (proxy)","SG bridge",7,4,9,8.5f,5.5f,7.5f,6.6f,5.5f,4);
        build(10,"1969 - Badge (live-style rotary proxy)","Humbucker / rotary",7,4,5.2f,7.5f,5,6,6,4,5,false,true);
        build(11,"1969 - Presence of the Lord (proxy)","Humbucker / manual wah",6,3,5.7f,7,5,6,6,4,5,true);
        build(12,"1970 - Layla (Champ proxy)","Strat bridge / middle",2,3,8.3f,8,4.5f,6.5f,6.5f,4,3);
        build(13,"1970 - Bell Bottom Blues (Champ proxy)","Strat neck / middle",2,3,6.5f,7.5f,5.5f,6.5f,5.5f,4,5);
        build(14,"1970 - Why Does Love Got to Be So Sad (proxy)","Strat bridge",2,3,8.8f,8,4.8f,7,6.8f,5,3);
        build(15,"1974 - I Shot the Sheriff (proxy)","Strat middle",6,3,2.9f,7,5,5,6,4,12);
        build(16,"1977 - Cocaine (proxy)","Strat bridge / middle",6,3,5.6f,7.5f,5,6.5f,6,4,7);
        build(17,"1977 - Wonderful Tonight (proxy)","Strat neck",6,3,2.7f,7.5f,5.5f,6,5.8f,4,18);
        auto era=[&](int i,int base,const char* title,int amp,int cab){
            a[i]=a[base];a[i].name=title;auto& l=a[i].settings.lanes[0];
            l.circuit[bbMode]=l.circuit[sss002Mode]=0;l.circuit[eraAmp]=float(amp);
            if(cab>=7)l.cabExtra[eraCabA]=float(cab-6);else l.tone[cabModel]=float(cab);
            l.circuit[eraNormalVolume]=l.tone[drive];return &l;
        };
        era(18,0,"1964 - Smokestack Lightning (AC30)",vintage::AC30,10);
        era(19,1,"1964 - I Ain't Got You (AC30)",vintage::AC30,10);
        era(20,6,"1967 - Sunshine of Your Love (JTM45/100)",vintage::Jtm100,7);
        era(21,7,"1967 - Tales of Brave Ulysses (Clyde McCoy)",vintage::Jtm100,7)->board[wahCircuit]=1;
        era(22,8,"1968 - White Room (V846 wah)",vintage::SuperLead,4)->board[wahCircuit]=2;
        auto* badge=era(23,10,"1969 - Badge (live-style Leslie)",vintage::Jtm100,7);badge->circuit[rotaryCircuit]=2;badge->circuit[rotaryDirect]=25;
        era(24,11,"1969 - Presence of the Lord (Dual Showman)",vintage::DualShowman,11)->board[wahCircuit]=2;
        era(25,12,"1970 - Layla (Champ 5F1)",vintage::TweedChamp,8);
        era(26,13,"1970 - Bell Bottom Blues (Blackface Champ)",vintage::SilverChamp,12);
        era(27,15,"1974 - I Shot the Sheriff (HD-130 era tone)",vintage::MusicMan,9);
        era(28,16,"1977 - Cocaine (HD-130)",vintage::MusicMan,9);
        era(29,17,"1977 - Wonderful Tonight (HD-130)",vintage::MusicMan,9);
        auto* rm=era(30,3,"1966 - Beano era (optional Rangemaster)",vintage::Jtm100,7);rm->board[boostCircuit]=1;rm->board[boostOn]=1;rm->board[boardMask]=1<<8;rm->board[boostLevel]=5;
        auto* ff=era(31,9,"1968 - Cream era (germanium fuzz experiment)",vintage::SuperLead,4);ff->board[fuzzCircuit]=1;ff->board[geOn]=1;ff->board[boardMask]=1<<4;ff->board[geFuzz]=6.5f;
        era(32,9,"1968 - Crossroads Live (Super Lead EL34)",vintage::SuperLead,4);
        auto* tb=era(33,9,"1968 - Cream era (Tone Bender experiment)",vintage::Jtm100,7);tb->board[fuzzCircuit]=2;tb->board[geOn]=1;tb->board[boardMask]=1<<4;tb->board[geFuzz]=5.5f;
        auto* cb=era(34,16,"1977-79 - Solo era (Vintage Cry Baby)",vintage::MusicMan,9);cb->board[wahCircuit]=3;cb->board[boardMask]=1<<2;cb->board[wahOn]=1;
        return a;
    }();return bank;
}
// Append-only v0.18.1 revisions. Existing program slots remain immutable.
inline int previousFactoryCount(){return srvProgramCount()+claptonCount;}
enum RevisionKind { ModernBoard, PhysicalRotary, LevelMatched, ChampSong };
struct PresetRevision {int source, reference;RevisionKind kind;const char* name;float trimDb;};
inline constexpr std::array<PresetRevision,20> presetRevisions{{
    {26,26,ModernBoard,"Couldn't Stand - Live Stack / Modern",-1.2f},
    {27,27,ModernBoard,"Montreux - Raw Blues / Modern",-1.6f},
    {28,28,ModernBoard,"El Mocambo - Hot Combo / Modern",-1.5f},
    {29,29,ModernBoard,"1990 - Tweed Stack / Modern",-0.7f},
    {30,30,ModernBoard,"Raw Blues Fuzz / Modern",0.0f},
    {31,31,ModernBoard,"Glass Clean - High Headroom / Modern",0.0f},
    {34,34,PhysicalRotary,"Cold Shot - Vibratone Crossover",-0.1f},
    {35,35,PhysicalRotary,"Cold Shot - Dedicated Rotary Driver",-1.1f},
    {42,42,PhysicalRotary,"Late 80s - Major / Steel / Rotary",-0.9f},
    {45,45,PhysicalRotary,"AB763 - Cold Shot Crossover",0.0f},
    {57,57,PhysicalRotary,"Couldn't Stand the Weather / Rotary",-0.2f},
    {58,58,PhysicalRotary,"Cold Shot / Vibratone",-0.7f},
    {59,59,PhysicalRotary,"Tin Pan Alley / Low Rotor",-0.2f},
    {65,65,PhysicalRotary,"Look at Little Sister / Rhythm",-0.3f},
    {98,84,LevelMatched,"1967 - Tales of Brave Ulysses (Clyde McCoy)",11.3f},
    {100,87,LevelMatched,"1969 - Badge (live-style Leslie)",4.4f},
    {101,88,LevelMatched,"1969 - Presence of the Lord (Dual Showman)",23.8f},
    {102,89,LevelMatched,"1970 - Layla (Champ 5F1)",10.9f},
    {103,90,LevelMatched,"1970 - Bell Bottom Blues (Blackface Champ)",24.8f},
    {91,91,ChampSong,"1970 - Why Does Love Got to Be So Sad (Champ 5F1)",10.8f}
}};
// Independently authored listening targets from the research plan. Not recovered track settings.
enum HendrixDevice { HGe=1, HSi=2, HOct=4, HWah=8, HVibe=16, HAmb=32 };
struct HendrixTone {const char* planId;const char* name;const char* pickup;const char* evidence;int era,amp,cab,devices;float gain,volume,bassV,midV,treb,pres,fuzz,wah,vibeHz,vibeIntensity,room,echo,mic,fader;};
inline constexpr std::array<HendrixTone,25> hendrixTones{{
    {"hendrix.purple_haze_rhythm", "Purple Haze - rhythm", "Strat bridge", "P", 0, 1, 3, HGe, 7.4f, 8.4f, 4.5f, 7.1f, 6.0f, 5.3f, 7.0f, 50.0f, 1.5f, 0.0f, 5.0f, 0.0f, 36.0f, -7.0f},
    {"hendrix.purple_haze_lead", "Purple Haze - octave lead", "Strat neck; higher frets for octave", "D: Octavia only; remainder proposed", 0, 1, 3, HGe|HOct, 7.3f, 8.6f, 4.2f, 7.5f, 6.2f, 5.4f, 7.1f, 50.0f, 1.5f, 0.0f, 7.0f, 0.0f, 28.0f, -7.0f},
    {"hendrix.fire_rhythm", "Fire - rhythm", "Strat bridge", "P", 0, 1, 3, HGe, 7.5f, 8.3f, 4.0f, 6.8f, 6.6f, 5.4f, 5.8f, 50.0f, 1.5f, 0.0f, 4.0f, 0.0f, 38.0f, -7.0f},
    {"hendrix.fire_lead", "Fire - lead", "Strat neck", "D: Octavia association only", 0, 1, 3, HGe|HOct, 7.8f, 8.6f, 4.3f, 7.3f, 6.4f, 5.0f, 6.5f, 50.0f, 1.5f, 0.0f, 6.0f, 0.0f, 32.0f, -7.0f},
    {"hendrix.foxey_lady", "Foxey Lady", "Strat bridge; roll tone slightly", "P", 0, 1, 3, HGe, 8.1f, 8.6f, 5.1f, 7.8f, 5.9f, 4.8f, 8.3f, 50.0f, 1.5f, 0.0f, 5.0f, 0.0f, 42.0f, -7.0f},
    {"hendrix.hey_joe", "Hey Joe - clean/lead", "Strat neck / middle", "P; fuzz optional", 0, 1, 3, 0, 5.6f, 8.4f, 4.8f, 6.0f, 6.0f, 4.9f, 0.0f, 50.0f, 1.5f, 0.0f, 7.0f, 0.0f, 42.0f, -8.0f},
    {"hendrix.red_house", "Red House", "Strat neck", "E", 0, 1, 3, 0, 6.5f, 8.8f, 5.2f, 7.0f, 5.5f, 4.2f, 0.0f, 50.0f, 1.5f, 0.0f, 10.0f, 0.0f, 44.0f, -11.0f},
    {"hendrix.manic_depression", "Manic Depression", "Strat bridge", "P", 0, 1, 3, HGe, 7.2f, 8.5f, 4.5f, 7.1f, 6.4f, 5.3f, 6.5f, 50.0f, 1.5f, 0.0f, 5.0f, 0.0f, 34.0f, -7.0f},
    {"hendrix.wind_cries_mary", "The Wind Cries Mary", "Strat neck / middle", "E", 0, 1, 3, 0, 4.2f, 8.5f, 5.5f, 5.8f, 6.1f, 4.5f, 0.0f, 50.0f, 1.5f, 0.0f, 8.0f, 0.0f, 43.0f, -6.0f},
    {"hendrix.killing_floor_monterey", "Killing Floor (Monterey live)", "Strat bridge", "P; exact head revision uncertain", 1, 2, 3, 0, 8.0f, 8.5f, 4.4f, 7.0f, 6.3f, 5.5f, 0.0f, 50.0f, 1.5f, 0.0f, 4.0f, 0.0f, 32.0f, -13.0f},
    {"hendrix.wild_thing_monterey", "Wild Thing (Monterey live)", "Strat bridge", "P", 1, 2, 3, HGe, 8.3f, 8.7f, 5.0f, 7.4f, 6.0f, 5.0f, 8.7f, 50.0f, 1.5f, 0.0f, 5.0f, 0.0f, 40.0f, -8.0f},
    {"hendrix.little_wing", "Little Wing - clean", "Strat neck / middle", "E; no 1969 Uni-Vibe", 2, 1, 3, HAmb, 3.8f, 9.0f, 5.4f, 5.6f, 6.2f, 4.5f, 0.0f, 50.0f, 1.5f, 0.0f, 23.0f, 7.0f, 45.0f, -4.0f},
    {"hendrix.spanish_castle_magic", "Spanish Castle Magic", "Strat bridge", "P", 2, 2, 3, HGe, 8.0f, 8.6f, 4.6f, 7.4f, 6.4f, 5.1f, 7.3f, 50.0f, 1.5f, 0.0f, 6.0f, 0.0f, 34.0f, -7.0f},
    {"hendrix.castles_made_of_sand", "Castles Made of Sand - clean", "Strat neck / middle", "E", 2, 1, 3, HAmb, 4.4f, 8.9f, 5.1f, 6.1f, 6.2f, 4.1f, 0.0f, 50.0f, 1.5f, 0.0f, 17.0f, 6.0f, 41.0f, -4.0f},
    {"hendrix.bold_as_love", "Bold as Love - lead", "Strat neck / bridge", "E", 2, 2, 3, HGe|HAmb, 7.2f, 8.6f, 4.6f, 7.6f, 6.3f, 4.7f, 6.9f, 50.0f, 1.5f, 0.0f, 19.0f, 8.0f, 36.0f, -7.0f},
    {"hendrix.if_6_was_9", "If 6 Was 9", "Strat bridge", "P/E", 2, 2, 3, HGe, 7.5f, 8.6f, 4.3f, 6.8f, 6.9f, 5.3f, 7.6f, 50.0f, 1.5f, 0.0f, 9.0f, 0.0f, 29.0f, -7.0f},
    {"hendrix.voodoo_chile", "Voodoo Chile (long jam)", "Strat neck", "D: Showman recollection; cabinet proposed", 3, 4, 4, HAmb, 6.8f, 9.1f, 5.8f, 6.4f, 5.8f, 4.5f, 0.0f, 50.0f, 1.5f, 0.0f, 20.0f, 5.0f, 40.0f, -10.0f},
    {"hendrix.voodoo_child_slight_return", "Voodoo Child (Slight Return)", "Strat bridge; manual wah", "P/E", 3, 3, 1, HWah|HGe, 8.3f, 8.9f, 4.6f, 7.5f, 6.5f, 5.2f, 8.0f, 45.0f, 1.5f, 0.0f, 8.0f, 0.0f, 35.0f, -8.0f},
    {"hendrix.all_along_watchtower", "All Along the Watchtower - electric lead", "Strat bridge / neck", "E", 3, 2, 3, HGe|HAmb, 7.4f, 8.9f, 4.4f, 7.0f, 6.5f, 4.6f, 6.0f, 50.0f, 1.5f, 0.0f, 16.0f, 14.0f, 34.0f, -7.0f},
    {"hendrix.come_on", "Come On (Part One)", "Strat bridge", "P", 3, 3, 1, HGe, 8.4f, 8.9f, 4.4f, 7.4f, 6.2f, 5.3f, 7.7f, 50.0f, 1.5f, 0.0f, 7.0f, 0.0f, 31.0f, -7.0f},
    {"hendrix.rainy_day", "Rainy Day, Dream Away", "Strat neck; manual wah", "E", 3, 0, 5, HWah, 4.5f, 8.8f, 5.7f, 6.0f, 6.2f, 4.0f, 0.0f, 45.0f, 1.5f, 0.0f, 15.0f, 0.0f, 43.0f, -4.0f},
    {"hendrix.star_spangled_banner", "The Star-Spangled Banner (Woodstock live)", "Strat bridge; manual wah", "D: venue amp; effect states and cab uncertain", 4, 3, 1, HWah|HSi|HVibe, 8.7f, 8.6f, 4.4f, 8.0f, 6.2f, 5.1f, 8.9f, 58.0f, 2.4f, 58.0f, 8.0f, 0.0f, 34.0f, -8.0f},
    {"hendrix.machine_gun", "Machine Gun", "Strat neck / bridge; manual wah", "D: live era and vibe association; exact settings proposed", 5, 3, 1, HWah|HSi|HVibe, 8.5f, 8.8f, 5.2f, 7.7f, 5.8f, 4.6f, 8.0f, 43.0f, 1.65f, 76.0f, 12.0f, 0.0f, 40.0f, -8.0f},
    {"hendrix.who_knows", "Who Knows", "Strat neck / bridge", "P", 5, 3, 1, HSi, 7.9f, 8.7f, 5.4f, 7.0f, 5.9f, 4.7f, 6.4f, 50.0f, 1.5f, 0.0f, 7.0f, 0.0f, 42.0f, -7.0f},
    {"hendrix.message_to_love", "Message to Love", "Strat bridge; manual wah", "P", 5, 3, 1, HWah|HSi|HVibe, 8.2f, 8.8f, 4.7f, 7.5f, 6.3f, 5.0f, 7.1f, 49.0f, 2.15f, 65.0f, 8.0f, 0.0f, 36.0f, -8.0f},
}};
inline int v0212ProgramCount(){return previousFactoryCount()+int(presetRevisions.size());}
inline int hendrixCount(){return int(hendrixTones.size());}
inline int hendrixIndex(int i){const int k=i-v0212ProgramCount();return k>=0&&k<hendrixCount()?k:-1;}
inline const char* hendrixEraName(int i){
    constexpr const char* eraNames[]{"Are You Experienced","Monterey 1967","Axis: Bold as Love","Electric Ladyland","Woodstock 1969","Band of Gypsys"};
    return eraNames[hendrixTones[size_t(std::clamp(i,0,hendrixCount()-1))].era];
}
inline const char* hendrixNote(int i){
    // The catalogue records the underlying evidence separately; UI text is
    // explicit that amp/cab/pedal values are not verified recordings.
    const auto& h=hendrixTones[size_t(std::clamp(i,0,hendrixCount()-1))];
    return h.amp==0?"Existing AB763 Twin circuit and period cabinet proxy; manual wah starting position. Exact track gear and settings unverified.":
        (h.devices&HOct)?"Transformer Octavia association; amplifier, cabinet, gain and effects are tone estimates, not track measurements.":
        (h.devices&HVibe)?"Period silicon fuzz, manual wah and optical vibe estimates. Exact event settings and effect states not established.":
        (h.devices&HWah)?"Manual wah starting position; move the treadle for performance. Exact track gear and settings unverified.":
        "Era-informed amp, guitar and cabinet/effect settings; not a measured recording match.";
}
inline RigSettings hendrixSettings(int i){
    const auto& h=hendrixTones[size_t(std::clamp(i,0,hendrixCount()-1))];
    auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-3;r.main[frontOn]=0;
    r.performance[monoDI]=1;
    auto& l=r.lanes[0];l=makeLane(h.amp==0?6:4,4,h.gain,h.fader,0);
    auto& v=l.tone;
    v[input]=v[output]=0;v[master]=h.volume;v[bass]=h.bassV;v[mid]=h.midV;v[treble]=h.treb;v[presence]=h.pres;
    v[gate]=v[compression]=v[pedal]=v[octave]=v[boost]=v[wahMode]=v[blend]=0;
    v[rotary]=v[tremolo]=0;v[micPosition]=h.mic;v[cabLowCut]=75;v[cabHighCut]=6800;
    v[microphone]=(h.devices&HAmb)?1:0;
    v[reverbType]=h.room>0?2:0;v[reverb]=h.room;v[reverbDecay]=(h.devices&HAmb)?48:25;
    v[delay]=h.echo;v[delayTime]=230;v[feedback]=18;
    l.circuit[eraAmp]=0;l.circuit[hendrixAmp]=float(h.amp);
    l.circuit[eraChannel]=h.gain>6?2:0;l.circuit[eraNormalVolume]=std::max(0.f,h.gain-1.7f);
    l.circuit[eraBright]=1;
    if(h.amp==0){l.circuit[ampCircuit]=1;l.circuit[ampChannel]=1;l.circuit[ampBright]=0;}
    l.cabExtra[hendrixCabA]=float(h.cab);l.cabExtra[firstDistance]=(h.devices&HAmb)?11.f:4.5f;
    l.board=boardDefaults();auto& b=l.board;b[modularBoard]=b[boardLayout]=1;b[boardMask]=0;
    // Suppress the existing Twin circuit startup bias transient when the DI
    // is silent; this is a preset-local, editable pre-cabinet threshold.
    if(h.amp==0)b[idleGateDb]=-82;
    if(h.devices&HGe){b[boardMask]+=1<<4;b[geOn]=1;b[fuzzCircuit]=1;b[geFuzz]=h.fuzz;b[geLevel]=-5;}
    if(h.devices&HSi){b[boardMask]+=1<<5;b[siOn]=1;b[siCircuit]=1;b[siFuzz]=h.fuzz;b[siLevel]=-5;}
    if(h.devices&HOct){b[boardMask]+=1<<3;b[octOn]=1;b[octCircuit]=1;b[octAmount]=85;b[octLevel]=-3;}
    if(h.devices&HWah){b[boardMask]+=1<<2;b[wahOn]=1;b[wahCircuit]=2;b[wahPos]=h.wah;b[wahWet]=100;}
    if(h.devices&HVibe){b[vibeOn]=1;b[vibeRate]=h.vibeHz;b[vibeDepth]=h.vibeIntensity;b[vibeMode]=0;}
    // Wah -> fuzz -> Octavia -> Uni-Vibe (fixed last preamp position). Exact
    // historical ordering varies; this is a playable, editable choice.
    b[boardSequence]=float(encodePedalOrder(PedalOrder{{0,2,3,1,4,5,6,7}}));
    l.fx[rotaryOn]=l.fx[tremOn]=0;l.fx[delayOn]=h.echo>0;l.fx[reverbOn]=h.room>0;
    l.fx[spaceType]=(h.devices&HAmb)?3:4;l.fx[preDelay]=12;l.fx[spaceSize]=44;l.fx[spaceDamp]=54;
    return r;
}
inline int programCount(){return v0212ProgramCount()+hendrixCount();}
inline const PresetRevision* presetRevision(int i){
    return i>=previousFactoryCount()&&i<v0212ProgramCount()?&presetRevisions[size_t(i-previousFactoryCount())]:nullptr;
}
inline int programSource(int i){const auto* r=presetRevision(i);return r?r->source:i;}
inline int programReference(int i){const auto* r=presetRevision(i);return r?r->reference:i;}
inline int primaryProgram(int i){
    // Archive selection and automation still address i; only the browser uses this map.
    if(i>=0&&i<26)i+=49;
    constexpr std::array<std::pair<int,int>,13> claptonPairs{{
        {77,95},{78,96},{83,97},{84,98},{85,99},{86,109},{87,100},
        {88,101},{89,102},{90,103},{92,104},{93,105},{94,106}
    }};
    for(auto p:claptonPairs)if(p.first==i){i=p.second;break;}
    for(size_t j=0;j<presetRevisions.size();++j)
        if(presetRevisions[j].source==i)return previousFactoryCount()+int(j);
    return i;
}
inline bool archivedProgram(int i){return primaryProgram(i)!=i;}
inline bool experimentalProgram(int i){i=programSource(i);return i==107||i==108||i==110||i==111;}
inline const char* programName(int i){i=std::clamp(i,0,programCount()-1);if(const auto* r=presetRevision(i))return r->name;if(hendrixIndex(i)>=0)return hendrixTones[size_t(hendrixIndex(i))].name;if(i>=srvProgramCount())return claptonRigs()[size_t(i-srvProgramCount())].name;if(i>=historicalProgramCount())return calibratedRigs()[size_t(i-historicalProgramCount())].name;if(i>=previousProgramCount())return researchedRigs()[size_t(i-previousProgramCount())].name;return i<int(presets().size())?presets()[size_t(i)].name:i<legacyProgramCount()?rigs()[size_t(i)-presets().size()].name:circuitRigs()[size_t(i-legacyProgramCount())].name;}
inline const char* programPickup(int i){i=programSource(std::clamp(i,0,programCount()-1));if(hendrixIndex(i)>=0)return hendrixTones[size_t(hendrixIndex(i))].pickup;if(i>=srvProgramCount())return claptonRigs()[size_t(i-srvProgramCount())].pickup;if(i>=historicalProgramCount())return calibratedRigs()[size_t(i-historicalProgramCount())].pickup;if(i>=previousProgramCount())return researchedRigs()[size_t(i-previousProgramCount())].pickup;return i<int(presets().size())?presets()[size_t(i)].pickup:i<legacyProgramCount()?rigs()[size_t(i)-presets().size()].pickup:circuitRigs()[size_t(i-legacyProgramCount())].pickup;}
inline RigSettings originalProgramSettings(int i){
    if(hendrixIndex(i)>=0)return hendrixSettings(hendrixIndex(i));
    i=std::clamp(i,0,previousFactoryCount()-1);
    if(i>=srvProgramCount())return claptonRigs()[size_t(i-srvProgramCount())].settings;
    if(i>=historicalProgramCount())return calibratedRigs()[size_t(i-historicalProgramCount())].settings;
    if(i>=previousProgramCount())return researchedRigs()[size_t(i-previousProgramCount())].settings;
    if(i>=legacyProgramCount())return circuitRigs()[size_t(i-legacyProgramCount())].settings;
    if(i>=int(presets().size()))return rigs()[size_t(i)-presets().size()].settings;
    auto p=rigDefaults();p.main[rigMode]=0;p.lanes[0].tone=presets()[size_t(i)].values;return p;
}
inline void applyRevisionTrim(RigSettings& r,float db){
    // Output trim only: never manipulate guitar input, amplifier drive or EQ.
    // Use the lane output for multi-lane auto-headroom rigs so their relative
    // mixer fader positions and protection settings are retained.
    if(r.performance[autoHeadroom]>.5f){
        float allowed=db;
        for(const auto& l:r.lanes)if(l.mix[enabled]>.5f)
            allowed=db>=0?std::min(allowed,specs[output].max-l.tone[output]):std::max(allowed,specs[output].min-l.tone[output]);
        for(auto& l:r.lanes)if(l.mix[enabled]>.5f)l.tone[output]+=allowed;
        db-=allowed;
    }
    const float next=std::clamp(r.main[mainLevel]+db,mainSpecs[mainLevel].min,mainSpecs[mainLevel].max);
    db-=next-r.main[mainLevel];r.main[mainLevel]=next;
    if(std::abs(db)>.001f){
        for(auto& l:r.lanes)if(l.mix[enabled]>.5f)
            l.mix[level]=std::clamp(l.mix[level]+db,mixSpecs[level].min,mixSpecs[level].max);
    }
}
inline RigSettings revisedProgramSettings(const PresetRevision& revision){
    auto r=originalProgramSettings(revision.source);
    if(revision.kind==ModernBoard){
        r.main[rigMode]=1;r.main[mainLevel]=0;
        // Keep stereo behavior, original gain/EQ and clean blend. Move the
        // devices into the independent chain; only AB763-family amp models
        // are switched to the established circuit solver.
        auto& l=r.lanes[0];l.mix[enabled]=1;l.mix[level]=0;
        migratePedalsToBoard(l);
        if(l.tone[boost]>0){l.board[boostOn]=1;l.board[boostLevel]=l.tone[boost];}
        if(l.tone[ampModel]==0||l.tone[ampModel]==1){
            l.circuit[ampCircuit]=1;l.circuit[ampChannel]=1;
        }
    }else if(revision.kind==PhysicalRotary){
        for(auto& l:r.lanes)if(l.mix[enabled]>.5f&&l.fx[rotaryOn]>.5f&&l.mix[rotaryRoute]>0&&l.tone[rotary]>0){
            l.circuit[rotaryCircuit]=1;
            l.circuit[rotaryDirect]=l.mix[rotaryRoute]==3?0:25;
        }
    }else if(revision.kind==ChampSong){
        auto& l=r.lanes[0];l.circuit[eraAmp]=vintage::TweedChamp;l.circuit[bbMode]=l.circuit[sss002Mode]=0;
        l.cabExtra[eraCabA]=2; // native cabinet #8, American 1x8 Tweed
    }
    applyRevisionTrim(r,revision.trimDb);return r;
}
inline RigSettings programSettings(int i){
    const auto* revision=presetRevision(i);
    auto r=revision?revisedProgramSettings(*revision):originalProgramSettings(i);
    if(r.main[frontOn]<.5f&&boardValue(r.frontBoard,modularBoard)<.5f){
        r.frontBoard=boardDefaults();r.frontBoard[modularBoard]=1;r.frontBoard[boardLayout]=1;r.frontBoard[boardMask]=0;
    }
    return r;
}
// Factory presets install only the devices used by their existing tone.
// Explicit masks keep powered-off devices installed on subsequent edits.
inline void materializeBoard(BoardValues& b,int include=-1){
    if(customBoard(b))return;
    int mask=displayedPedalMask(b);if(include>=0&&include<laneDeviceCount)mask|=1<<include;
    b[boardSequence]=float(encodePedalOrder(pedalOrder(b)));
    setInstalledMask(b,mask);b[boardLayout]=1;
}
inline RigSettings originalConsoleProgramSettings(int i){
    auto r=programSettings(i);
    if(boardValue(r.frontBoard,modularBoard)>.5f)materializeBoard(r.frontBoard);
    for(auto& l:r.lanes){
        if(boardValue(l.board,modularBoard)>.5f)materializeBoard(l.board);
        l.fx[fxMask]=float(activeEffectMask(l.fx,l.tone));
    }
    return r;
}
// Factory-only migrations verified bit for bit at four sample rates, five
// input stimuli and two host block sizes, both in context and isolated.
// Never remap saved/automated user sessions or archived raw slots.
inline RigSettings consoleProgramSettings(int i){
    auto r=originalConsoleProgramSettings(i);
    if(i==75||i==76){
        auto& l=r.lanes[0];
        const float idle=l.board[idleGateDb];
        migratePedalsToBoard(l);l.board[idleGateDb]=idle;
        if(l.tone[boost]>0){
            l.board[boostLevel]=std::clamp((l.board[boostOn]>.5f?l.board[boostLevel]:0.f)+l.tone[boost],0.f,18.f);
            l.board[boostOn]=1;
        }
        materializeBoard(l.board);
    }
    return r;
}
}
