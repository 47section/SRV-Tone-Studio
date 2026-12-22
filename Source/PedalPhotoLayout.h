#pragma once
#include "EditorLayout.h"
#include <algorithm>
#include <cstdint>

namespace srvPedal {
using srvUi::Rect;
enum Finish { Brushed, Cream, Black, Wide, Metal, FinishCount };
enum Source { Sheet, Standalone };
struct ShellSpec {Source source;Rect crop,face,leftJack,rightJack,topJack;};
inline constexpr std::array<ShellSpec,FinishCount> shells{{
    {Sheet,{74,84,284,402},{95,93,241,390},{76,270,20,42},{335,270,21,42},{192,86,47,9}},
    {Sheet,{506,84,284,402},{527,93,241,390},{508,269,20,43},{767,269,21,43},{625,86,47,9}},
    {Sheet,{74,660,284,402},{95,669,241,390},{76,845,20,43},{335,845,21,43},{192,662,47,9}},
    {Sheet,{464,660,369,402},{486,669,325,390},{465,845,22,43},{810,845,22,43},{625,662,47,9}},
    {Standalone,{150,173,564,542},{190,185,484,527},{152,528,39,100},{673,528,39,100},{388,173,89,14}}
}};
struct Style {Finish finish;std::uint32_t ink,accent;int knob;bool dark;};
inline constexpr std::array<Style,13> styles{{
    {Brushed,0xff233b42,0xff477080,2,false}, // gate
    {Cream,0xff5c3c27,0xff986c43,1,false},    // compressor
    {Black,0xffe1e0d6,0xffa9a59a,2,true},   // wah
    {Wide,0xff51330f,0xffb0742c,2,false},   // octave
    {Black,0xffeee4d7,0xffc98b66,2,true},   // Ge
    {Black,0xffe0edf7,0xff5597c1,2,true},   // Si (black/blue reference)
    {Cream,0xff285e42,0xff377859,1,false},   // 808 (cream/green reference)
    {Brushed,0xff17583f,0xff338c61,1,false},// 9
    {Metal,0xff493a22,0xff95723c,2,false},  // boost
    {Black,0xffc3e2b9,0xff78b66e,1,true},   // 10
    {Black,0xffc6e5f6,0xff4c9ec1,2,true}, // Bluesbreaker
    {Brushed,0xff253d72,0xff3c6ba0,2,false}, // Timmy
    {Cream,0xff6b4724,0xffa77b43,2,false} // Gladio SC
}};
constexpr Style style(int device){return styles[std::clamp(device,0,12)];}
constexpr int legacyFamily(int group,int drive){
    return group==0?0:group==1?2:group==3?3:drive==1?6:drive==2?7:drive==3?4:drive==4?5:drive==5?8:6;
}
constexpr Rect mapRect(Rect area,Rect crop,Rect src){
    const int x=area.x+(src.x-crop.x)*area.w/crop.w;
    const int y=area.y+(src.y-crop.y)*area.h/crop.h;
    const int r=area.x+(src.right()-crop.x)*area.w/crop.w;
    const int b=area.y+(src.bottom()-crop.y)*area.h/crop.h;
    return {x,y,r-x,b-y};
}
struct Card {Rect outer,face,title,led,power;std::array<Rect,5> cells;};
constexpr Card card(int width,int height,int device,int count,bool power){
    Card r{};r.outer={1,1,width-2,height-2};
    auto s=shells[style(device).finish];
    r.face=mapRect(r.outer,s.crop,s.face);
    const auto f=r.face;
    r.led={f.x+f.w/2-4,f.y+6,8,8};
    r.title={f.x+9,f.y+(power?17:10),f.w-18,20};
    r.power=power?Rect{f.x+(f.w-94)/2,f.bottom()-47,94,43}:Rect{};
    const int top=r.title.bottom()+3,bottom=power?r.power.y-3:f.bottom()-13;
    const int cellW=std::min(71,(f.w-10)/2),h=std::min(64,(bottom-top)/2);
    const int x=f.x+f.w/2,y=top+(bottom-top-2*h)/2;
    if(count<=0)return r;
    // Reference overdrive triangle: first and third parameters above,
    // center Tone below. Wah has manual/envelope selector in the lower cell.
    if(power&&((device==4&&count==3)||(device==8&&count==2))){
        for(int j=0;j<count-1;++j)r.cells[j]={x-(count-1)*cellW/2+j*cellW,y,cellW,h};
        r.cells[count-1]={f.x+6,y+h,f.w-12,h};
    }else if(count==5){
        for(int j=0;j<4;++j)r.cells[j]={x-cellW+(j%2)*cellW,y+(j/2)*h,cellW,h};
        // Place the clipping/compression selector beside the stomp switch.
        const int half=(f.w-10)/2;
        r.power={f.x+5,f.bottom()-47,half,43};
        r.cells[4]={f.x+5+half,f.bottom()-47,half,38};
    }else if(count==3){
        r.cells[0]={x-cellW,y,cellW,h};r.cells[2]={x,y,cellW,h};r.cells[1]={x-cellW/2,y+h,cellW,h};
    }else if(count==4&&!power){
        r.cells[0]={f.x+11,top+1,f.w-22,42};
        const int remaining=bottom-(top+43),kh=std::min(64,remaining/2);
        const int ky=top+43+(remaining-2*kh)/2;
        r.cells[1]={x-cellW,ky,cellW,kh};r.cells[3]={x,ky,cellW,kh};r.cells[2]={x-cellW/2,ky+kh,cellW,kh};
    }else if(count==4){
        for(int j=0;j<4;++j)r.cells[j]={x-cellW+(j%2)*cellW,y+(j/2)*h,cellW,h};
    }else{
        for(int j=0;j<count;++j)r.cells[j]={x-count*cellW/2+j*cellW,y+h/2,cellW,h};
    }
    return r;
}
// Fixed board size for any installed-device count at a given window size.
struct Board {int columns,rows;Rect area;int cellWidth,cellHeight,count,width;};
constexpr Board board(int width,int height,int count){
    const int cols=std::min(count>10?7:5,std::max(1,count)),rows=(count+cols-1)/cols;
    const int cw=std::min(198,width/cols),ch=std::min(253,height/2);
    return {cols,rows,{(width-cw*cols)/2,(height-ch*rows)/2,cw*cols,ch*rows},cw,ch,count,width};
}
constexpr Rect slot(Board b,int n){
    const int rowCount=std::min(b.columns,b.count-(n/b.columns)*b.columns);
    return {(b.width-rowCount*b.cellWidth)/2+(n%b.columns)*b.cellWidth+4,b.area.y+(n/b.columns)*b.cellHeight+3,b.cellWidth-8,b.cellHeight-6};
}
constexpr Rect enclosure(Rect slot,int device){
    const int w=std::min(slot.w,style(device).finish==Wide||style(device).finish==Metal?182:170);
    return {slot.x+(slot.w-w)/2,slot.y+25,w,slot.h-25};
}
}

// The photo registration is shared by painting, hit testing and live controls.
namespace srvPedal {
inline constexpr int pageCapacity=6, cableSide=54, cableGap=20, cableRowGap=32;
constexpr bool hasPad(int d){return d==6||d==7||d==9;}
constexpr bool historical(int d,int variant){return d==2||d==3||d==4||d==5||d==6||d==7||d==9||d==10||d==11||d==12||(d==8&&variant>0);}
constexpr bool historicalDark(int d,int variant){return d==2||(d==4&&variant!=2)||d==5||d==6||d==10||d==11;}
struct Profile {int width,height,scale;};
constexpr Profile profile(int d,int variant){
    switch(d){
        case 2:return {296,486,100};
        case 3:return {377,498,98};
        case 4:return variant==2?Profile{326,497,100}:Profile{434,477,100};
        case 5:return {438,473,100};
        case 6:return {311,500,86};
        case 7:return {343,499,86};
        case 8:if(variant>0)return {483,455,84};break;
        case 9:return {328,499,86};
        case 10:return {392,497,92};
        case 11:return {303,485,94};
        case 12:return {338,482,94};
    }
    const auto s=shells[style(d).finish];return {s.crop.w,s.crop.h,d==8?82:86};
}
constexpr Rect region(Rect f,int x,int y,int w,int h){
    return mapRect(f,{0,0,1000,1000},{x,y,w,h});
}
constexpr int slotWidth(int id,int variant,int vibe,int ref){
    if(id==vibe)return ref*1488/1021+18;
    const auto p=profile(id%13,variant);
    return std::max(116,ref*p.scale*p.width/(100*p.height)+(id%13==2?108:18));
}
constexpr std::array<Rect,12> historicalBoard(int width,int height,const std::array<int,12>& devices,int count,int vibe,const std::array<int,12>& variants={}){
    std::array<Rect,12> out{};
    if(count<=0)return out;
    // Six devices per page; give each row plenty of space even for the
    // broad round fuzz and a two-piece Uni-Vibe. No photo is stretched.
    const int rows=count<=4?1:(count+2)/3,cols=(count+rows-1)/rows;
    const int usable=width-2*cableSide;
    int ref=std::min(rows==1?300:252,(height-rows*25-(rows-1)*cableRowGap-8)/rows);
    for(;ref>100;--ref){
        bool fits=true;
        for(int row=0;row<rows;++row){
            int sum=0;for(int n=row*cols;n<std::min(count,(row+1)*cols);++n)sum+=slotWidth(devices[n],variants[n],vibe,ref)+cableGap;
            if(sum>usable)fits=false;
        }if(fits)break;
    }
    const int ch=ref+25,top=(height-rows*ch-(rows-1)*cableRowGap)/2;
    for(int row=0;row<rows;++row){
        int sum=0;for(int n=row*cols;n<std::min(count,(row+1)*cols);++n)sum+=slotWidth(devices[n],variants[n],vibe,ref)+cableGap;
        int x=(width-sum)/2;
        for(int n=row*cols;n<std::min(count,(row+1)*cols);++n){
            int sw=slotWidth(devices[n],variants[n],vibe,ref);
            out[n]={x+4+cableGap/2,top+row*(ch+cableRowGap),sw-8,ch};x+=sw+cableGap;
        }
    }return out;
}
// A single circular indicator, entirely within the usable face; coordinates
// are measured relative to each source photo, not the bounding component.
constexpr Rect lampAt(Rect f,int cx,int cy){
    const int d=std::clamp(f.h/36,5,8);
    return {f.x+f.w*cx/1000-d/2,f.y+f.h*cy/1000-d/2,d,d};
}
constexpr Card historicalCard(int w,int h,int d,int variant,int count){
    Card r{};const auto p=profile(d,variant);
    const int maxW=w-(d==2?102:4);
    const int ih=std::min(h*p.scale/100,maxW*p.height/p.width),iw=ih*p.width/p.height;
    r.outer={d==2?2:(w-iw)/2,h-ih,iw,ih};r.face=r.outer;
    const auto f=r.outer;
    if(!historical(d,variant)){
        const auto shell=shells[style(d).finish];r.face=mapRect(f,shell.crop,shell.face);
        const auto a=r.face;
        r.title=region(a,90,90,820,100);r.led=lampAt(a,830,825);
        r.cells[0]=region(a,190,265,620,310);
        if(count>1)r.cells[1]=region(a,100,600,800,145);
        r.power=region(a,260,count>1?760:660,480,count>1?180:270);
        return r;
    }
    if(d==2){
        // Real treadle plus a separate software-only strip for mode controls.
        // The mode controls do not pretend to be hardware on the treadle.
        r.title=region(f,265,85,580,60);
        r.cells[0]=region(f,230,145,540,680);
        r.led=lampAt(f,535,853);
        r.power=region(f,345,880,390,67);
        const int x=f.right()+4, cw=w-x-2,ch=std::min(57,(h-8)/3);
        for(int j=1;j<count;++j)r.cells[j]={x,(h-(count-1)*ch)/2+(j-1)*ch,cw,ch};
        return r;
    }
    if((d==4&&variant!=2)||d==5){
        r.title=region(f,220,168,560,85);r.led=lampAt(f,700,795);
        r.cells[0]=region(f,170,278,325,280);r.cells[1]=region(f,505,278,325,280);
        r.cells[2]=region(f,213,565,574,155);
        r.power=region(f,350,732,300,174);
        return r;
    }
    if(d==3||d==4){
        r.title=region(f,200,85,600,84);r.led=lampAt(f,700,795);
        r.cells[0]=region(f,185,205,305,310);r.cells[1]=region(f,510,205,305,310);
        r.cells[2]=region(f,205,535,590,155);
        r.power=region(f,345,720,310,205);
        return r;
    }
    if(d==8){
        r.title=region(f,165,82,670,110);
        r.cells[0]=region(f,135,350,350,335);r.cells[1]=region(f,515,370,350,235);
        r.power=region(f,350,700,300,150);r.led=lampAt(f,710,775);
        return r;
    }
    if(hasPad(d)){
        r.title=region(f,120,50,760,87);
        for(int j=0;j<3;++j)r.cells[j]=region(f,100+j*267,145,267,d==6?285:265);
        // Upper/lower body transition differs between the three TS housings.
        r.led=lampAt(f,500,d==6?548:d==7?449:470);
        // ON/STBY is on the photographed foot pad, not an added switch.
        r.power=d==6?region(f,332,720,336,215):region(f,205,570,590,335);
        return r;
    }
    r.title=region(f,115,65,770,85);
    if(d==10){
        for(int j=0;j<3;++j)r.cells[j]=region(f,100+j*267,155,267,285);
        r.power=region(f,330,700,340,220);r.led=lampAt(f,500,605);
    }else{
        r.title=region(f,100,65,650,85);r.led=lampAt(f,820,108);
        for(int j=0;j<4;++j)r.cells[j]=region(f,100+(j%2)*400,155+(j/2)*270,400,265);
        r.cells[4]=region(f,90,712,430,200);
        r.power=region(f,540,712,360,220);
    }return r;
}
constexpr Card vibeCard(int w,int h){
    Card r{};const int iw=std::min(w-4,h*1488/1021),ih=iw*1021/1488;
    r.outer={(w-iw)/2,h-ih,iw,ih};r.face=r.outer;
    const auto f=r.outer;
    // The exposed black face occupies the inset polygon roughly
    // x=.10-.66, y=.18-.62. Keep clear of its four screws and the
    // lower silver IN/OUT/FOOT CONTROL jack strip. The speed treadle
    // itself has a printed label: do not duplicate it over the photo.
    r.face=region(f,125,207,505,393);
    r.title=region(f,145,220,385,62);r.led=lampAt(f,590,250);
    r.cells[0]=region(f,137,300,161,280);
    r.cells[1]=region(f,306,300,161,280);
    r.cells[2]=region(f,478,291,148,155);
    r.power=region(f,478,456,148,129);
    r.cells[3]=region(f,830,232,105,477);
    return r;
}
}

namespace srvPedal {
// Logical patch cables: each row reads left to right. A reserved cable
// gutter loops down and back to the next row without crossing a pedal,
// its action buttons, or its knobs. Continuation labels are painted by UI.
struct CablePoint {int x=0,y=0;};
struct CableLink {std::array<CablePoint,6> points{};int count=0;};
struct CablePath {std::array<CableLink,pageCapacity+1> links{};int count=0;};
constexpr int centerY(Rect r){return r.y+r.h/2;}
constexpr CablePath cablePath(int w,const std::array<Rect,pageCapacity>& cards,int n){
    CablePath p{};
    if(n<=0)return p;
    p.count=n+1;
    auto& in=p.links[0];in.count=2;in.points[0]={44,centerY(cards[0])};in.points[1]={cards[0].x,centerY(cards[0])};
    for(int i=1;i<n;++i){
        const auto a=cards[i-1],b=cards[i];auto& l=p.links[i];
        const int ay=centerY(a),by=centerY(b);
        l.points[0]={a.right(),ay};
        if(a.y==b.y){l.count=2;l.points[1]={b.x,by};}
        else{
            const int gapY=(a.bottom()+b.y-25)/2;
            l.count=6;l.points[1]={w-25,ay};l.points[2]={w-25,gapY};
            l.points[3]={25,gapY};l.points[4]={25,by};l.points[5]={b.x,by};
        }
    }
    auto& out=p.links[n];out.count=2;out.points[0]={cards[n-1].right(),centerY(cards[n-1])};out.points[1]={w-44,centerY(cards[n-1])};
    return p;
}
}
