#pragma once
#include "EditorLayout.h"
#include "../DSP/Parameters.h"
#include <algorithm>
#include <array>

namespace srvAmp {
using srvUi::Rect;
// IDs 0-7 match the persistent ampModel parameter; the final two are UI-only.
enum Model { Super, Vibro, Tweed, Boutique, Major, SteelClean, Twin, Club, Nam, Sss002, Bluesbreaker, Jtm100, TweedChamp, MusicMan, AC30, DualShowman, SuperLead, SilverChamp, HendrixKT66, BlackFlagEL34, HendrixLead, Showman, Filmosound385, Silvertone1484, ModelCount };
enum Asset { SuperImage, VibroImage, TweedImage, DumboImage, MajorImage, TwinImage, ClubImage, GenericImage, AC30Image, ShowmanImage, MusicManImage, FilmoImage, SilvertoneImage, AssetCount };
enum KnobStyle { BlackKnob=1, Chickenhead, GoldKnob, SilverKnob };
enum PlateStyle { BlackPlate, TweedPlate, BrassPlate, SilverPlate };
struct PhotoSpec {
    Asset asset;
    Rect top, middle, lower;
    int insetLeft,insetRight;
    PlateStyle plate;
    KnobStyle knob;
};
inline constexpr PhotoSpec blackface(Asset asset){
    return {asset,{0,68,1344,148},{0,216,1344,106},{0,191,1344,23},48,48,BlackPlate,BlackKnob};
}
inline constexpr PhotoSpec dumbo(){
    return {DumboImage,{62,125,1220,105},{62,394,1220,123},{62,517,1220,30},54,54,SilverPlate,SilverKnob};
}
// Original photo coordinates are retained for overview-panel cropping only.
// Full amplifier artwork uses a single normalized enclosure raster.
inline constexpr std::array<PhotoSpec,ModelCount> photos{{
    blackface(SuperImage),
    blackface(VibroImage),
    {TweedImage,{0,65,1344,151},{0,216,1344,107},{0,192,1344,22},46,46,TweedPlate,Chickenhead},
    dumbo(),
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    dumbo(),
    blackface(TwinImage),
    {ClubImage,{0,70,1344,146},{0,407,1344,195},{0,594,1344,24},60,60,BrassPlate,GoldKnob},
    {GenericImage,{24,130,1299,130},{24,260,1299,185},{24,445,1299,49},67,67,SilverPlate,SilverKnob},
    dumbo(),
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    {TweedImage,{0,65,1344,151},{0,216,1344,107},{0,192,1344,22},46,46,TweedPlate,Chickenhead},
    {MusicManImage,{116,132,1113,145},{116,277,1113,93},{116,246,1113,30},42,42,BlackPlate,BlackKnob},
    {AC30Image,{161,120,1022,98},{161,221,1022,101},{161,322,1022,60},166,166,BrassPlate,Chickenhead},
    {ShowmanImage,{116,202,1113,82},{116,284,1113,97},{116,248,1113,30},37,37,BlackPlate,BlackKnob},
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    blackface(TwinImage),
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    {MajorImage,{0,72,1344,144},{0,407,1344,171},{0,578,1344,47},54,54,BrassPlate,GoldKnob},
    {ShowmanImage,{116,202,1113,82},{116,284,1113,97},{116,248,1113,30},37,37,BlackPlate,BlackKnob},
    {FilmoImage,{82,60,1180,395},{298,455,839,205},{82,660,1180,50},30,30,BlackPlate,BlackKnob},
    {SilvertoneImage,{145,177,1050,118},{212,295,918,254},{145,549,1050,58},30,30,SilverPlate,SilverKnob}
}};
inline constexpr int uiModel(int nativeModel,bool nam,bool sss,bool bb=false,int vintage=0) {
    return nam?Nam:vintage>0&&vintage<=13?Bluesbreaker+vintage:nativeModel==Club&&bb?Bluesbreaker:nativeModel==SteelClean&&sss?Sss002:nativeModel>=0&&nativeModel<=Club?nativeModel:Nam;
}
inline constexpr const PhotoSpec& photo(int model) {
    return photos[std::clamp(model,0,int(ModelCount)-1)];
}
inline constexpr bool blackfaceModel(int model){return model==Super||model==Vibro||model==Twin;}
inline constexpr bool british100(int model){return model==Jtm100||model==SuperLead||model==HendrixKT66||model==BlackFlagEL34||model==HendrixLead;}
inline constexpr bool showman(int model){return model==DualShowman||model==Showman;}
inline constexpr bool hasMaster(int model){return model==Boutique||model==SteelClean||model==Sss002;}
inline constexpr bool faceKnob(int model,srv::Param p){
    if(model==Nam)return false;
    if(model==TweedChamp||model==Filmosound385)return p==srv::drive;
    if(model==Vibro)return p==srv::drive||p==srv::treble||p==srv::bass; // AB763 1x15 has no physical middle pot.
    if(model==Silvertone1484)return p==srv::drive||p==srv::treble||p==srv::bass;
    if(model==SilverChamp)return p==srv::drive||p==srv::treble||p==srv::bass;
    if(model==AC30)return p==srv::drive||p==srv::treble||p==srv::bass||p==srv::presence;
    if(showman(model))return p==srv::drive||p==srv::treble||p==srv::mid||p==srv::bass;
    if(model==MusicMan)return p==srv::drive||p==srv::treble||p==srv::mid||p==srv::bass||p==srv::master;
    if(p==srv::drive||p==srv::treble||p==srv::mid||p==srv::bass)return true;
    if(p==srv::presence)return !blackfaceModel(model);
    if(p==srv::master)return hasMaster(model);
    return false;
}
inline constexpr bool isAmpParam(srv::Param p){
    return p==srv::drive||p==srv::master||p==srv::bass||p==srv::mid||p==srv::treble||p==srv::presence||p==srv::sag||p==srv::bias||p==srv::blend;
}
inline constexpr bool showToneParam(int model,srv::Param p){
    if(model==Filmosound385)return p==srv::drive||p==srv::master||p==srv::sag||p==srv::bias;
    if(model==Silvertone1484)return p==srv::drive||p==srv::bass||p==srv::treble||p==srv::master||p==srv::sag||p==srv::bias;
    if(model>Bluesbreaker){
        if(p==srv::blend)return false;
        if(model==TweedChamp&&(p==srv::bass||p==srv::mid||p==srv::treble||p==srv::presence))return false;
        if((model==SilverChamp||model==AC30)&&p==srv::mid)return false;
        if((model==SilverChamp||model==MusicMan||showman(model))&&p==srv::presence)return false;
    }
    return model!=Nam&&isAmpParam(p)&&!((model==Sss002||model==Bluesbreaker)&&p==srv::blend);
}
inline constexpr std::array<srv::Param,9> toneOrder{{srv::drive,srv::treble,srv::mid,srv::bass,srv::presence,srv::master,srv::sag,srv::bias,srv::blend}};
inline constexpr const char* title(int model) {
    constexpr const char* names[]{"Blackface Super","Blackface 15","Tweed 4x10","Boutique Overdrive","British Major",
                                  "Steel String Clean","Blackface Twin","British Club Clean","NAM Capture","Steel String Singer #002","Bluesbreaker 1962 (KT66)","JTM45/100 KT66","Champ 5F1","HD-130 Reverb","AC30 Top Boost","Dual Showman Reverb","Super Lead 100 EL34","Blackface / Silverface Champ","JTM45/100 KT66 (early revision)","JTM100 Black Flag EL34 (1967)","Super Lead 100 EL34 (1969-70)","Blackface Showman (non-reverb)","Filmosound 385 (6V6)","Silvertone 1484 Twin Twelve"};
    return names[std::clamp(model,0,int(ModelCount)-1)];
}
struct Geometry {
    Rect outer,top,middle,bottom,plate,name,power,knobs,switches;
    bool inlineValue=false;
};
// Filmosound cap size: a 29px rotary area plus value readout.
// On shallow faces a numeric field moves to the right of the dial;
// on taller ones it is below the dial. Only horizontal spacing changes.
inline constexpr int knobSliderW=46,knobSliderH=41,knobLabelH=11,knobValueH=12;
inline constexpr int dialAreaH=29,compactPitch=52,inlinePitch=64,switchPitch=62;
inline constexpr int knobCellH=knobSliderH+knobLabelH+2;
enum ShellAsset { Sh_ac30,Sh_black_champ,Sh_bluesbreaker,Sh_boutique,Sh_champ,Sh_club,Sh_hd130,Sh_major,Sh_nam,Sh_plexi,Sh_showman_reverb,Sh_singer,Sh_super,Sh_tweed,Sh_twin,Sh_filmo,Sh_silver,ShellAssetCount };
struct ShellProfile {
    ShellAsset asset;
    int width,sourceW,sourceH;
    Rect face; // conservative measured pixel rectangle INSIDE the blank photographed panel
};
inline constexpr std::array<ShellProfile,ModelCount> shells{{
    {Sh_super,650,1147,378,{97,121,950,83}},
    {Sh_super,625,1147,378,{97,121,950,83}},
    {Sh_tweed,580,1044,416,{85,118,874,95}},
    {Sh_boutique,650,1084,440,{59,270,969,90}},
    {Sh_major,745,1089,544,{58,384,970,81}},
    {Sh_singer,620,1116,529,{58,334,1003,114}},
    {Sh_twin,690,1159,430,{85,115,980,87}},
    {Sh_club,570,865,311,{54,196,752,60}},
    {Sh_nam,565,1114,379,{64,100,989,95}},
    {Sh_singer,710,1116,529,{58,334,1003,114}},
    {Sh_bluesbreaker,715,986,418,{54,276,878,79}},
    {Sh_plexi,730,971,414,{48,273,870,75}},
    {Sh_champ,430,641,332,{52,104,535,82}},
    {Sh_hd130,690,1163,480,{85,118,993,87}},
    {Sh_ac30,700,1110,427,{156,127,792,74}},
    {Sh_showman_reverb,755,1276,463,{80,125,1120,72}},
    {Sh_plexi,740,971,414,{48,273,870,75}},
    {Sh_black_champ,480,689,357,{53,98,577,92}},
    {Sh_plexi,720,971,414,{48,273,870,75}},
    {Sh_plexi,730,971,414,{48,273,870,75}},
    {Sh_plexi,740,971,414,{48,273,870,75}},
    {Sh_twin,640,1159,430,{85,115,980,87}},
    {Sh_filmo,560,1718,916,{368,645,980,161}},
    {Sh_silver,720,1540,519,{78,167,1384,165}},
}};
inline constexpr ShellProfile shell(int model){return shells[std::clamp(model,0,int(ModelCount)-1)];}
inline constexpr int faceKnobCount(int model){
    if(model==Nam)return 4;
    if(model==Bluesbreaker)return 8;
    if(model==Filmosound385)return 2;
    if(model==Silvertone1484)return 9;
    int n=0;
    for(auto p:toneOrder)if(showToneParam(model,p)&&faceKnob(model,p))++n;
    return n+(british100(model)||model==AC30?1:0);
}
inline constexpr int faceSwitchCount(int model){
    if(blackfaceModel(model)||british100(model))return 3;
    if(model==Sss002)return 6;
    if(model==Bluesbreaker)return 1;
    if(model==AC30||showman(model)||model==MusicMan||model==Silvertone1484)return 2;
    return model>Bluesbreaker&&model!=Filmosound385?1:0;
}
// Map the safe pixel rectangle inward (ceil left/top, floor right/bottom).
inline constexpr Rect registeredFace(Rect o,ShellProfile p){
    const int l=(p.face.x*o.w+p.sourceW-1)/p.sourceW;
    const int t=(p.face.y*o.h+p.sourceH-1)/p.sourceH;
    const int r=p.face.right()*o.w/p.sourceW;
    const int b=p.face.bottom()*o.h/p.sourceH;
    return {o.x+l,o.y+t,r-l,b-t};
}
inline constexpr bool inlineValueFor(Rect plate){return plate.h<56;}
inline constexpr int bankColumns(int count,Rect plate){return plate.h>=56?(count+1)/2:count;}
inline constexpr int requiredPanelWidth(int n,int s,Rect plate){
    return n*(inlineValueFor(plate)?inlinePitch:compactPitch)+bankColumns(s,plate)*switchPitch+48;
}
inline constexpr Geometry geometry(int availableW,int availableH,int model,int switchCount,int knobCount=-1){
    const auto p=shell(model);
    const int n=knobCount<0?faceKnobCount(model):knobCount;
    const int maxW=std::min(availableW,availableH*p.sourceW/p.sourceH);
    int width=std::min(p.width,maxW);
    // Select the smallest size at/above the preferred family width that
    // fits the actual controls AND the measured art aperture. Never
    // enlarge the faceplate separately or paint past its physical border.
    if(model!=Filmosound385)for(;width<maxW;++width){
        auto r=registeredFace({0,0,width,width*p.sourceH/p.sourceW},p);
        if(r.h>=43&&r.w>=requiredPanelWidth(n,switchCount,r))break;
    }
    const int height=width*p.sourceH/p.sourceW,x=(availableW-width)/2,y=(availableH-height)/2;
    const Rect outer{x,y,width,height};
    const auto plate=registeredFace(outer,p);
    const Rect top{x,y,width,plate.y-y},middle{x,plate.y,width,plate.h},bottom{x,plate.bottom(),width,outer.bottom()-plate.bottom()};
    if(model==Filmosound385){
        // Compact exposed projector chassis. The source image remains
        // unchanged; the reference cap is retained at its original scale.
        const bool in=inlineValueFor(plate);
        const Rect power{plate.x+3,plate.y+(plate.h-36)/2,34,36};
        const int kH=in?41:knobCellH;
        const Rect knobs{power.right()+5,plate.y+(plate.h-kH)/2,plate.right()-power.right()-9,kH};
        return {outer,top,middle,bottom,plate,{plate.x,plate.y,0,0},power,knobs,{plate.right(),plate.y,0,0},in};
    }
    const bool in=inlineValueFor(plate);
    const int cols=bankColumns(switchCount,plate),bankWidth=cols*switchPitch;
    const Rect power{plate.right()-36,plate.y+(plate.h-36)/2,34,36};
    const Rect switches{plate.x+3,plate.y+1,bankWidth,plate.h-2};
    const int kH=in?41:knobCellH;
    const int kX=switches.right()+3;
    const Rect knobs{kX,plate.y+(plate.h-kH)/2,power.x-kX-3,kH};
    // Actual vintage control strips have printed legends next to knobs,
    // not a large duplicate heading. Model name remains in amp selector.
    const Rect name{plate.x,plate.y,0,0};
    return {outer,top,middle,bottom,plate,name,power,knobs,switches,in};
}
inline constexpr Rect switchCell(Rect area,int count,int index){
    if(count<=0)return {};
    const int cols=std::max(1,area.w/switchPitch),rows=(count+cols-1)/cols;
    const int w=area.w/cols,h=area.h/rows;
    return {area.x+(index%cols)*w,area.y+(index/cols)*h,w,h};
}
inline constexpr Rect cell(Rect area,int columns,int index,int maxWidth){
    if(columns<=0)return {};
    const int width=std::min(maxWidth,area.w/columns);
    const int start=area.x+(area.w-width*columns)/2;
    return {start+width*index,area.y,width,area.h};
}
struct KnobGeometry {Rect label,slider;int valueW,valueH;bool inlineValue;};
// Model-aware visual order; parameter IDs and attachments are unchanged.
inline constexpr int visualKnobIndex(int model,int n,int i){
    if(model==Filmosound385&&n==2)return 1-i;
    if(british100(model)&&n==6)return i==5?1:i==0?0:i+1;
    if(model==AC30&&n==5)return i==4?0:i+1;
    if(hasMaster(model)&&n==6)return i==4?5:i==5?4:i;
    return i;
}
inline constexpr KnobGeometry knobGeometry(const Geometry& g,int model,int columns,int index){
    const bool in=g.inlineValue;
    const auto r=cell(g.knobs,columns,visualKnobIndex(model,columns,index),in?inlinePitch:compactPitch);
    const int labelH=knobLabelH;
    const int actualW=std::min(in?60:knobSliderW,r.w-4);
    const int actualH=std::min(in?dialAreaH:knobSliderH,r.h-labelH-1);
    return {{r.x+1,r.y,r.w-2,labelH},
            {r.x+(r.w-actualW)/2,r.y+labelH+1,actualW,actualH},
            in?29:44,in?16:knobValueH,in};
}
}
