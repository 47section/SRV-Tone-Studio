#include "../DSP/RigEngine.h"
#include "../Source/AmpPanelLayout.h"
#include "../Source/StudioRoomLayout.h"
#include <cassert>
#include <iostream>
#include <chrono>
#include <numeric>
using namespace srv;
using Vec=std::vector<float>;
static float wave(int i,double fs){return .12f*std::sin(2*pi*137*i/fs)+.035f*std::sin(2*pi*911*i/fs);}
static double rms(const Vec& a,size_t start=512){double s=0;for(size_t i=start;i<a.size();++i){assert(std::isfinite(a[i])&&std::abs(a[i])<12);s+=a[i]*a[i];}return std::sqrt(s/(a.size()-start));}
static double delta(const Vec&a,const Vec&b,size_t start=512){double d=0;for(size_t i=start;i<a.size();++i)d+=std::abs(a[i]-b[i]);return d/(a.size()-start);}
static Vec render(RigSettings r,double fs,int n=8192){
    RigEngine e;e.prepare(float(fs));Vec x(n),y(n);
    for(int i=0;i<n;++i)x[i]=y[i]=wave(i,fs);
    for(int i=0;i<n;i+=128){float* p[]{x.data()+i,y.data()+i};e.process(p,2,std::min(n-i,128),r);}
    assert(rms(y)>1e-6);return x;
}
static RigSettings setup(int amp,int cab){
    auto r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-9;r.performance[monoDI]=1;
    auto& l=r.lanes[0];l=makeLane(0,0,7.5f,-9,0);l.circuit[eraAmp]=float(amp);
    if(cab>=7)l.cabExtra[eraCabA]=float(cab-6);else l.tone[cabModel]=float(cab);
    l.board=boardDefaults();l.board[modularBoard]=1;l.board[boardLayout]=1;l.board[boardMask]=0;
    l.tone[reverb]=0;l.fx[reverbOn]=l.fx[delayOn]=l.fx[tremOn]=0;return r;
}
static Vec pedalRender(BoardValues b,double fs){
    PedalBoard p;p.prepare(float(fs*4));p.configure(b);Vec a(16384);
    for(int i=0;i<int(a.size());++i)a[i]=p.tick(wave(i,fs*4));return a;
}
int main(){
    static_assert(eraAmp==17&&eraCabA==25&&nativeCabCount>=13);
    for(double fs:{44100.,48000.,96000.,192000.}){
        Vec last;for(int amp=1;amp<=vintage::SilverChamp;++amp){
            auto r=setup(amp,vintage::preferredCab[amp]);auto a=render(r,fs);
            double level=rms(a);std::cout<<fs<<" "<<vintage::name(amp)<<" RMS "<<level<<"\n";
            assert(level>1e-5&&level<1);
            if(!last.empty())assert(delta(last,a)>1e-5);last=a;
            assert(srvAmp::uiModel(0,false,false,false,amp)==srvAmp::Bluesbreaker+amp);
        }
        auto base=setup(vintage::Jtm100,0);auto a=render(base,fs);
        for(int cab=7;cab<13;++cab){
            auto r=base;r.lanes[0].cabExtra[eraCabA]=float(cab-6);
            auto b=render(r,fs);assert(delta(a,b)>1e-6);
            assert(srvRoom::cabinet(cab).photo&&srvRoom::cabinet(cab).model==cab);
            r.lanes[0].cabExtra[cabMode]=1;r.lanes[0].cabExtra[eraCabB]=float(cab-6);
            assert(rms(render(r,fs))>1e-5);
        }
        auto b=boardDefaults();b[modularBoard]=b[boardLayout]=1;b[boardMask]=0;
        auto dry=pedalRender(b,fs);
        for(int device:{2,4,8}){
            auto v=b;setInstalledMask(v,1<<device);v[devices[device].on]=1;
            const int n=device==2?3:device==4?2:1;
            auto id=device==2?wahCircuit:device==4?fuzzCircuit:boostCircuit;
            auto legacy=pedalRender(v,fs);Vec prev=legacy;
            for(int i=1;i<=n;++i){
                v[id]=float(i);auto y=pedalRender(v,fs);
                assert(rms(y)>1e-5&&delta(y,prev)>1e-5&&delta(y,dry)>1e-5);prev=y;
            }
            v[devices[device].on]=0;assert(pedalRender(v,fs)==dry);
            setInstalledMask(v,1<<device|1<<(device+13));v[devices[device].on]=v[deviceDescription(device+13).on]=1;
            v[deviceDescription(device+13).params[deviceDescription(device+13).count-1]]=1;
            auto both=pedalRender(v,fs);assert(rms(both)>1e-6);
            v[deviceDescription(device+13).on]=0;assert(delta(both,pedalRender(v,fs))>1e-5);
        }
        for(int model:{1,2}){
            RotaryCabinet rot;rot.prepare(float(fs));RotarySettings cfg;cfg.model=model;cfg.route=RotaryRoute::Parallel;cfg.speed=MotorMode::Slow;cfg.direct=1;cfg.amount=1;
            rot.configure(cfg);for(int i=0;i<1024;++i){rot.advance();auto z=rot.tick(wave(i,fs),0);assert(z.stationary==wave(i,fs)&&z.rotor==0);}
            cfg.direct=0;cfg.speed=MotorMode::Fast;rot.configure(cfg);
            double wet=0,diff=0;for(int i=0;i<int(fs*.5);++i){rot.advance();auto x=rot.tick(wave(i,fs),0),y=rot.tick(wave(i,fs),1);assert(std::isfinite(x.rotor)&&std::isfinite(y.rotor));wet+=std::abs(x.rotor);diff+=std::abs(x.rotor-y.rotor);}
            assert(wet>1&&diff>1&&rot.rotorHz()>.7f&&rot.rotorHz()<340.f/60);
            if(model==2)assert(rot.hornHz()>rot.rotorHz());
            cfg.speed=MotorMode::Stop;rot.configure(cfg);float speed=rot.rotorHz();
            for(int i=0;i<int(fs*.2);++i)rot.advance();assert(rot.rotorHz()<speed&&rot.rotorHz()>0);
            cfg.route=RotaryRoute::Only;rot.configure(cfg);assert(rot.tick(.2f,0).stationary==0);
        }
    }
    // Confirm actual physical control counts including the extra channel volume
    // and the idle-gate trim, at supported editor sizes.
    for(int m=srvAmp::Jtm100;m<srvAmp::Filmosound385;++m){
        const int switches=srvAmp::faceSwitchCount(m),knobs=srvAmp::faceKnobCount(m);
        int options=1;for(auto p:srvAmp::toneOrder)if(srvAmp::showToneParam(m,p)&&!srvAmp::faceKnob(m,p))++options;
        for(int w:{1200,1400,1600})for(int h:{950,1075,1200}){
            const int bw=w-68,bh=h-483;auto g=srvAmp::geometry(bw,bh,m,switches,knobs);
            assert((srvUi::Rect{0,0,bw,bh}.contains(g.outer)));
            for(int i=0;i<knobs;++i){auto x=srvAmp::knobGeometry(g,m,knobs,i);assert(g.knobs.contains(x.slider)&&(x.inlineValue?std::min(x.slider.w-x.valueW,x.slider.h):std::min(x.slider.w,x.slider.h-x.valueH))==srvAmp::dialAreaH);}
            for(int i=0;i<switches;++i)assert(g.switches.contains(srvAmp::switchCell(g.switches,switches,i)));
            for(int i=0;i<options;++i)assert(srvAmp::cell({0,0,bw,54},options,i,185).w>=140);
        }
    }
    // Per-model silence and tone controls. No generated hum/hiss is introduced.
    for(int amp=1;amp<=vintage::SilverChamp;++amp){
        auto r=setup(amp,vintage::preferredCab[amp]);auto a=render(r,48000);
        auto lower=r;lower.lanes[0].tone[master]=2;assert(delta(a,render(lower,48000))>1e-5);
        auto low=r;low.lanes[0].circuit[eraLowInput]=1;assert(delta(a,render(low,48000))>1e-5);
        if(amp!=vintage::TweedChamp){auto eq=r;eq.lanes[0].tone[treble]=1;assert(delta(a,render(eq,48000))>1e-5);}
        RigEngine silent;silent.prepare(48000);Vec x(256),y(256);float* p[]{x.data(),y.data()};
        for(int k=0;k<300;++k){std::fill(x.begin(),x.end(),0);std::fill(y.begin(),y.end(),0);silent.process(p,2,256,r);}
        float peak=0;for(float v:x)peak=std::max(peak,std::abs(v));std::cout<<vintage::name(amp)<<" settled silence peak "<<peak<<"\n";assert(peak<1e-4);
    }
    auto r=setup(vintage::Jtm100,7);for(int i=1;i<4;++i)r.lanes[i]=setup(i+2,vintage::preferredCab[i+2]).lanes[0];
    auto start=std::chrono::steady_clock::now();auto y=render(r,48000,48000);
    std::cout<<"Four modern lanes, 1 second at 48 kHz: "<<std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<<" s; RMS "<<rms(y)<<"\n";
    assert(previousFactoryCount()==112);
    for(int i=95;i<previousFactoryCount();++i){auto l=consoleProgramSettings(i).lanes[0];assert(l.circuit[eraAmp]>0);assert(rms(render(consoleProgramSettings(i),48000))>1e-5);}
    std::cout<<"Vintage amp/cab, isolated variants, duplicate bypass, rotary mix/ramp/stereo and new program tests passed.\n";
}
