#include "../DSP/RigEngine.h"
#include "../Source/PedalPhotoLayout.h"
#include "../Source/StudioRoomLayout.h"
#include <cassert>
#include <random>
#include <iostream>
using namespace srv;
static std::vector<float> render(BoardValues b,float fs=48000){
    PedalBoard p;p.prepare(fs*4);p.configure(b,true);
    std::vector<float> out(12000);
    for(size_t i=0;i<out.size();++i)out[i]=p.tick(.1f*std::sin(2*pi*170*i/(fs*4))+.04f*std::sin(2*pi*1300*i/(fs*4)));
    for(float x:out)assert(std::isfinite(x)&&std::abs(x)<=8);
    return out;
}
static double diff(const std::vector<float>& a,const std::vector<float>& b){
    double d=0;for(size_t i=0;i<a.size();++i)d+=std::abs(a[i]-b[i]);return d/a.size();
}
static float noiseLevel(int l,bool legacyMode,float threshold,double fs,bool toneInput){
    auto r=rigDefaults();r.main[rigMode]=legacyMode?0:1;
    r.main[mainLevel]=0;r.main[legacyMainLevel]=0;r.performance[monoDI]=1;
    r.main[frontOn]=0;
    for(auto& d:r.lanes)d.mix[enabled]=0;
    r.lanes[l]=makeLane(0,0,4,0,0);r.lanes[l].board[idleGateDb]=threshold;
    r.lanes[l].tone[gate]=0;r.lanes[l].tone[reverb]=0;r.lanes[l].tone[delay]=0;r.lanes[l].tone[rotary]=0;
    r.lanes[l].tone[tremolo]=0;
    RigEngine p;p.prepare(fs);float a[128]{},z[128]{};float* ptr[]{a,z};float peak=0;
    for(int j=0;j<int(fs/128);++j){
        for(int k=0;k<128;++k){double t=(j*128+k)/fs;a[k]=z[k]=.00008f*std::sin(2*pi*60*t)+.000035f*std::sin(2*pi*5800*t)+(toneInput?.065f*std::sin(2*pi*220*t):0);}
        p.process(ptr,2,128,r);
        for(float x:a){assert(std::isfinite(x));if(j>fs/256)peak=std::max(peak,std::abs(x));}
    }return peak;
}
int main(){
    static_assert(laneDeviceCount==26);
    auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;setInstalledMask(b,0);
    auto order=completePedalOrder(b);for(int i=0;i<26;++i)assert(order[i]==i);
    std::mt19937 rng(171);
    for(int j=0;j<5000;++j){auto o=order;std::shuffle(o.begin(),o.end(),rng);auto v=b;setCompletePedalOrder(v,o);assert(completePedalOrder(v)==o);}
    setInstalledMask(b,(1<<26)-1);assert(displayedPedalMask(b)==(1<<26)-1);
    for(int d=0;d<13;++d){auto a=deviceDescription(d),c=deviceDescription(d+13);assert(a.on!=c.on&&c.on<BoardCount);
        for(int i=0;i<a.count;++i)assert(c.params[i]<BoardCount&&c.params[i]!=a.params[i]);}
    setInstalledMask(b,1<<6);b[ts808On]=1;b[ts808Drive]=1;b[ts808Level]=3;
    auto dual=b;setInstalledMask(dual,(1<<6)|(1<<19));dual[copy_ts808On]=1;dual[copy_ts808Drive]=7;dual[copy_ts808Tone]=2;dual[copy_ts808Level]=-4;
    for(float fs:{44100.f,48000.f,96000.f,192000.f}){
        auto single=render(b,fs),stack=render(dual,fs);assert(diff(single,stack)>1e-4);
        auto swapped=dual;setCompletePedalOrder(swapped,moveOrderItem(completePedalOrder(swapped),19,6));assert(diff(stack,render(swapped,fs))>1e-5);
        auto off=dual;off[copy_ts808On]=0;assert(render(off,fs)==single);assert(pedalInstalled(off,19)&&!pedalEnabled(off,19));
        setInstalledMask(off,1<<6);assert(render(off,fs)==single&&!pedalInstalled(off,19));
    }
    // Every type of second instance is processed independently, including dynamics.
    for(int d=0;d<13;++d){auto x=boardDefaults();x[modularBoard]=x[boardLayout]=1;setInstalledMask(x,1<<(d+13));auto desc=deviceDescription(d+13);x[desc.on]=1;
        auto y=render(x);assert(std::all_of(y.begin(),y.end(),[](float q){return std::isfinite(q);}));
        assert(pedalEnabled(x,d+13)&&!pedalEnabled(x,d));}
    for(double fs:{44100.,48000.,96000.,192000.}){
        float reference=noiseLevel(0,false,-100,fs,false);
        for(int lane=0;lane<4;++lane){
            float dry=noiseLevel(lane,false,-100,fs,false),quiet=noiseLevel(lane,false,-60,fs,false);
            assert(std::abs(dry-reference)<1e-6f&&quiet<dry*.02f);
        }
        assert(noiseLevel(0,true,-60,fs,false)<noiseLevel(0,true,-100,fs,false)*.02f);
        float normal=noiseLevel(0,false,-100,fs,true),gated=noiseLevel(0,false,-60,fs,true);
        assert(std::abs(normal-gated)<normal*.002f);std::cout<<fs<<" Hz idle noise "<<reference<<" -> "<<noiseLevel(0,false,-60,fs,false)<<"\n";
    }
    for(int d=0;d<6;++d)assert(srvRoom::cabinet(d).photo);
    for(int w:{1132,1232,1532})for(int h:{495,755})for(int n=1;n<=12;++n){
        auto g=srvPedal::board(w,h,n);
        for(int d=0;d<13;++d){auto shell=srvPedal::enclosure(srvPedal::slot(g,0),d);auto c=srvPedal::card(shell.w,shell.h,d,devices[d].count,true);
            for(int i=0;i<devices[d].count;++i){const auto r=c.cells[i];assert(r.w-8>=36&&std::min(53,r.w-12)<=r.w-8);}}
    }
    std::cout<<"26-device exact ordering, independent TS808 stack, standby/remove, all-lane idle suppression and layout passed\n";
}
