#include "../DSP/RigEngine.h"
#include "../Source/PedalPhotoLayout.h"
#include "../Source/PresetBrowserLayout.h"
#include <cassert>
#include <iostream>
#include <random>
#include <chrono>
using namespace srv;
static std::vector<float> render(BoardValues b,double fs=48000){
    PedalBoard p;p.prepare(float(fs*4));p.configure(b);
    std::vector<float> a(16384);
    for(size_t i=0;i<a.size();++i){
        float x=.22f*std::sin(2*pi*110*i/(fs*4))+.075f*std::sin(2*pi*2200*i/(fs*4));
        a[i]=p.tick(x);assert(std::isfinite(a[i])&&std::abs(a[i])<=8);
    }return a;
}
static double delta(const std::vector<float>& a,const std::vector<float>& b){
    double d=0;for(size_t i=0;i<a.size();++i)d+=std::abs(a[i]-b[i]);return d/a.size();
}
int main(){
    static_assert(baseBoardCount-extraMask==18);
    static_assert(devices.size()==13);
    auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;b[boardMask]=0;
    assert(b[extraMask]==0&&b[extraSequence]==0);
    assert(srvProgramCount()==77&&previousFactoryCount()==112);
    auto o=extendedPedalOrder(b);for(int i=0;i<13;++i)assert(o[i]==i);
    for(int rank=0;rank<1716;++rank){
        b[extraSequence]=float(rank);const auto x=extendedPedalOrder(b);
        auto sorted=x;std::sort(sorted.begin(),sorted.end());assert(sorted==o);
        auto z=b;setExtendedPedalOrder(z,x);assert(z[extraSequence]==rank&&extendedPedalOrder(z)==x);
    }
    std::mt19937 rng(13017);
    for(int j=0;j<20000;++j){auto x=o;std::shuffle(x.begin(),x.end(),rng);auto z=b;setExtendedPedalOrder(z,x);assert(extendedPedalOrder(z)==x);}
    b[extraSequence]=0;const auto dry=render(b);
    for(int d=10;d<13;++d){
        auto v=b;setInstalledMask(v,1<<d);v[devices[d].on]=1;
        assert(pedalEnabled(v,d)&&displayedPedalMask(v)==(1<<d));
        for(double fs:{44100.,48000.,96000.,192000.}){
            auto y=render(v,fs);assert(delta(y,render(b,fs))>.001);
        }
        auto bypass=v;bypass[devices[d].on]=0;assert(render(bypass)==dry&&displayedPedalMask(bypass)==(1<<d));
        auto removal=v;setInstalledMask(removal,0);assert(render(removal)==dry);
        for(int k=0;k<devices[d].count;++k){
            auto p=devices[d].params[k];auto v0=v,v1=v;v0[p]=boardSpecs[p].min;v1[p]=boardSpecs[p].max;
            auto change=delta(render(v0),render(v1));std::cout<<devices[d].title<<" "<<boardSpecs[p].name<<" delta "<<change<<"\n";assert(change>1e-5);
        }
    }
    auto combo=b;setInstalledMask(combo, (1<<8)|(1<<10)|(1<<11)|(1<<12));
    combo[boostOn]=combo[bbPedalOn]=combo[timmyOn]=combo[gladioOn]=1;combo[boostLevel]=12;
    auto moved=combo;setExtendedPedalOrder(moved,moveOrderItem(extendedPedalOrder(combo),8,12));
    assert(delta(render(combo),render(moved))>.001);
    setExtendedPedalOrder(moved,moveOrderItem(extendedPedalOrder(moved),10,0));assert(positionedBoardDynamics(moved));
    assert(firstDeviceLoad(moved,defaults())==1000);
    for(int i=77;i<previousFactoryCount();++i){
        const auto r=consoleProgramSettings(i);assert(r.lanes[0].mix[enabled]==1&&r.lanes[0].board[extraMask]==0);
        assert(srvBrowser::factoryArtist(i)==srvBrowser::EricClapton);
        RigEngine e;e.prepare(48000);std::vector<float> a(4096),z(4096);float* channels[]{a.data(),z.data()};
        for(int k=0;k<4096;++k)a[k]=z[k]=.12f*std::sin(2*pi*143*k/48000);
        e.process(channels,2,4096,r);float peak=0;for(float x:a){assert(std::isfinite(x));peak=std::max(peak,std::abs(x));}assert(peak>1e-5);
    }
    // All 13 installed devices fit at supported editor sizes.
    for(int w:{1132,1232,1532})for(int h:{495,755})for(int n=1;n<=13;++n){
        auto b=srvPedal::board(w,h,n);srvUi::Rect area{0,0,w,h};assert(area.contains(b.area));
        for(int j=0;j<n;++j)for(int d=0;d<13;++d){
            auto slot=srvPedal::slot(b,j);auto e=srvPedal::enclosure(slot,d);assert(slot.contains(e));
            auto card=srvPedal::card(e.w,e.h,d,devices[d].count,true);
            for(int k=0;k<devices[d].count;++k)assert(card.face.contains(card.cells[k])&&card.cells[k].w>=48&&card.cells[k].h>=35);
        }
    }
    auto r=rigDefaults();r.performance[monoDI]=1;
    for(int l=0;l<4;++l){r.lanes[l]=makeLane(0,0,4,-14,0);r.lanes[l].board=combo;r.lanes[l].circuit[ampCircuit]=1;}
    RigEngine rig;rig.prepare(48000);float a[128]{},z[128]{};float* channels[]{a,z};
    auto start=std::chrono::steady_clock::now();
    for(int j=0;j<375;++j){for(int k=0;k<128;++k)a[k]=z[k]=.12f*std::sin(2*pi*143*(j*128+k)/48000);rig.process(channels,2,128,r);for(float x:a)assert(std::isfinite(x));}
    std::cout<<"Four lanes with all three new drives + boost, 1 sec at 48k: "<<std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<<" sec\n";
    std::cout<<"1716 insertion codes, 20000 permutations, standby/remove, controls, order, 18 Clapton presets, multi-lane and geometry passed.\n";
}
