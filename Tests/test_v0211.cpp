#include "../DSP/RigEngine.h"
#include "../Source/AmpPanelLayout.h"
#include "../Source/LanePanelLayout.h"
#include "../Source/StudioRoomLayout.h"
#include <cassert>
#include <iostream>
#include <vector>
using namespace srv;
using Vec=std::vector<float>;
float source(int i,double fs){return .15f*std::sin(2*pi*137*i/fs)+.04f*std::sin(2*pi*911*i/fs);}
double rms(const Vec& x){double s=0;for(size_t i=512;i<x.size();++i){assert(std::isfinite(x[i])&&std::abs(x[i])<8);s+=x[i]*x[i];}return std::sqrt(s/(x.size()-512));}
double diff(const Vec& x,const Vec& y){double s=0;for(size_t i=512;i<x.size();++i)s+=std::abs(x[i]-y[i]);return s/(x.size()-512);}
RigSettings setup(int amp,int cab){
    auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-9;r.performance[monoDI]=1;
    auto& l=r.lanes[0];l=makeLane(0,0,7.5f,-9,0);
    l.circuit[eraAmp]=0;l.circuit[hendrixAmp]=float(amp);
    l.cabExtra[hendrixCabA]=float(cab);l.board=boardDefaults();
    l.board[modularBoard]=l.board[boardLayout]=1;l.board[boardMask]=0;
    l.tone[reverb]=0;l.fx[reverbOn]=l.fx[delayOn]=l.fx[tremOn]=0;return r;
}
Vec render(const RigSettings& r,double fs,int n=8192,bool silent=false){
    RigEngine e;e.prepare(float(fs));Vec x(n),y(n);for(int i=0;i<n;++i)x[i]=y[i]=silent?0:source(i,fs);
    for(int i=0;i<n;i+=128){float* p[]{x.data()+i,y.data()+i};e.process(p,2,std::min(n-i,128),r);}return x;
}
Vec renderPedal(BoardValues b,double fs){
    PedalBoard p;p.prepare(float(fs*4));p.configure(b);Vec x(16384);
    for(int i=0;i<int(x.size());++i)x[i]=p.tick(source(i,fs*4));return x;
}
int main(){
    static_assert(hendrixAmp==28&&hendrixCabA==27&&eraAmp==17&&eraCabA==25);
    static_assert(nativeCabCount>=18&&vintage::ModelCount>=12&&srvAmp::ModelCount>=22);
    assert(circuitSpecs[eraAmp].max==7&&cabSpecs[eraCabA].max==6);
    assert(boardSpecs[octCircuit].def==0&&boardSpecs[siCircuit].def==0&&boardSpecs[vibeOn].def==0);
    for(double fs:{44100.,48000.,96000.,192000.}){
        Vec previous;
        for(int a=1;a<=4;++a){
            auto r=setup(a,1);assert(vintageConfig(r.lanes[0].circuit).model==a+7);
            auto x=render(r,fs);assert(rms(x)>1e-5&&rms(x)<1);
            if(!previous.empty())assert(diff(x,previous)>1e-5);previous=x;
            auto high=r;high.lanes[0].tone[treble]=9;assert(diff(x,render(high,fs))>1e-6);
            auto zero=render(r,fs,16384,true);assert(rms(zero)<.001);
            assert(srvAmp::uiModel(0,false,false,false,a+7)==srvAmp::Bluesbreaker+a+7);
            std::cout<<fs<<" "<<vintage::name(a+7)<<" RMS "<<rms(x)<<" silent RMS "<<rms(zero)<<"\n";
        }
        auto r=setup(3,1);auto base=render(r,fs);
        for(int c=1;c<=5;++c){
            r.lanes[0].cabExtra[hendrixCabA]=float(c);assert(nativeCabModel(r.lanes[0].cabExtra,false,0)==12+c);
            assert(srvRoom::cabinet(c+12).model==c+12&&srvRoom::cabinet(c+12).photo);
            auto x=render(r,fs);assert(rms(x)>1e-5);if(c>1)assert(diff(base,x)>1e-6);
            r.lanes[0].cabExtra[hendrixCabB]=float(c);assert(nativeCabModel(r.lanes[0].cabExtra,true,0)==12+c);
        }
        auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;b[boardMask]=0;
        auto clean=renderPedal(b,fs);auto bypass=b;bypass[vibeDepth]=100;assert(clean==renderPedal(bypass,fs));
        for(int d:{3,5}){
            auto p=b;p[boardMask]=float(1<<d);p[devices[d].on]=1;
            auto old=renderPedal(p,fs);p[d==3?octCircuit:siCircuit]=1;
            auto newTone=renderPedal(p,fs);assert(rms(newTone)>1e-5&&diff(old,newTone)>1e-4);
            auto dup=b;dup[duplicateMask]=float(1<<d);dup[duplicateParamMap[devices[d].on]]=1;
            dup[d==3?copy_octCircuit:copy_siCircuit]=1;auto dupTone=renderPedal(dup,fs);
            assert(rms(dupTone)>1e-5&&diff(clean,dupTone)>1e-4);
        }
        auto v=b;v[vibeOn]=1;v[vibeRate]=3;v[vibeDepth]=90;auto chorus=renderPedal(v,fs);
        v[vibeMode]=1;auto vibrato=renderPedal(v,fs);
        assert(diff(clean,chorus)>1e-4&&diff(chorus,vibrato)>1e-4);
    }
    auto four=setup(1,1);for(int l=1;l<4;++l)four.lanes[l]=setup(l+1,l+1).lanes[0];
    auto x=render(four,48000);assert(rms(x)>1e-5);
    std::cout<<"Four revision amplifiers, five cabinets, duplicate pedal variants and optical modes: all rates passed.\n";
}
