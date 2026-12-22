#include "../DSP/RigParameters.h"
#include "../Source/RotaryViewLayout.h"
#include <iostream>
#include <cassert>
#include <set>
#include <vector>
using namespace srv;
using Frames=std::vector<std::array<float,2>>;
static Frames render(RotarySettings s,float fs,bool silent=false,bool change=false){
    RotaryCabinet cab;cab.prepare(fs);cab.configure(s);
    Frames data(size_t(fs*.28f));
    for(size_t i=0;i<data.size();++i){
        float t=float(i)/fs;
        float x=silent?0.f:.20f*std::sin(2*3.14159265359f*240*t)+.1f*std::sin(2*3.14159265359f*1600*t)+.05f*std::sin(2*3.14159265359f*4800*t);
        if(change&&i==data.size()/2){s.micType=2;s.hornMicType=3;s.separateMics=true;s.hornPan=.8f;s.hornAzimuth=130;cab.configure(s);}
        cab.advance();
        for(int ch=0;ch<2;++ch){auto v=cab.tick(x,ch);assert(std::isfinite(v.stationary)&&std::isfinite(v.rotor));assert(std::abs(v.rotor)<1.f);if(silent)assert(v.stationary==0.f&&v.rotor==0.f);data[i][ch]=v.stationary+v.rotor;}
    }
    return data;
}
static double diff(const Frames& a,const Frames& b){assert(a.size()==b.size());double ss=0;for(size_t i=0;i<a.size();++i)for(int ch=0;ch<2;++ch){double d=a[i][ch]-b[i][ch];ss+=d*d;}return std::sqrt(ss/(a.size()*2));}
int main(){
    assert(rotaryMicType==38&&CircuitCount==53&&programCount()==157);
    std::set<std::string> ids;
    for(int l=0;l<laneCount;++l)for(size_t i=0;i<CircuitCount;++i)assert(ids.insert(circuitId(l,i)).second);
    for(int n=0;n<programCount();++n)for(const auto& l:consoleProgramSettings(n).lanes){assert(l.circuit[rotaryMicType]==0&&l.circuit[rotaryMicMode]==0&&l.circuit[rotaryHornMicType]==0);}
    auto lane=consoleProgramSettings(0).lanes[0];lane.circuit[rotaryMicType]=2;lane.circuit[rotaryMicMode]=1;lane.circuit[rotaryHornMicType]=3;lane.circuit[rotaryHornPan]=80;
    auto r=rotarySettings(lane);assert(r.micType==2&&r.separateMics&&r.hornMicType==3&&std::abs(r.hornPan-.8f)<1e-5f);
    int checks=0;
    for(float fs:{44100.f,48000.f,96000.f,192000.f}){
        RotarySettings s;s.route=RotaryRoute::Only;s.speed=MotorMode::Slow;
        for(int model:{1,2}){
            s.model=model;s.micType=0;s.separateMics=false;
            auto orig=render(s,fs);std::array<Frames,3> profiles;
            for(int mic=1;mic<=3;++mic){s.micType=mic;profiles[mic-1]=render(s,fs);assert(diff(orig,profiles[mic-1])>1e-4);render(s,fs,true);++checks;}
            for(int i=0;i<3;++i)for(int j=0;j<i;++j)assert(diff(profiles[i],profiles[j])>1e-4);
            s.micType=0;s.hornMicType=3;s.hornHeight=.1f;s.hornDistance=1.2f;s.hornLevelDb=-30;s.drumPan=-.8f;s.hornPan=.8f;s.hornAzimuth=100;
            assert(orig==render(s,fs)); // independent-only parameters ignored in shared mode
            s.separateMics=true;
            if(model==1)assert(orig==render(s,fs));
            else {
                auto standard=s;standard.hornMicType=0;standard.hornHeight=.5f;standard.hornDistance=.35f;standard.hornLevelDb=0;standard.hornPan=standard.drumPan=0;standard.hornAzimuth=0;
                auto ref=render(standard,fs);
                auto verify=[&](auto tweak){auto x=standard;tweak(x);assert(diff(ref,render(x,fs))>1e-4);++checks;};
                verify([](auto& x){x.hornMicType=2;});verify([](auto& x){x.hornAzimuth=120;});verify([](auto& x){x.hornHeight=.15f;});
                verify([](auto& x){x.hornDistance=1.4f;});verify([](auto& x){x.hornLevelDb=-24;});verify([](auto& x){x.drumLevelDb=-24;});
                verify([](auto& x){x.hornPan=.85f;});verify([](auto& x){x.drumPan=-.85f;});verify([](auto& x){x.azimuth=100;});verify([](auto& x){x.height=.9f;});verify([](auto& x){x.distance=1.1f;});
                render(standard,fs,true);render(standard,fs,false,true);
            }
        }
        s.model=0;s.micType=0;s.separateMics=false;auto original=render(s,fs);s.micType=3;s.separateMics=true;assert(original==render(s,fs));
        s.route=RotaryRoute::Off;auto off=render(s,fs);s.model=2;s.separateMics=true;assert(off==render(s,fs));
    }
    for(int slot:{-1,0,1})for(float az:{-180.f,-90.f,0.f,90.f,180.f})for(float h:{0.f,25.f,50.f,75.f,100.f}){
        auto p=srvRotaryUi::micFor(az,h,slot);auto q=srvRotaryUi::micValuesFor(p,slot);assert(std::abs(q.x-az)<.001f&&std::abs(q.y-h)<.001f);
    }
    assert(srvRotaryUi::micFor(0,100,0).y>srvRotaryUi::micFor(0,0,1).y);
    std::cout<<checks<<" independent microphone audio comparisons across four rates; original/bypass/shared compatibility; 75 rotary drag inverses; unique circuit IDs.\n";
}
