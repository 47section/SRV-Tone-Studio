#include "../DSP/RigEngine.h"
#include "../Source/AmpPanelLayout.h"
#include "../Source/StudioRoomLayout.h"
#include <cassert>
#include <iostream>
#include <vector>
using namespace srv;
using Vec=std::vector<float>;
Vec render(vintage::Config c,double fs,double bass=.5,double treble=.5,bool silent=false){
    vintage::Amp a;a.prepare(fs*4);a.configure(c,bass,.5,treble);
    Vec x(16384);
    for(int i=0;i<int(x.size());++i){
        double t=i/(fs*4);
        x[i]=a.tick(silent?0.f:float(.17*std::sin(2*pi*217*t)+.055*std::sin(2*pi*1851*t)),.8,.8,.5,.5,.5);
        assert(std::isfinite(x[i])&&std::abs(x[i])<=2);
    }
    return x;
}
double diff(const Vec& a,const Vec& b){double q=0;for(size_t i=1024;i<a.size();++i)q+=std::abs(a[i]-b[i]);return q/(a.size()-1024);}
double rms(const Vec& a){double q=0;for(size_t i=1024;i<a.size();++i)q+=a[i]*a[i];return std::sqrt(q/(a.size()-1024));}
int main(){
    static_assert(midCenturyAmp==29&&midCenturyCabA==29&&vintage::Filmosound385==12&&vintage::Silvertone1484==13);
    for(int a=1;a<=2;++a){
        auto v=circuitDefaults();v[midCenturyAmp]=float(a);assert(effectiveVintageModel(v)==11+a);
        auto c=cabDefaults();c[midCenturyCabA]=c[midCenturyCabB]=float(a);
        assert(nativeCabModel(c,false,0)==17+a&&nativeCabModel(c,true,0)==17+a);
        assert(srvRoom::cabinet(17+a).model==17+a&&srvRoom::cabinet(17+a).photo);
        const int model=srvAmp::uiModel(0,false,false,false,11+a);assert(model==21+a);
        for(int w:{1132,1332,1532})for(int h:{467,592,717}){
            auto g=srvAmp::geometry(w,h,model,a==1?0:2);
            assert((srvUi::Rect{0,0,w,h}.contains(g.outer)));
            assert(g.plate.contains(g.knobs)&&g.plate.contains(g.power)&&g.plate.contains(g.name)&&g.plate.contains(g.switches));
            for(int k=0;k<(a==1?2:9);++k){auto cell=srvAmp::knobGeometry(g,model,a==1?2:9,k);assert(g.knobs.contains(cell.slider)&&g.knobs.contains(cell.label));}
        }
        for(double fs:{44100.,48000.,96000.,192000.}){
            auto cfg=vintageConfig(v);auto x=render(cfg,fs);double level=rms(x);
            assert(level>1e-5&&level<1.);
            assert(rms(render(cfg,fs,.5,.5,true))<.001);
            auto y=cfg;
            if(a==1){y.filmoTone=0;auto lo=render(y,fs);y.filmoTone=1;assert(diff(lo,render(y,fs))>1e-4);}
            else {y.silverChannel=1;y.silverVol=.9;y.silverBass=.2;y.silverTreble=.9;auto ch2=render(y,fs);assert(diff(x,ch2)>1e-4);y.silverDepth=.9;y.silverReverb=.8;assert(diff(ch2,render(y,fs))>1e-4);}
            std::cout<<vintage::name(cfg.model)<<" "<<fs<<" Hz RMS "<<level<<"\n";
        }
    }
    // Run the new amp and both new cab selectors through the full rig, not only standalone stages.
    for(int a=1;a<=2;++a){
        auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-9;r.performance[monoDI]=1;
        auto& l=r.lanes[0];l=makeLane(0,0,7.5f,-9,0);l.circuit[midCenturyAmp]=float(a);
        l.cabExtra[midCenturyCabA]=l.cabExtra[midCenturyCabB]=float(a);l.cabExtra[cabMode]=1;
        l.board=boardDefaults();l.board[modularBoard]=l.board[boardLayout]=1;l.board[boardMask]=0;
        l.fx[reverbOn]=l.fx[delayOn]=l.fx[tremOn]=0;l.tone[reverb]=0;
        auto run=[&](RigSettings q){RigEngine e;e.prepare(48000);Vec x(8192),y(8192);
            for(int i=0;i<int(x.size());++i)x[i]=y[i]=float(.18*std::sin(2*pi*217*i/48000.)+.05*std::sin(2*pi*1851*i/48000.));
            for(int i=0;i<int(x.size());i+=128){float* p[]{x.data()+i,y.data()+i};e.process(p,2,128,q);}
            for(auto f:x)assert(std::isfinite(f)&&std::abs(f)<8);
            return x;};
        const auto x=run(r);assert(rms(x)>1e-5);l.cabExtra[midCenturyCabA]=l.cabExtra[midCenturyCabB]=float(3-a);
        assert(diff(x,run(r))>1e-6);
    }
    // Real AB763 parameter configurations are still independently selectable.
    for(int a:{0,1,6}){
        auto v=circuitDefaults();assert(!ampConfig(v,a).use);
        v[ampCircuit]=1;assert(ampConfig(v,a).use);
        v[ampChannel]=0;v[ampBright]=0;v[ampInput]=1;
        auto c=ampConfig(v,a);assert(c.use&&c.normal&&!c.bright&&c.lowInput);
    }
}
