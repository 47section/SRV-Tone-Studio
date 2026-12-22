#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
#include <numeric>

using namespace srv;
static std::vector<float> renderBoard(const BoardValues& b,int rate=48000){
    Engine e;e.prepare(rate);EngineOptions opt;opt.board=&b;opt.pedalsOnly=true;opt.rawOutput=true;
    auto v=defaults();v[input]=v[output]=0;std::vector<float> x(12000);
    for(size_t i=0;i<x.size();++i)x[i]=float((.06+.32*(i%2400)/2400.)*std::sin(i*.045)+.03*std::sin(i*.21));
    for(size_t i=0;i<x.size();i+=127){float* p[]{x.data()+i};e.process(p,1,int(std::min<size_t>(127,x.size()-i)),v,opt);}
    return x;
}
static double delta(const std::vector<float>& a,const std::vector<float>& b){
    double energy=0;for(size_t i=0;i<a.size();++i){assert(std::isfinite(a[i])&&std::isfinite(b[i]));energy+=std::abs(a[i]-b[i]);}return energy/a.size();
}
static std::vector<float> renderLegacyFX(FxValues f){
    Engine e;e.prepare(48000);EngineOptions o;o.fx=&f;auto v=defaults();
    v[tremolo]=75;v[delay]=60;v[delayTime]=50;v[reverb]=50;v[rotary]=25;v[output]=0;
    std::vector<float> x(16000);for(size_t i=0;i<x.size();++i)x[i]=.19f*std::sin(i*.023f)+.03f*std::sin(i*.13f);
    for(size_t i=0;i<x.size();i+=128){float* p[]{x.data()+i};e.process(p,1,int(std::min<size_t>(128,x.size()-i)),v,o);}return x;
}
int main(){
    // Complete factoradic range: exact spot checks and dense coverage without
    // allocating a multi-million-element set.
    for(int i=0;i<fullOrderCount;i+=29)assert(encodeFullPedalOrder(decodeFullPedalOrder(i))==i);
    assert(encodeFullPedalOrder(decodeFullPedalOrder(fullOrderCount-1))==fullOrderCount-1);
    auto b=boardDefaults();b[modularBoard]=1;b[boardLayout]=1;b[boardMask]=1023;
    assert(activePedalMask(b)==0);b[gateOn]=b[compOn]=b[geOn]=b[boostOn]=1;
    assert(activePedalMask(b)==((1<<0)|(1<<1)|(1<<4)|(1<<8)));
    b[compOn]=0;assert(!(activePedalMask(b)&2));b[compOn]=1;b[boardMask]=float(1023&~(1<<4));
    assert(!(activePedalMask(b)&(1<<4)));b[boardMask]=1023;
    b[gateThresh]=75;b[compAmount]=75;b[boostLevel]=12;b[geFuzz]=7;
    auto original=fullPedalOrder(b);auto unchanged=b;setFullPedalOrder(unchanged,original);assert(!freeDynamics(unchanged));
    assert(delta(renderBoard(b),renderBoard(unchanged))==0.);
    auto moved=b;auto order=moveOrderItem(original,0,8);setFullPedalOrder(moved,order);
    assert(freeDynamics(moved)&&fullPedalOrder(moved)==order);
    auto moved2=moved;auto order2=moveOrderItem(order,1,4);setFullPedalOrder(moved2,order2);
    assert(freeDynamics(moved2)&&fullPedalOrder(moved2)==order2);
    for(int sr:{44100,48000,96000,192000}){
        auto a=renderBoard(b,sr),x=renderBoard(moved,sr),y=renderBoard(moved2,sr);
        auto d=delta(a,x),d2=delta(x,y);std::cout<<sr<<" Hz: movable dynamics deltas "<<d<<" / "<<d2<<"\n";
        assert(d>1e-5&&d2>1e-5);
    }
    auto f=fxDefaults();auto t=defaults();t[tremolo]=0;t[delay]=0;t[reverb]=35;
    assert(activeEffectMask(f,t)==4);f[reverbOn]=0;assert(activeEffectMask(f,t)==0);
    t[delay]=25;assert(activeEffectMask(f,t)==2);f[fxMask]=5;assert(activeEffectMask(f,t)==0);
    f=fxDefaults();f[fxSequence]=5;
    auto prior=f;prior[fxSequence]=0;
    assert(delta(renderLegacyFX(f),renderLegacyFX(prior))==0);
    f[fxLegacyOrder]=1;const auto fd=delta(renderLegacyFX(f),renderLegacyFX(prior));
    std::cout<<"Legacy explicit rack reorder delta "<<fd<<"\n";assert(fd>1e-5);
    int independent=0,legacyActive=0;
    for(int i=0;i<programCount();++i){
        auto r=programSettings(i);auto old=originalProgramSettings(i);
        if(r.main[frontOn]<.5f){assert(r.frontBoard[modularBoard]>.5f&&activePedalMask(r.frontBoard)==0);++independent;}
        else {assert(r.frontBoard==old.frontBoard);++legacyActive;}
    }
    assert(srvProgramCount()==77&&independent>0&&legacyActive>0);
    std::cout<<"All reorder/mask/compatibility checks passed; "<<independent<<" empty global independent presets, "<<legacyActive<<" active front chains preserved.\n";
}
