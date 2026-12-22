#pragma once
#include "EditorLayout.h"
#include <array>
#include <algorithm>

namespace srvCabUi {
using srvUi::Rect;
enum Asset { American410, American115, American212, Rotary110, DynamicMic, RibbonMic, AssetCount, NoPhoto=-1 };
struct PhotoSpec { Asset asset; Rect crop; };
inline constexpr std::array<PhotoSpec,AssetCount> photos{{
    {American410,{215,60,722,746}},
    {American115,{212,110,730,672}},
    {American212,{102,123,947,677}},
    {Rotary110,{311,59,530,762}},
    {DynamicMic,{333,135,478,336}},
    {RibbonMic,{459,63,193,470}}
}};
constexpr Asset cabinetAsset(int model){
    switch(model){case 0:return American410;case 1:return American115;case 3:return American212;case 5:return Rotary110;default:return NoPhoto;}
}
constexpr Asset microphoneAsset(int type){
    return type==0?DynamicMic:type==1?RibbonMic:NoPhoto;
}
// Cabinet B is a stored selection in single-cab mode, never a displayed rig.
constexpr bool enabled(bool dual,int cab){return cab==0||dual;}
constexpr bool nativeEditable(bool dual,int cab,bool fullRig,bool irSelected,int model){
    return enabled(dual,cab)&&!fullRig&&!irSelected&&model!=6;
}
constexpr bool cabinetPreview(bool dual,int cab,bool fullRig,bool irSelected,bool irReady,int model){
    // A missing IR uses the underlying native fallback, but virtual microphone
    // placement remains locked as before. A loaded IR is not a pictured native cab.
    return enabled(dual,cab)&&!fullRig&&!(irSelected&&irReady)&&model>=0&&model!=6&&model<20;
}
constexpr Rect inset(Rect r,int x,int y){return {r.x+x,r.y+y,r.w-2*x,r.h-2*y};}
struct Layout {Rect cabinet,front,distance;};
constexpr Layout layout(int width,int height){
    const int equipment=width*38/100;
    const int front=(width-equipment)*57/100;
    return {inset({0,0,equipment,height},3,3),
            inset({equipment,0,front,height},2,0),
            inset({equipment+front,0,width-equipment-front,height},2,0)};
}
}
