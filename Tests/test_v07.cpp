#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <set>
#include <vector>
using namespace srv;
static double rms(const std::vector<float>& a){
    double z=0;for(size_t i=a.size()/2;i<a.size();++i){assert(std::isfinite(a[i]));z+=double(a[i])*a[i];}
    return std::sqrt(z/(a.size()-a.size()/2));
}
static double difference(const std::vector<float>& a,const std::vector<float>& b){
    double m=0;assert(a.size()==b.size());for(size_t i=0;i<a.size();++i){assert(std::isfinite(a[i])&&std::isfinite(b[i]));m=std::max(m,std::abs(double(a[i])-b[i]));}return m;
}
static double filterResponse(int high,int low,double freq,double fs=192000){
    sss002::FilterNetwork f;f.prepare();f.configure(fs,high,low);
    double z=0;int n=int(fs*.15);
    for(int i=0;i<n;++i){double y=f.tick(std::sin(2*circuit::pi*freq*i/fs));assert(std::isfinite(y));if(i>=n/2)z+=y*y;}
    return std::sqrt(z/(n-n/2));
}
static LaneSettings voice(){
    auto l=makeLane(5,6,5.5f,-8,0);
    l.circuit[sss002Mode]=1;
    l.tone[master]=7;l.tone[bass]=5;l.tone[mid]=5;l.tone[treble]=5;
    l.tone[pedal]=0;l.tone[gate]=l.tone[compression]=l.tone[blend]=0;
    l.tone[reverb]=l.tone[delay]=l.tone[rotary]=l.tone[tremolo]=0;
    return l;
}
static std::vector<float> render(LaneSettings l,int sr=48000,int block=127,float amplitude=.12f){
    Engine e;e.prepare(sr);EngineOptions o;o.sss=sssConfig(l.circuit,int(l.tone[ampModel]));o.fx=&l.fx;
    std::vector<float> a(size_t(sr/6));
    for(size_t i=0;i<a.size();++i)a[i]=amplitude*(std::sin(2*pi*143*i/sr)+.3f*std::sin(2*pi*1937*i/sr));
    for(int i=0;i<int(a.size());i+=block){float* p[]{a.data()+i};e.process(p,1,std::min(block,int(a.size())-i),l.tone,o);}
    for(float x:a)assert(std::isfinite(x)&&std::abs(x)<=1);
    return a;
}
int main(){
    static_assert(sss002Mode==4,"Legacy circuit indices must be unchanged");
    assert(specs[ampModel].max==7&&historicalProgramCount()==75&&srvProgramCount()==77);
    std::set<std::string> ids;
    for(int l=0;l<laneCount;++l){assert(circuitDefaults()[sss002Mode]==0);
        for(size_t i=sss002Mode;i<bbMode;++i)assert(ids.insert(circuitId(l,i)).second);}
    assert(ids.size()==28);

    // Every detent has a distinct measured transfer response. The high
    // branch changes upper-frequency response, the low ladder changes bass.
    double hf[7],lf[7];
    for(int i=0;i<7;++i){hf[i]=filterResponse(i,2,4000);lf[i]=filterResponse(3,i,120);
        assert(hf[i]>0&&hf[i]<1&&lf[i]>0&&lf[i]<1);
        for(int j=0;j<i;++j){assert(std::abs(hf[i]-hf[j])>1e-5);assert(std::abs(lf[i]-lf[j])>1e-5);}
        std::cout<<"Detent "<<i+1<<": high at 4k "<<hf[i]<<", low at 120 "<<lf[i]<<"\n";
    }
    auto l=voice();auto a=render(l);std::cout<<"#002 RMS "<<rms(a)<<"\n";assert(rms(a)>.025&&rms(a)<.7);
    auto legacy=l;legacy.circuit[sss002Mode]=0;assert(difference(a,render(legacy))>.003);
    for(auto p:{sssJazz,sssBright,sssDeep,sssAccent,sssHigh,sssLow}){
        auto b=l;b.circuit[p]=p==sssHigh||p==sssLow?6:1;
        double d=difference(a,render(b));std::cout<<circuitSpecs[p].name<<" delta "<<d<<"\n";assert(d>1e-5);
    }
    for(auto p:{drive,master,bass,mid,treble,presence,sag,bias}){
        auto b=l;b.tone[p]=p==sag||p==bias?100:9;
        double d=difference(a,render(b));std::cout<<specs[p].name<<" delta "<<d<<"\n";assert(d>1e-5);
    }
    auto b=l;b.tone[blend]=100;assert(difference(a,render(b))==0);
    assert(difference(a,render(l,48000,256))==0);
    for(int sr:{44100,48000,96000,192000}){
        for(int sw=0;sw<7;++sw){auto q=l;q.circuit[sssHigh]=sw;q.circuit[sssLow]=6-sw;auto y=render(q,sr,127,.35f);assert(rms(y)>1e-5);}
        std::cout<<"Stable at "<<sr<<" Hz\n";
    }
    // Stress live control changes and silence, including invalid supplied
    // values (as can occur in malformed automation/project data).
    {
        Engine amp; amp.prepare(48000);EngineOptions o;std::array<float,137> v{};
        float* p[]{v.data()};auto q=l;
        for(int k=0;k<100;++k){
            for(size_t i=0;i<v.size();++i)v[i]=.35f*std::sin(float(k*v.size()+i)*.09f);
            q.circuit[sssHigh]=float(k%7);q.circuit[sssLow]=float((k/7)%7);
            q.circuit[sssBright]=float(k%2);q.circuit[sssJazz]=float((k/2)%2);
            q.circuit[sssAccent]=float((k/3)%2);q.circuit[sssDeep]=float((k/4)%2);
            q.tone[drive]=float(k%11);q.tone[treble]=float((k/3)%11);
            o.sss=sssConfig(q.circuit,5);amp.process(p,1,int(v.size()),q.tone,o);
            for(float sample:v)assert(std::isfinite(sample)&&std::abs(sample)<=1);
        }
        q.circuit[sssHigh]=std::numeric_limits<float>::quiet_NaN();
        assert(sssConfig(q.circuit,5).high==3);
        amp.prepare(48000);v.fill(0);o.sss=sssConfig(q.circuit,5);
        amp.process(p,1,int(v.size()),q.tone,o);
        for(float sample:v)assert(std::abs(sample)<1e-7);
    }
    // Lane-selective processing with independent output stems.
    auto cfg=rigDefaults();cfg.main[rigMode]=1;cfg.main[frontOn]=0;cfg.performance[monoDI]=1;
    for(auto& lane:cfg.lanes){lane=l;lane.cabExtra[laneRoute]=2;}
    for(int lane=0;lane<laneCount;++lane){cfg.lanes[lane].circuit[sssLow]=lane+1;cfg.lanes[lane].circuit[sssHigh]=lane+1;}
    constexpr int n=4096;
    using Stems=std::array<std::array<std::vector<float>,2>,laneCount>;
    auto rig=[&](const RigSettings& s){
        RigEngine e;e.prepare(48000);Stems out;
        for(auto& v:out)for(auto& ch:v)ch.resize(n);
        std::vector<float> x(n),y(n);
        for(int i=0;i<n;++i)x[i]=y[i]=.12f*std::sin(i*.039f)+.04f*std::sin(i*.33f);
        for(int i=0;i<n;i+=128){float* p[]{x.data()+i,y.data()+i};StemOutputs stems{};
            for(int k=0;k<laneCount;++k)stems[k]={out[k][0].data()+i,out[k][1].data()+i};
            e.process(p,2,128,s,nullptr,&stems);}
        return out;
    };
    auto first=rig(cfg);auto changed=cfg;changed.lanes[2].circuit[sssBright]=1;auto second=rig(changed);
    for(int k=0;k<laneCount;++k)for(int ch=0;ch<2;++ch){
        assert(rms(first[k][ch])>1e-5);double d=difference(first[k][ch],second[k][ch]);assert(k==2?d>1e-5:d==0);}
    for(int k=1;k<laneCount;++k)assert(difference(first[0][0],first[k][0])>1e-5);
    // A continuously running four-amp stress trial (mono core, stereo out).
    RigEngine engine;engine.prepare(48000);for(auto& ln:cfg.lanes)ln.tone[cabModel]=2;
    constexpr int block=256,blocks=375;std::array<float,block> x{},y{};float* p[]{x.data(),y.data()};
    auto start=std::chrono::steady_clock::now();double worst=0;
    for(int k=0;k<blocks;++k){
        for(int i=0;i<block;++i)x[i]=y[i]=.1f*std::sin((k*block+i)*.03f);
        auto t=std::chrono::steady_clock::now();engine.process(p,2,block,cfg);
        worst=std::max(worst,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());
        for(float sample:x)assert(std::isfinite(sample)&&std::abs(sample)<=1);
    }
    double elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"Four #002 lanes 2s audio: "<<elapsed<<"s, "<<100*elapsed/2<<"% realtime, worst block "<<worst<<" ms\n";
    std::cout<<"#002 independent controls, legacy compatibility, stem isolation, and audio-rate stability passed\n";
}
