#pragma once
#include <array>
#include <algorithm>
namespace srvUi {
// Logical pixel geometry shared by rack artwork and all rack control layouts.
// The left dark inset is 153 wide before the 3 px internal border.
inline constexpr int rackFaceInset=18, rackFaceVertical=3, rackPlateWidth=153, rackPlateInset=3;
inline constexpr int rackControlWidth=153;
struct Rect {
    int x,y,w,h;
    constexpr int right() const { return x+w; }
    constexpr int bottom() const { return y+h; }
    constexpr bool contains(Rect r) const {
        return r.w>=0 && r.h>=0 && r.x>=x && r.y>=y && r.right()<=right() && r.bottom()<=bottom();
    }
};
constexpr Rect rackPlate(int width,int height) {
    const int available=width-2*rackFaceInset;
    const int plateWidth=available<rackPlateWidth?available:rackPlateWidth;
    return {rackFaceInset+rackPlateInset,rackFaceVertical+rackPlateInset,
            plateWidth-2*rackPlateInset,height-2*(rackFaceVertical+rackPlateInset)};
}
inline constexpr Rect rackTitle{25,8,138,18};
// Exactly the dimensions of the working independent global pedal switch
// in v0.10.0. Every rack uses this same 126x25 component box.
inline constexpr Rect rackPower{30,28,126,25};
// Preserve the complete endcaps (ears AND metal mounting screws).
// The center brushed metal is the only horizontally stretched slice.
inline constexpr int photoRackEnd=58, photoRackClear=70;
constexpr int rackSourceEnd(int imageW){return imageW*8/100;}
constexpr Rect photoRackTitle(int height){return {photoRackClear,8,132,16};}
constexpr Rect photoRackPower(int height){return {photoRackClear+8,26,116,23};}
constexpr Rect photoRackActions(int height){return {photoRackClear,height-30,144,24};}
constexpr Rect photoRackCell(int w,int h,int count,int index){
    const int x=228,available=std::max(0,w-x-photoRackClear);
    const int cw=std::min(108,available/std::max(1,count));
    const int ch=std::min(62,h-16);
    return {x+(available-cw*count)/2+index*cw+2,(h-ch)/2,cw-4,ch};
}
constexpr Rect auxRack(int w,int h,int index){
    const int rw=std::min(940,w-8),rh=std::min(94,(h-28)/2);
    return {(w-rw)/2,12+index*(rh+10),rw,rh};
}
// Identical anchor on the two tabs, independent of other controls.
constexpr Rect appearanceSelector(int w){return {w-185,3,182,30};}
constexpr Rect midiCell(int w,int h,int index){
    const int gw=std::min(600,w),gh=std::min(220,h);
    return {(w-gw)/2+(index%3)*(gw/3),(h-gh)/2+(index/3)*(gh/2),gw/3,gh/2};
}
struct MainStripLayout {std::array<Rect,3> labels,faders;std::array<Rect,2> meters,options;};
constexpr MainStripLayout mainStrip(int width,int height,bool options){
    MainStripLayout a{};
    const int cell=(width-20)/3,bottom=options?118:12,top=56,h=height-top-bottom;
    for(int i=0;i<3;++i){
        const int x=10+i*cell;
        a.labels[i]={x,36,cell,20};
        a.faders[i]={x+2,top,cell-(i<2?23:4),h};
        if(i<2)a.meters[i]={x+cell-17,top+10,12,h-42};
    }
    if(options)for(int i=0;i<2;++i)a.options[i]={12,height-114+i*54,width-24,52};
    return a;
}
}
