#include "../Source/PedalPhotoLayout.h"
#include "../Source/StudioRoomLayout.h"
#include "../DSP/Board.h"
#include <cassert>
#include <iostream>
#include <set>
using namespace srvPedal;
static bool overlap(Rect a,Rect b){
    return a.w>0&&a.h>0&&b.w>0&&b.h>0&&a.x<b.right()&&b.x<a.right()&&a.y<b.bottom()&&b.y<a.bottom();
}
static void checkCard(int w,int h,int id,int count,bool power){
    auto g=card(w,h,id,count,power);const Rect all{0,0,w,h};
    assert(all.contains(g.outer)&&g.outer.contains(g.face)&&g.face.contains(g.title));
    if(power){
        assert(g.face.contains(g.led)&&g.face.contains(g.power));
        assert(!overlap(g.led,g.title)&&!overlap(g.title,g.power));
    }
    for(int j=0;j<count;++j){
        auto c=g.cells[j];assert(g.face.contains(c));
        assert(c.w>=60&&c.h>=40);
        assert(!overlap(c,g.title)&&!overlap(c,g.power));
        if(power)assert(!overlap(c,g.led));
        for(int k=0;k<j;++k)assert(!overlap(c,g.cells[k]));
    }
}
int main(){
    for(auto s:shells){
        Rect source=s.source==Sheet?Rect{0,0,864,1152}:Rect{0,0,864,1152};
        assert(source.contains(s.crop));
        assert(s.crop.contains(s.face)&&s.crop.contains(s.leftJack)&&s.crop.contains(s.rightJack)&&s.crop.contains(s.topJack));
    }
    std::set<std::uint32_t> accents;
    for(int i=0;i<10;++i){auto s=style(i);assert(s.finish>=0&&s.finish<FinishCount&&s.knob>=1&&s.knob<=2);accents.insert(s.accent);}
    assert(accents.size()==10);
    int boards=0,positions=0,legacy=0;
    for(int editorW=1200;editorW<=1600;editorW+=10)for(int editorH=950;editorH<=1200;editorH+=10){
        const int w=editorW-48-20,h=editorH-368-20-49-18;
        Rect bounds{0,0,w,h};
        for(int count=1;count<=10;++count){
            auto b=board(w,h,count);assert(bounds.contains(b.area));
            assert(b.cellHeight==board(w,h,10).cellHeight&&b.cellWidth==board(w,h,10).cellWidth);
            for(int n=0;n<count;++n){
                auto s=slot(b,n);assert(b.area.contains(s));
                Rect controls{s.x,s.y,s.w,25};
                // Every device can occupy any position, with no overlap with actions or neighbors.
                for(int id=0;id<10;++id){
                    auto e=enclosure(s,id);assert(s.contains(e)&&!overlap(controls,e));
                    checkCard(e.w,e.h,id,srv::devices[id].count,true);
                    ++positions;
                }
                for(int k=0;k<n;++k)assert(!overlap(s,slot(b,k)));
            }
            ++boards;
        }
        for(int drive=0;drive<6;++drive)for(int group=0;group<4;++group){
            const int counts[]{3,3,4,2};
            const int cw=std::min(209,w/4-8),ch=std::min(300,h);
            checkCard(cw,ch,legacyFamily(group,drive),counts[group],false);++legacy;
        }
    }
    // Condenser placement is photo-aligned but does not change the mic capsule target.
    assert((Rect{0,0,1152,864}.contains(srvRoom::condenserCrop)));
    for(int cab=0;cab<6;++cab)for(int slot=0;slot<2;++slot){
        const auto p=srvRoom::microphone(srvRoom::cabinet(cab),{2,15.f,-25.f,40.f},slot);
        assert(p.type==2&&p.flip==(slot==0));
        assert(p.image.contains(p.capsule)&&p.image.contains(p.mount));
        assert(std::abs((p.capsule.x-p.image.x)/p.image.w-(slot==0?.59f:.41f))<.0001f);
        assert(std::abs((p.mount.x-p.image.x)/p.image.w-(slot==0?.10f:.90f))<.0001f);
    }
    std::cout<<boards<<" pedalboard layouts, "<<positions<<" device placements, "<<legacy
       <<" legacy cards, 5 photo masks, 10 style mappings and condenser alignment passed.\n";
}
