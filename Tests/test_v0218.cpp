#include "../DSP/RigParameters.h"
#include "../Source/PedalPhotoLayout.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
using namespace srv;
using srvUi::Rect;
static bool intersects(Rect a,Rect b){return a.x<b.right()&&a.right()>b.x&&a.y<b.bottom()&&a.bottom()>b.y;}
static std::vector<float> render(BoardValues b){
    PedalBoard p;p.prepare(48000);p.configure(b,true);
    std::vector<float> out(16000);for(size_t i=0;i<out.size();++i){
        float x=.08f*std::sin(2*3.14159265359f*220.f*i/48000.f)+.04f*std::sin(2*3.14159265359f*700.f*i/48000.f);
        out[i]=p.tick(x);assert(std::isfinite(out[i]));
    }return out;
}
static double rms(const std::vector<float>& a){double sum=0;for(size_t i=8000;i<a.size();++i)sum+=a[i]*a[i];return std::sqrt(sum/(a.size()-8000));}
int main(){
    static_assert(laneDeviceCount==26&&vibeDevice==26&&uiDeviceCount==27);
    static_assert(vibeMode+1==vibeInstall&&vibeVolume+1==BoardCount);
    auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;b[boardMask]=1<<6;b[ts808On]=1;b[ts808Drive]=5;b[ts808Level]=3;
    // Both identical model instances, standby included, use the same pool.
    assert(freePedalSlot(0,6,true)==6);
    assert(freePedalSlot(1<<6,6,true)==19);
    assert(freePedalSlot((1<<6)|(1<<19),6,true)==-1);
    assert(freePedalSlot(1<<19,6,true)==6);
    assert(freePedalSlot(1<<6,6,false)==-1);
    // Legacy active optical patch is installed automatically at neutral volume,
    // and is acoustically identical after promotion to explicit installation.
    b[vibeOn]=1;assert(vibeActive(b)&&studioPedalOrder(b).back()==vibeDevice);
    auto ref=render(b);auto installed=b;installed[vibeInstall]=1;assert(ref==render(installed));
    installed[vibeOn]=0;assert(vibeInstalled(installed)&&!vibeActive(installed));
    auto standby=render(installed);installed[vibeInstall]=2;assert(!vibeInstalled(installed)&&standby==render(installed));
    installed=b;installed[vibeInstall]=1;
    // Volume is neutral by default, new output gain actually affects audio.
    installed[vibeVolume]=-12;assert(rms(render(installed))<rms(ref)*.5);
    auto old=completePedalOrder(b);auto reordered=moveOrderItem(studioPedalOrder(b),vibeDevice,6);
    setStudioPedalOrder(b,reordered);
    assert(studioPedalOrder(b)==reordered&&completePedalOrder(b)==old);
    assert(render(b)!=ref&&vibeActive(b));
    auto first=moveOrderItem(studioPedalOrder(b),vibeDevice,studioPedalOrder(b).front());setStudioPedalOrder(b,first);
    assert(positionedBoardDynamics(b));
    auto input=defaults();assert(firstDeviceLoad(b,input)==100.f);
    // Layout checks at minimum/typical/maximum body sizes and every visible count
    // (including full rows and the two-slot optical device in every position).
    int checked=0;
    for(int w:{1100,1180,1500})for(int h:{480,560,720})for(int count=1;count<=srvPedal::pageCapacity;++count)for(int pos=-1;pos<count;++pos)for(int shift:{0,1,12,13}){
        std::array<int,12> ids{};for(int i=0;i<count;++i)ids[i]=i==pos?vibeDevice:(i+shift)%laneDeviceCount;
        auto slots=srvPedal::historicalBoard(w,h,ids,count,vibeDevice);
        for(int i=0;i<count;++i){
            assert((Rect{0,0,w,h}).contains(slots[i]));
            for(int j=0;j<i;++j)assert(!intersects(slots[i],slots[j]));
            auto s=slots[i];s.h-=25;
            for(int variant=0;variant<4;++variant){
                auto count=ids[i]==vibeDevice?4:deviceDescription(ids[i]).count;
                auto geo=ids[i]==vibeDevice?srvPedal::vibeCard(s.w,s.h):srvPedal::historicalCard(s.w,s.h,ids[i]%13,variant,count);
                Rect box{0,0,s.w,s.h};
                assert(box.contains(geo.outer)&&box.contains(geo.power));
                for(int n=0;n<count;++n){
                    if(!box.contains(geo.cells[n])||geo.cells[n].h<20||geo.cells[n].w<25){std::cerr<<"bad cell "<<w<<" "<<h<<" "<<ids[i]<<" "<<variant<<" "<<s.w<<" "<<s.h<<" "<<n<<"\n";return 2;}
                    for(int j=0;j<n;++j)if(intersects(geo.cells[n],geo.cells[j])){std::cerr<<"overlap cell "<<ids[i]<<" "<<variant<<"\n";return 3;}
                    if(intersects(geo.cells[n],geo.power)){std::cerr<<"overlap power "<<ids[i]<<" "<<variant<<"\n";return 4;}
                }
                ++checked;
            }
        }
    }
    std::cout<<"Uni-Vibe compatibility, install/standby/remove, duplicate pools, ordering, volume and "<<checked<<" control layouts passed.\n";
}
