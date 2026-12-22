#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include "../Source/RotaryViewLayout.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <set>
#include <vector>
using namespace srv;
struct Capture final:ExternalAmp{
    bool full=false;int calls=0;
    float tick(float x,int)noexcept override{++calls;return x*.8f;}
    bool includesCabinet()const noexcept override{return full;}
};
struct ProbeCab final:ExternalCabinet{
    double energy=0;int calls=0;
    float tick(float x,int)noexcept override{energy+=double(x)*x;++calls;return x;}
};
static double ratio(float fs,float hz,NamToneValues v){
    NamToneChannel c;c.prepare(fs);c.configure(v);double input=0,output=0;
    for(int i=0;i<int(fs*.4);++i){
        const float x=.05f*std::sin(2*pi*hz*i/fs),y=c.tick(x);
        assert(std::isfinite(y));if(i>fs*.15){input+=double(x)*x;output+=double(y)*y;}
    }
    return std::sqrt(output/input);
}
static std::vector<float> engineRender(float fs,bool nam,bool full,const NamToneValues* v,ProbeCab* probe=nullptr,bool routeFull=false){
    Engine e;e.prepare(fs);Capture cap;cap.full=full;
    ExternalLane ex;ex.amp=nam?&cap:nullptr;ex.cabinet=probe;
    auto p=defaults();p[pedal]=p[compression]=p[gate]=p[reverb]=p[delay]=p[rotary]=p[tremolo]=0;p[cabModel]=6;p[output]=0;
    auto f=fxDefaults();f[namOn]=nam?1:0;f[namCab]=routeFull?1:0;
    EngineOptions o;o.external=&ex;o.fx=&f;o.namTone=v;o.rawOutput=true;
    std::vector<float> audio(4096);for(int i=0;i<int(audio.size());++i)audio[i]=.035f*std::sin(2*pi*350*i/fs);
    for(size_t i=0;i<audio.size();i+=127){float* io[]{audio.data()+i};e.process(io,1,int(std::min(size_t(127),audio.size()-i)),p,o);}
    for(float x:audio)assert(std::isfinite(x));
    if(nam)assert(cap.calls==int(audio.size()));
    return audio;
}
static double energy(const std::vector<float>& a){double sum=0;for(float x:a)sum+=double(x)*x;return sum;}
int main(){
    std::set<std::string> ids;for(int l=0;l<laneCount;++l)for(size_t i=0;i<NamToneCount;++i){
        assert(ids.insert(namToneId(l,i)).second);assert(namToneSpecs[i].def==0);
        assert(rigDefaults().lanes[l].namTone[i]==0);
    }
    for(float fs:{44100.f,48000.f,96000.f,192000.f}){
        NamToneChannel c;c.prepare(fs);c.configure({});
        for(int i=0;i<2048;++i){float x=std::sin(i*.31f);assert(c.tick(x)==x);}
        NamToneValues vol{{6,0,0,0}},bassUp{{0,12,0,0}},middleUp{{0,0,12,0}},trebleUp{{0,0,0,12}},cut{{0,-12,0,0}};
        assert(std::abs(ratio(fs,500,vol)-std::pow(10.,6./20.))<.001);
        assert(ratio(fs,70,bassUp)>3&&ratio(fs,6000,bassUp)<1.01);
        assert(ratio(fs,750,middleUp)>3.9&&ratio(fs,70,middleUp)<1.15);
        assert(ratio(fs,6500,trebleUp)>3&&ratio(fs,70,trebleUp)<1.01);
        assert(ratio(fs,70,cut)<.35);
        // Independent filter state, finite rapid automation and exact bypass
        // again after the smoothing interval, including invalid input values.
        NamToneChannel left,right;left.prepare(fs);right.prepare(fs);left.configure({});right.configure({});
        float prior=left.tick(.05f);left.configure(vol);float now=left.tick(.05f);assert(std::abs(now-prior)<.001f);
        for(int i=0;i<int(fs*.1);++i){
            if(i%37==0)left.configure({{float(i%3)*6,-12,12,-12}});
            assert(std::isfinite(left.tick(.1f*std::sin(i*.11f))));assert(right.tick(0)==0);
        }
        left.configure({{std::numeric_limits<float>::quiet_NaN(),0,0,0}});
        for(int i=0;i<int(fs*.02);++i)left.tick(0);assert(left.tick(.25f)==.25f);
        const NamToneValues zero{};
        for(bool full:{false,true}){
            const auto a=engineRender(fs,true,full,nullptr),b=engineRender(fs,true,full,&zero),g=engineRender(fs,true,full,&vol);
            assert(a==b&&energy(a)>0);assert(energy(g)/energy(a)>3.9&&energy(g)/energy(a)<4.1);
        }
        assert(engineRender(fs,false,false,&vol)==engineRender(fs,false,false,&zero));
        ProbeCab p1,p2,p3;
        engineRender(fs,true,false,&zero,&p1);engineRender(fs,true,false,&vol,&p2);engineRender(fs,true,false,&vol,&p3,true);
        assert(p1.calls==4096&&p2.calls==4096&&p3.calls==0&&p2.energy/p1.energy>3.9);
        std::cout<<"NAM flat, response, automation, native fallback, full-rig and pre-cab EQ at "<<fs<<" Hz passed\n";
    }
    // Four independent settings must reach all four modern engines/stems.
    std::array<Capture,laneCount> captures;std::array<ExternalLane,laneCount> ex{};
    RigSettings cfg=rigDefaults();cfg.main[rigMode]=1;cfg.main[frontOn]=0;cfg.performance[monoDI]=0;
    for(int l=0;l<laneCount;++l){
        ex[l].amp=&captures[l];captures[l].full=true;
        auto& c=cfg.lanes[l];c.tone=defaults();c.tone[pedal]=c.tone[compression]=c.tone[gate]=c.tone[reverb]=c.tone[delay]=c.tone[rotary]=c.tone[tremolo]=0;
        c.tone[output]=0;c.mix[enabled]=1;c.mix[level]=-12;c.cabExtra[laneRoute]=1;c.fx[namOn]=1;c.fx[namCab]=1;c.namTone[namVolume]=-6.f*l;
    }
    RigEngine r;r.prepare(48000);constexpr int count=4096;
    std::array<std::vector<float>,2> io;for(auto& c:io){c.resize(count);for(int i=0;i<count;++i)c[i]=.03f*std::sin(i*.1f);}
    std::array<std::array<std::vector<float>,2>,laneCount> data;
    StemOutputs stems{};for(int l=0;l<laneCount;++l){for(auto& ch:data[l])ch.resize(count);stems[l]={data[l][0].data(),data[l][1].data()};}
    float* ptr[]{io[0].data(),io[1].data()};r.process(ptr,2,count,cfg,&ex,&stems);
    for(int l=0;l<laneCount;++l){assert(captures[l].calls>0&&energy(data[l][0])>0);if(l)assert(std::abs(energy(data[l-1][0])/energy(data[l][0])-std::pow(10.,.6))<.04);}
    // Source-frame geometry, phase wrap, hold when bypassed and independent indexing.
    using namespace srvRotaryUi;
    for(auto s:{upper,lower}){
        assert(s.x>=0&&s.y>=0&&s.x+s.w<=320&&s.y+s.h<=360&&s.frames%s.columns==0);
        for(int i=0;i<s.frames;++i)assert(frameIndex(float(i)*2*pi/s.frames,s.frames)==i);
        assert(frameIndex(2*pi,s.frames)==0&&frameIndex(-2*pi/s.frames,s.frames)==s.frames-1);
        assert(frameIndex(std::numeric_limits<float>::quiet_NaN(),s.frames)==0);
    }
    PhaseHold p;p.update(true,1,2);p.update(false,3,4);assert(p.drum==1&&p.horn==2);
    p.update(true,3,4);assert(p.drum==3&&p.horn==4);
    std::cout<<"Four independent NAM chains and motor-phase atlas geometry passed.\n";
}
