#pragma once
#include "CabPhotoLayout.h"
#include <array>
#include <algorithm>
#include <cmath>

namespace srvRoom {
// Retain historical preference IDs, even when an artwork is not selectable.
inline constexpr std::array<int,4> ampBackgroundIds{{1,2,4,9}},cabBackgroundIds{{1,4,8,9}};
constexpr int backgroundId(bool amp,int id){
    for(int available:amp?ampBackgroundIds:cabBackgroundIds)if(available==id)return id;
    return 1;
}
inline constexpr float ampFloorSeam=.70f;
constexpr int ampFloorOffset(int sceneH,int artY,int artH,bool capture){
    const int footer=capture?33:8;
    const int bottom=std::max(artH,std::min(sceneH-footer,sceneH*87/100));
    return bottom-artY-artH;
}

using srvUi::Rect;
constexpr float designW=1600.f,designH=900.f;
inline constexpr Rect condenserCrop{458,68,288,521};
inline constexpr float condenserCapsuleX=.41f,condenserCapsuleY=.16f,condenserMountX=.90f,condenserMountY=.69f;
struct Point{float x=0.f,y=0.f;};
struct Box{
    float x=0.f,y=0.f,w=0.f,h=0.f;
    constexpr float right()const{return x+w;}
    constexpr float bottom()const{return y+h;}
    constexpr bool contains(Point p,float pad=0.f)const{
        return p.x>=x-pad&&p.x<=right()+pad&&p.y>=y-pad&&p.y<=bottom()+pad;
    }
};
struct Mic{int type=0;float x=0.f,y=0.f,z=2.f;};
struct CabSpec{int model;float height,aspect,l,t,r,b;bool photo;};
// All cabinet sprite feet share a registered floor datum on the straight rug.
inline constexpr float rugBack=529.f,cabFloor=580.f;
inline constexpr std::array<CabSpec,20> cabinetSpecs{{
    {0,365.f,478.f/517.f,0.055f,0.130f,0.945f,0.940f,true},
    {1,340.f,485.f/516.f,0.055f,0.130f,0.945f,0.940f,true},
    {2,365.f,512.f/567.f,0.055f,0.130f,0.945f,0.940f,true},
    {3,315.f,579.f/452.f,0.055f,0.150f,0.945f,0.920f,true},
    {4,365.f,514.f/566.f,0.055f,0.135f,0.945f,0.940f,true},
    {5,390.f,482.f/503.f,0.060f,0.120f,0.940f,0.950f,true},
    {6,340.f,1.f/1.f,0.150f,0.150f,0.950f,0.950f,false},
    {7,390.f,518.f/542.f,0.055f,0.085f,0.945f,0.950f,true},
    {8,260.f,464.f/551.f,0.075f,0.260f,0.925f,0.870f,true},
    {9,320.f,543.f/418.f,0.045f,0.150f,0.955f,0.920f,true},
    {10,325.f,559.f/417.f,0.050f,0.150f,0.950f,0.920f,true},
    {11,390.f,353.f/592.f,0.055f,0.100f,0.945f,0.960f,true},
    {12,270.f,413.f/412.f,0.075f,0.200f,0.925f,0.870f,true},
    {13,390.f,518.f/542.f,0.055f,0.085f,0.945f,0.950f,true},
    {14,390.f,609.f/650.f,0.103f,0.095f,0.805f,0.915f,true},
    {15,390.f,518.f/542.f,0.055f,0.085f,0.945f,0.950f,true},
    {16,390.f,353.f/592.f,0.055f,0.100f,0.945f,0.960f,true},
    {17,315.f,579.f/452.f,0.055f,0.150f,0.945f,0.920f,true},
    {18,285.f,485.f/516.f,0.055f,0.130f,0.945f,0.940f,true},
    {19,315.f,579.f/452.f,0.055f,0.150f,0.945f,0.920f,true}
}};
struct CabGeometry{int model;Box image,face;bool photo;};
constexpr CabGeometry cabinet(int model){
    const auto s=cabinetSpecs[std::clamp(model,0,19)];
    const float w=s.height*s.aspect,x=800.f-w*.5f,y=cabFloor-s.height;
    return {s.model,{x,y,w,s.height},{x+s.l*w,y+s.t*s.height,(s.r-s.l)*w,(s.b-s.t)*s.height},s.photo};
}
struct MicGeometry{
    int slot,type;
    bool flip;
    float depth,scale;
    Point face,capsule,mount,pivot,base;
    Box image,stand;
};
inline Mic bounded(Mic m){
    m.type=std::clamp(m.type,0,2);
    m.x=std::clamp(m.x,-100.f,100.f);m.y=std::clamp(m.y,-100.f,100.f);
    m.z=std::clamp(m.z,2.f,100.f);return m;
}
inline MicGeometry microphone(const CabGeometry& cab,Mic m,int slot){
    m=bounded(m);
    const float u=(m.x+100.f)/200.f,v=(100.f-m.y)/200.f,d=m.z-2.f,k=1.f+d*.0021f;
    const Point face{cab.face.x+cab.face.w*u,cab.face.y+cab.face.h*v};
    const Point p{800.f+(face.x-800.f)*(1.f+d*.0011f),face.y+d*1.20f};
    const Point base{p.x+(slot==0?-1.f:1.f)*145.f*k,675.f+d*1.48f};
    const bool flip=(m.type==0&&slot==1)||(m.type==2&&slot==0);
    Box image{};Point mount{};
    if(m.type==0){
        const float w=125.f*k,h=w*411.f/842.f;
        image={p.x-(flip?.07f:.93f)*w,p.y-h*.29f,w,h};
        mount={image.x+w*(flip?.66f:.34f),image.y+h*.62f};
    }else if(m.type==1){
        const float h=103.f*k,w=h*(294.f/849.f);
        image={p.x-w*.5f,p.y-h*.25f,w,h};
        mount={p.x,image.y+h*.89f};
    }else{
        // Photo includes the grille, body, suspension cage and side mount.
        // The capsule stays at the same parameter-derived point; the stand
        // attaches to the side mounting joint facing the relevant lane mic.
        const float h=116.f*k,w=h*(float(condenserCrop.w)/float(condenserCrop.h));
        image={p.x-w*(flip?1.f-condenserCapsuleX:condenserCapsuleX),p.y-h*condenserCapsuleY,w,h};
        mount={image.x+w*(flip?1.f-condenserMountX:condenserMountX),image.y+h*condenserMountY};
    }
    const Point pivot{base.x,std::min(base.y-85.f,std::max(170.f,mount.y+54.f*k))};
    const float bw=218.f*k,bh=bw*720.f/1400.f;
    return {slot,m.type,flip,d,k,face,p,mount,pivot,base,image,
            {base.x-bw*.545f,base.y-bh*.55f,bw,bh}};
}
inline float distance2(Point a,Point b){float x=a.x-b.x,y=a.y-b.y;return x*x+y*y;}
inline int hit(const std::array<MicGeometry,2>& poses,Point p,int focused){
    // Capsule proximity or sprite body; explicit focus resolves coincident mics.
    int winner=-1;float closest=0.f;
    for(int i=0;i<2;++i){
        const float d=distance2(poses[i].capsule,p);
        if(d>45.f*45.f&&!poses[i].image.contains(p,8.f))continue;
        if(winner<0||d<closest-16.f||(std::abs(d-closest)<=16.f&&i==focused)){winner=i;closest=d;}
    }
    return winner;
}
// The stand-base ring is a separate depth-only hit target. Resolve
// overlapping bases using the user's explicit microphone focus.
inline int hitDepth(const std::array<MicGeometry,2>& poses,Point p,int focused){
    int winner=-1;float closest=0.f;
    for(int i=0;i<2;++i){
        const float d=distance2(poses[i].base,p);
        if(d>38.f*38.f)continue;
        if(winner<0||d<closest-16.f||(std::abs(d-closest)<=16.f&&i==focused)){winner=i;closest=d;}
    }
    return winner;
}
inline Mic dragBaseDepth(Mic initial,float deltaY){
    initial.z=std::round((initial.z+deltaY/1.48f)*2.f)*.5f;
    return bounded(initial);
}
inline std::array<int,2> depthOrder(const std::array<MicGeometry,2>& p){
    return p[0].depth<=p[1].depth?std::array<int,2>{{0,1}}:std::array<int,2>{{1,0}};
}
inline Mic drag(Mic initial,const CabGeometry& cab,Point delta,bool distance){
    // Relative movement avoids snapping the mic when the user grabs its body.
    if(distance)initial.z=std::round((initial.z+delta.y/1.20f)*2.f)*.5f;
    else{
        initial.x=std::round(initial.x+delta.x*200.f/(cab.face.w*(1.f+(initial.z-2.f)*.0011f)));
        initial.y=std::round(initial.y-delta.y*200.f/cab.face.h);
    }
    return bounded(initial);
}
constexpr int activeCab(bool dual,int remembered){return dual&&remembered==1?1:0;}
constexpr Rect fitScene(Rect bounds){
    const int u=std::min(bounds.w/16,bounds.h/9);
    const int w=16*u,h=9*u;return {bounds.x+(bounds.w-w)/2,bounds.y+(bounds.h-h)/2,w,h};
}
inline Point toDesign(Rect r,Point p){
    return {r.w>0?(p.x-float(r.x))*designW/float(r.w):0.f,r.h>0?(p.y-float(r.y))*designH/float(r.h):0.f};
}
struct ViewLayout{
    Rect scene,caption,side,menu,ir;
    std::array<Rect,2> micHeaders,micAreas;
    std::array<std::array<Rect,6>,2> cells;
    std::array<Rect,3> filters;
};
constexpr ViewLayout layout(int width,int height){
    ViewLayout p{};
    const int sideWidth=std::clamp(width*34/100,380,470),leftWidth=width-sideWidth-10;
    const Rect left{0,0,leftWidth,height-26};
    p.scene=fitScene(srvCabUi::inset(left,2,2));
    p.caption={0,p.scene.bottom()+3,leftWidth,23};
    p.side={leftWidth+10,0,sideWidth,height};
    const Rect inner=srvCabUi::inset(p.side,8,8);
    p.menu={inner.x,inner.y,inner.w,32};p.ir={inner.x,inner.y+32,inner.w,23};
    const int bottom=inner.bottom(),filterH=31;
    for(int i=0;i<3;++i)p.filters[i]={inner.x,bottom-(3-i)*filterH,inner.w,filterH};
    const int micY=p.ir.bottom()+3,micHeight=(p.filters[0].y-micY-6)/2;
    for(int m=0;m<2;++m){
        p.micAreas[m]={inner.x,micY+m*(micHeight+3),inner.w,micHeight};
        const auto a=p.micAreas[m];p.micHeaders[m]={a.x+3,a.y+2,a.w-6,24};
        const int h=(a.h-26)/2;
        for(int i=0;i<6;++i){
            const int col=i%3,row=i/3,x=a.x+col*a.w/3;
            p.cells[m][i]={x+2,a.y+26+row*h+1,(a.x+(col+1)*a.w/3)-x-4,h-2};
        }
    }
    return p;
}
}
