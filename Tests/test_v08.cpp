#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
#include <set>
#include <vector>
using namespace srv;
static double delta(const std::vector<float>& a,const std::vector<float>& b){
    assert(a.size()==b.size());double d=0;
    for(size_t i=0;i<a.size();++i){assert(std::isfinite(a[i])&&std::isfinite(b[i]));d=std::max(d,std::abs(double(a[i])-b[i]));}
    return d;
}
static std::vector<float> boardRender(BoardValues b){
    PedalBoard p;p.prepare(192000);p.configure(b);
    assert(p.signalOrder()==pedalOrder(b));
    std::vector<float> y(24000);
    for(size_t i=0;i<y.size();++i)y[i]=p.tick(.23f*std::sin(i*.041f)+.03f*std::sin(i*.177f));
    return y;
}
static std::vector<float> renderFX(LaneSettings l,int sr=48000,int block=127){
    Engine e;e.prepare(sr);RotarySettings r{};EngineOptions o;o.rotaryModel=&r;o.fx=&l.fx;o.board=&l.board;
    std::vector<float> a(size_t(sr/2));
    for(size_t i=0;i<a.size();++i)a[i]=.15f*std::sin(2*pi*143*i/sr)+.033f*std::sin(2*pi*1937*i/sr);
    for(int i=0;i<int(a.size());i+=block){float* p[]{a.data()+i};e.process(p,1,std::min(block,int(a.size())-i),l.tone,o);}
    return a;
}
int main(){
    std::set<PedalOrder> seen;
    for(int i=0;i<40320;++i){auto o=decodePedalOrder(i);assert(encodePedalOrder(o)==i&&seen.insert(o).second);}
    std::set<EffectOrder> eSeen;auto f=fxDefaults();
    for(int i=0;i<6;++i){f[fxSequence]=float(i);auto o=effectOrder(f);assert(encodeEffectOrder(o)==i&&eSeen.insert(o).second);}
    auto b=boardDefaults();b[modularBoard]=1;b[geOn]=b[boostOn]=1;b[boostLevel]=12;b[geFuzz]=7;
    auto old=boardRender(b);auto originalOrder=pedalOrder(b);
    b[boardSequence]=float(encodePedalOrder(originalOrder));b[boardMask]=float(displayedPedalMask(b));b[boardLayout]=1;
    assert(delta(old,boardRender(b))==0);
    auto changed=b;auto swapped=originalOrder;
    auto a=std::find(swapped.begin(),swapped.end(),2),z=std::find(swapped.begin(),swapped.end(),6);std::iter_swap(a,z);
    changed[boardSequence]=float(encodePedalOrder(swapped));
    double d=delta(old,boardRender(changed));std::cout<<"Fuzz/boost reorder delta "<<d<<"\n";assert(d>1e-4);
    auto removed=b,off=b;removed[boardMask]=float(int(b[boardMask])&~(1<<4));off[geOn]=0;
    assert(delta(boardRender(removed),boardRender(off))==0);
    for(int i=0;i<10;++i){auto q=boardDefaults();q[boardLayout]=1;q[boardMask]=float(1<<i);for(auto dev:devices)q[dev.on]=1;
        for(int j=0;j<10;++j)assert(pedalInstalled(q,j)==(i==j)&&pedalEnabled(q,j)==(i==j));}
    auto l=makeLane(0,0,4,-6,0);l.tone[pedal]=0;l.tone[rotary]=0;l.tone[tremolo]=75;l.tone[tremoloRate]=5;
    l.tone[delay]=65;l.tone[delayTime]=65;l.tone[feedback]=40;l.tone[reverb]=65;l.tone[reverbDecay]=55;l.fx[spaceType]=3;
    auto baseline=renderFX(l);auto noDelay=l;auto bypass=l;
    noDelay.fx[fxMask]=5;bypass.fx[delayOn]=0;
    assert(delta(renderFX(noDelay),renderFX(bypass))==0);
    for(int i=0;i<6;++i){auto q=l;q.fx[fxSequence]=float(i);auto v=renderFX(q);double diff=delta(baseline,v);std::cout<<"Effect order "<<i<<" delta "<<diff<<"\n";if(i==3||i==5)assert(diff>1e-4);}
    for(int sr:{44100,48000,96000}){auto q=l;q.fx[fxSequence]=5;assert(delta(renderFX(q,sr,127),renderFX(q,sr,256))==0);}
    // Check per-lane chain settings and global split isolation in the actual rig.
    auto cfg=rigDefaults();cfg.main[rigMode]=1;cfg.main[frontOn]=1;cfg.performance[monoDI]=1;
    cfg.frontBoard=b;for(auto& ln:cfg.lanes){ln=l;ln.board=b;ln.mix[enabled]=1;ln.cabExtra[laneRoute]=2;}
    constexpr int n=8192;
    using Stems=std::array<std::array<std::vector<float>,2>,laneCount>;
    auto rig=[&](const RigSettings& s){
        RigEngine e;e.prepare(48000);Stems out;for(auto& v:out)for(auto& ch:v)ch.resize(n);
        std::vector<float> x(n),y(n);
        for(int i=0;i<n;++i)x[i]=y[i]=.12f*std::sin(i*.039f)+.04f*std::sin(i*.33f);
        for(int i=0;i<n;i+=128){float* p[]{x.data()+i,y.data()+i};StemOutputs stems{};
            for(int k=0;k<laneCount;++k)stems[k]={out[k][0].data()+i,out[k][1].data()+i};e.process(p,2,128,s,nullptr,&stems);}
        return out;
    };
    auto start=rig(cfg);auto laneChange=cfg;laneChange.lanes[2].board=changed;laneChange.lanes[2].fx[fxSequence]=5;
    auto end=rig(laneChange);for(int k=0;k<laneCount;++k)for(int c=0;c<2;++c){double diff=delta(start[k][c],end[k][c]);assert(k==2?diff>1e-5:diff==0);}
    auto globalChange=cfg;globalChange.frontBoard=changed;auto global=rig(globalChange);
    for(int k=0;k<laneCount;++k)assert(delta(start[k][0],global[k][0])>1e-5);
    std::cout<<"40320 pedal orders, 6 effect orders, bypass/removal, legacy compatibility, Tone Lane isolation and global routing passed\n";
}
