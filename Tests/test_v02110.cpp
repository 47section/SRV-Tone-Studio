#include "../Source/PedalPhotoLayout.h"
#include "../Source/SignalFlowLayout.h"
#include "../DSP/Board.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
using srvUi::Rect;
using namespace srvPedal;
static bool overlap(Rect a,Rect b){return a.w>0&&b.w>0&&a.h>0&&b.h>0&&a.x<b.right()&&a.right()>b.x&&a.y<b.bottom()&&a.bottom()>b.y;}
static bool segmentCrosses(CablePoint a,CablePoint b,Rect r){
    if(a.y==b.y)return a.y>r.y&&a.y<r.bottom()&&std::max(a.x,b.x)>r.x&&std::min(a.x,b.x)<r.right();
    assert(a.x==b.x);
    return a.x>r.x&&a.x<r.right()&&std::max(a.y,b.y)>r.y&&std::min(a.y,b.y)<r.bottom();
}
static int layouts=0,links=0,cells=0;
static void check(int w,int h,const std::array<int,12>& ids,const std::array<int,12>& vs,int n){
    auto slots=historicalBoard(w,h,ids,n,srv::vibeDevice,vs);
    std::array<Rect,pageCapacity> photos{};
    for(int i=0;i<n;++i){
        const auto slot=slots[i];assert((Rect{0,0,w,h}.contains(slot)));assert(slot.x>=cableSide&&slot.right()<=w-cableSide);assert(slot.w>=112);
        photos[i]={slot.x,slot.y+25,slot.w,slot.h-25};
        const int d=ids[i]==srv::vibeDevice?srv::vibeDevice:ids[i]%13;
        const int count=d==srv::vibeDevice?4:srv::deviceDescription(ids[i]).count;
        auto g=d==srv::vibeDevice?vibeCard(slot.w,slot.h-25):historicalCard(slot.w,slot.h-25,d,vs[i],count);
        assert(g.outer.contains(g.led)&&g.led.w>=5&&g.led.w==g.led.h);
        assert(g.outer.contains(g.power)&&g.outer.contains(g.title));
        assert(!overlap(g.led,g.power)&&!overlap(g.led,g.title));
        if(d==srv::vibeDevice){
            // Measured safe BLACK metal face - not simply the opaque mask.
            assert(g.face.contains(g.title)&&g.face.contains(g.led)&&g.face.contains(g.power));
            for(int j=0;j<3;++j)assert(g.face.contains(g.cells[j]));
            assert(g.cells[3].x>g.face.right());
            assert(g.cells[3].bottom()<g.outer.y+g.outer.h*76/100); // printed SPEED and screws below
        }
        for(int j=0;j<count;++j){
            assert(!overlap(g.cells[j],g.led)&&!overlap(g.cells[j],g.power)&&!overlap(g.cells[j],g.title));
            assert(g.cells[j].w>=20&&g.cells[j].h>=20);
            for(int k=0;k<j;++k)assert(!overlap(g.cells[j],g.cells[k]));
            ++cells;
        }
    }
    const auto path=cablePath(w,photos,n);assert(path.count==n+1);
    for(int i=0;i<path.count;++i){
        const auto& link=path.links[i];assert(link.count==2||link.count==6);
        if(i<n){const auto end=link.points[link.count-1];assert(end.x==photos[i].x&&end.y==centerY(photos[i]));}
        if(i>0){assert(link.points[0].x==photos[i-1].right()&&link.points[0].y==centerY(photos[i-1]));}
        for(int j=0;j<link.count;++j){const auto pt=link.points[j];assert(pt.x>=0&&pt.x<=w&&pt.y>=0&&pt.y<=h);}
        for(int j=1;j<link.count;++j)for(int k=0;k<n;++k)assert(!segmentCrosses(link.points[j-1],link.points[j],slots[k]));
        ++links;
    }
    ++layouts;
}
int main(){
    // Worst-case widths and mixed compact/vintage shells in every page count.
    // A deterministic random sweep includes duplicate slots and model variants.
    uint32_t rng=0x20102110u;
    for(int w:{1132,1212,1532})for(int h:{490,560,740})for(int n=1;n<=pageCapacity;++n){
        for(int trial=0;trial<1500;++trial){
            std::array<int,12> ids{},vs{};bool vibe=false;
            for(int j=0;j<n;++j){
                rng=rng*1664525u+1013904223u;ids[j]=int((rng>>16)%27);
                if(ids[j]==srv::vibeDevice){if(vibe)ids[j]=4;vibe=true;}
                rng=rng*1664525u+1013904223u;vs[j]=int((rng>>16)%4);
            }
            check(w,h,ids,vs,n);
        }
        std::array<int,12> big{},variants{};big.fill(5);big[n-1]=srv::vibeDevice;check(w,h,big,variants,n);
    }
    for(int w:{540,560,850,940,1126,1526})for(int h:{83,94,99,105}){
        // Both mounting screws are entirely inside each preserved endcap.
        // Measured source hardware occupies x<=108 (left) and mirrored right.
        assert(srvUi::rackSourceEnd(1536)>108);
        constexpr int screwEnd=(108*srvUi::photoRackEnd+srvUi::rackSourceEnd(1536)-1)/srvUi::rackSourceEnd(1536);
        const Rect leftScrews{0,0,screwEnd,h},rightScrews{w-screwEnd,0,screwEnd,h};
        for(auto r:{srvUi::photoRackTitle(h),srvUi::photoRackPower(h),srvUi::photoRackActions(h)}){
            assert(!overlap(r,leftScrews)&&!overlap(r,rightScrews));assert((Rect{0,0,w,h}.contains(r)));
        }
        for(int n=1;n<=(w<850?4:8);++n)for(int i=0;i<n;++i){
            auto r=srvUi::photoRackCell(w,h,n,i);
            assert(!overlap(r,leftScrews)&&!overlap(r,rightScrews));
            assert(r.h>=60&&r.w>=32);
        }
    }
    for(int w:{1132,1212,1532})for(int h:{528,778}){
        const auto a=srvUi::auxRack(w,h,0),b=srvUi::auxRack(w,h,1);
        assert(a.w==940&&a.h==94&&!overlap(a,b)&&b.bottom()<h);
        auto selector=srvUi::appearanceSelector(w);assert(selector.right()==w-3&&selector.y==3&&selector.h==30);
        for(int i=0;i<6;++i){auto cell=srvUi::midiCell(w,h-74,i);assert(cell.w>=170&&cell.h>=85);}
    }
    std::cout<<layouts<<" ordered page layouts, "<<links<<" cable connections, "<<cells<<" control regions; faceplate, rack screw and compact selector checks passed.\n";
}
