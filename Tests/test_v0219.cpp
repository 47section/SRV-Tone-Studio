#include "../Source/PedalPhotoLayout.h"
#include "../Source/StudioRoomLayout.h"
#include "../Source/AmpPanelLayout.h"
#include "../DSP/Board.h"
#include <cassert>
#include <iostream>
#include <string>
using srvUi::Rect;
static bool overlap(Rect a,Rect b){return a.w>0&&a.h>0&&b.w>0&&b.h>0&&a.x<b.right()&&a.right()>b.x&&a.y<b.bottom()&&a.bottom()>b.y;}
static bool valid(Rect r){return r.w>0&&r.h>0;}
static Rect absolute(Rect r,Rect origin){r.x+=origin.x;r.y+=origin.y;return r;}
static const char* asset(int d,int v){
    switch(d){case 2:return "classic_0";case 3:return "classic_5";case 4:return v==2?"classic_3":"classic_1";case 5:return "classic_2";case 6:return "drive_0";case 7:return "drive_1";case 8:return v?"classic_4":"generic";case 9:return "drive_2";case 10:return "drive_3";case 11:return "drive_4";case 12:return "drive_5";case 26:return "vibe_pair";default:return "generic";}
}
int main(int argc,char** argv){
    const bool dump=argc>1&&std::string(argv[1])=="--rectangles";
    int cards=0,racks=0,amps=0;
    for(int w:{1132,1212,1532})for(int h:{480,560,720})for(int n=1;n<=srvPedal::pageCapacity;++n)
    for(int start=0;start<27;++start)for(int variant=0;variant<4;++variant){
        std::array<int,12> ids{},vs{};for(int i=0;i<n;++i){ids[i]=(start+i*3)%27;vs[i]=variant;}
        const auto slots=srvPedal::historicalBoard(w,h,ids,n,srv::vibeDevice,vs);
        for(int i=0;i<n;++i){
            int id=ids[i],d=id==srv::vibeDevice?id:id%13;
            int count=id==srv::vibeDevice?4:srv::deviceDescription(id).count;
            const auto slot=slots[i];assert((Rect{0,0,w,h}.contains(slot)));assert(slot.w>=112);
            for(int j=0;j<i;++j)assert(!overlap(slot,slots[j]));
            auto g=id==srv::vibeDevice?srvPedal::vibeCard(slot.w,slot.h-25):srvPedal::historicalCard(slot.w,slot.h-25,d,variant,count);
            const Rect bounds{0,0,slot.w,slot.h-25};
            assert(bounds.contains(g.outer)&&g.outer.contains(g.power)&&g.outer.contains(g.title));
            if(d!=srv::vibeDevice&&!srvPedal::historical(d,variant)){assert(g.face.contains(g.title)&&g.face.contains(g.power)&&g.face.contains(g.led));for(int k=0;k<count;++k)assert(g.face.contains(g.cells[k]));}
            assert(!overlap(g.power,g.title));assert(!overlap(g.led,g.title));assert(!overlap(g.led,g.power));
            if(id!=srv::vibeDevice){auto p=srvPedal::profile(d,variant);assert(std::abs(g.outer.w*p.height-g.outer.h*p.width)<p.height);}
            for(int k=0;k<count;++k){
                auto r=g.cells[k];assert(valid(r)&&bounds.contains(r)&&r.w>=20&&r.h>=22);
                if(d!=2||k==0)assert(g.outer.contains(r));else assert(r.x>=g.outer.right());
                assert(!overlap(g.title,r)&&!overlap(g.led,r)&&!overlap(g.power,r));
                for(int j=0;j<k;++j)assert(!overlap(r,g.cells[j]));
            }
            if(dump&&w==1132&&h==480){
                auto emit=[&](const std::string& name,Rect r){
                    if(!valid(r))return;
                    std::cout<<asset(d,variant)<<" "<<d<<" "<<variant<<" "<<name<<" "<<g.outer.w<<" "<<g.outer.h<<" "<<r.x-g.outer.x<<" "<<r.y-g.outer.y<<" "<<r.w<<" "<<r.h<<"\n";
                };
                emit("title",g.title);emit("LED",g.led);emit("switch",g.power);
                for(int k=0;k<count;++k)if(d!=2||k==0)emit("control"+std::to_string(k),g.cells[k]);
            }
            ++cards;
        }
    }
    // All rack variants, including the eight-parameter aux reverb,
    // fit between the mounting screws and the left bank.
    for(int w:{540,560,850,1126,1526})for(int h:{83,91,99,107,153,172})for(int n=1;n<=8;++n){
        auto title=srvUi::photoRackTitle(h),power=srvUi::photoRackPower(h),action=srvUi::photoRackActions(h);
        assert(!overlap(title,power)&&!overlap(action,power)&&!overlap(action,title));
        const Rect face{srvUi::photoRackClear,6,w-2*srvUi::photoRackClear,h-12};
        assert(face.contains(title)&&face.contains(power)&&face.contains(action));
        for(int i=0;i<n;++i){
            auto c=srvUi::photoRackCell(w,h,n,i);
            assert(face.contains(c)&&c.h>=60&&c.w>= (w<850&&n>4?20:30));
            assert(!overlap(c,power)&&!overlap(c,title)&&!overlap(c,action));
            if(i)assert(!overlap(c,srvUi::photoRackCell(w,h,n,i-1)));
            if(dump)std::cout<<"rack "<<n<<" 0 control"<<i<<" "<<w<<" "<<h<<" "<<c.x<<" "<<c.y<<" "<<c.w<<" "<<c.h<<"\n";
            ++racks;
        }
    }
    for(int w=1132;w<=1532;w+=20)for(int h=457;h<=717;h+=20)for(int model=0;model<srvAmp::ModelCount;++model){
        const auto g=srvAmp::geometry(w,h,model,srvAmp::faceSwitchCount(model),srvAmp::faceKnobCount(model));
        const int dy=srvRoom::ampFloorOffset(h,g.outer.y,g.outer.h,model==srvAmp::Nam);
        auto r=g.outer;r.y+=dy;
        assert((Rect{0,0,w,h}.contains(r)));
        assert(r.bottom()>=int(h*srvRoom::ampFloorSeam));
        if(model==srvAmp::Nam)assert(r.bottom()+31<=h);
        ++amps;
    }
    for(int i=-1;i<=12;++i){
        assert(srvRoom::backgroundId(true,i)==((i==1||i==2||i==4||i==9)?i:1));
        assert(srvRoom::backgroundId(false,i)==((i==1||i==4||i==8||i==9)?i:1));
    }
    if(!dump)std::cout<<cards<<" pedal registrations, "<<racks<<" rack controls and "<<amps<<" amplifier floor positions passed.\n";
}
