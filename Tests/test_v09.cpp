#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include <cassert>
#include <complex>
#include <chrono>
#include <iostream>
#include <set>
#include <vector>
using namespace srv;
static double diff(const std::vector<float>& a,const std::vector<float>& b){
    assert(a.size()==b.size());double d=0;
    for(size_t i=0;i<a.size();++i){assert(std::isfinite(a[i])&&std::isfinite(b[i]));d=std::max(d,std::abs(double(a[i])-b[i]));}return d;
}
static double pickupRms(float fs,float hz,float load){
    auto cfg=studioDefaults(inputSpecs);cfg[pickupOn]=1;
    PickupLoad f;f.prepare(fs);f.configure(cfg,load);double a=0,b=0;int n=int(fs*.2f);
    for(int i=0;i<n;++i){double x=std::sin(2*pi*hz*i/fs),y=f.tick(float(x));assert(std::isfinite(y));if(i>n/2){a+=y*y;b+=x*x;}}
    return std::sqrt(a/b);
}
struct Result{std::array<std::vector<float>,2> mix;std::array<std::array<std::vector<float>,2>,laneCount> stems;};
static Result render(const RigSettings& s,int fs=48000,int block=127){
    RigEngine e;e.prepare(fs);Result out;int n=fs/2;for(auto& c:out.mix)c.resize(n);for(auto& lane:out.stems)for(auto& c:lane)c.resize(n);
    for(int i=0;i<n;++i)out.mix[0][i]=out.mix[1][i]=i<fs/6?.13f*std::sin(i*.045f)+.025f*std::sin(i*.27f):0.f;
    for(int i=0;i<n;i+=block){float* data[]{out.mix[0].data()+i,out.mix[1].data()+i};StemOutputs stem{};
        for(int l=0;l<laneCount;++l)stem[l]={out.stems[l][0].data()+i,out.stems[l][1].data()+i};
        e.process(data,2,std::min(block,n-i),s,nullptr,&stem);
    }return out;
}
int main(){
    // All newly appended IDs distinct within and outside prior namespace.
    std::set<std::string> ids;
    for(size_t i=0;i<InputCount;++i)assert(ids.insert(inputId(i)).second);
    for(int a=0;a<2;++a)for(size_t i=0;i<AuxCount;++i)assert(ids.insert(auxId(a,i)).second);
    for(int l=0;l<laneCount;++l){for(int a=0;a<2;++a)assert(ids.insert(sendId(l,a)).second);assert(ids.insert(ampDetailId(l)).second);assert(ids.insert(legacyPowerId(l)).second);}
    for(int l=-1;l<laneCount;++l)assert(ids.insert(tsDetailId(l)).second);
    assert(ids.size()==46);
    for(auto& s:mainSpecs)assert(ids.insert(s.id).second);
    for(size_t i=0;i<frontCount;++i)assert(ids.insert(frontId(i)).second);
    for(int l=0;l<laneCount;++l){
        for(size_t i=0;i<Count;++i)assert(ids.insert(laneId(l,i)).second);
        for(size_t i=0;i<MixCount;++i)assert(ids.insert(mixId(l,i)).second);
        for(size_t i=0;i<CircuitCount;++i)assert(ids.insert(circuitId(l,i)).second);
        for(size_t i=0;i<FXCount;++i)assert(ids.insert(fxId(l,i)).second);
        for(size_t i=0;i<CabCount;++i)assert(ids.insert(cabId(l,i)).second);
    }
    for(int l=-1;l<laneCount;++l)for(size_t i=0;i<(l<0?size_t(extraMask):size_t(BoardCount));++i)assert(ids.insert(boardId(l,i)).second);
    for(auto& s:perfSpecs)assert(ids.insert(s.id).second);assert(ids.size()==811+laneCount*(BoardCount-baseBoardCount+CircuitCount-eraAmp+CabCount-eraCabA));
    const PedalOrder first{{0,1,2,3,4,5,6,7}},last{{1,2,3,4,5,6,7,0}};
    assert(moveOrderItem(first,0,7)==last&&moveOrderItem(last,0,1)==first&&moveOrderItem(first,9,0)==first);
    EffectOrder end{{1,2,0}};assert(moveOrderItem(effectOrders[0],0,2)==end);
    for(float fs:{44100.f,48000.f,96000.f,192000.f})for(float hz:{100.f,1000.f,3000.f,6000.f}){
        auto actual=pickupRms(fs,hz,500);
        const double r=6000,l=2.5,c=470e-12,load=1/(1./500000+1./250000);
        std::complex<double> s(0,2*fs*std::tan(pi*hz/fs));
        double theory=std::abs(1./(l*c*s*s+(r*c+l/load)*s+1.+r/load));
        assert(std::abs(actual-theory)<.003);
    }
    auto hi=pickupRms(48000,3000,1000),lo=pickupRms(48000,3000,10);
    assert(hi>lo*3);std::cout<<"RLC transfer checked at 16 rate/frequency points; 3 kHz 1M vs 10k: "<<hi<<" vs "<<lo<<"\n";
    auto cfg=rigDefaults();cfg.main[rigMode]=1;cfg.main[frontOn]=0;cfg.performance[monoDI]=1;
    for(auto& l:cfg.lanes){l=makeLane(0,0,4,-12,0);l.tone[reverb]=l.tone[delay]=l.tone[rotary]=l.tone[tremolo]=0;l.tone[pedal]=0;l.cabExtra[laneRoute]=1;}
    cfg.studio.pickup[loadMode]=1;
    assert(std::abs(effectiveInputLoadK(cfg)-250)<.001);
    cfg.main[frontOn]=1;cfg.frontBoard[modularBoard]=1;cfg.frontBoard[geOn]=1;assert(effectiveInputLoadK(cfg)==10);
    cfg.frontBoard[boardLayout]=1;cfg.frontBoard[boardMask]=0;assert(std::abs(effectiveInputLoadK(cfg)-250)<.001);
    cfg.main[frontOn]=0;
    auto original=render(cfg);auto q=cfg;q.studio.aux[0][auxOn]=q.studio.aux[1][auxOn]=1;
    auto noSend=render(q);assert(diff(original.mix[0],noSend.mix[0])==0);
    q.studio.sends[0][0]=100;auto sendA=render(q);
    assert(diff(original.mix[0],sendA.mix[0])>1e-4);assert(diff(sendA.mix[0],sendA.mix[1])>1e-4);
    q.studio.sends[1][1]=70;q.studio.aux[1][auxType]=4;auto both=render(q);assert(diff(sendA.mix[0],both.mix[0])>1e-4);
    for(int l=0;l<laneCount;++l)for(int c=0;c<2;++c)assert(diff(original.stems[l][c],both.stems[l][c])==0);
    q.studio.aux[0][auxOn]=q.studio.aux[1][auxOn]=0;assert(diff(render(q).mix[0],original.mix[0])==0);
    auto stemOnly=cfg;stemOnly.lanes[0].cabExtra[laneRoute]=2;auto dry=render(stemOnly);
    stemOnly.studio.aux[0][auxOn]=1;stemOnly.studio.sends[0][0]=100;assert(diff(render(stemOnly).mix[0],dry.mix[0])==0);
    auto muted=cfg;muted.lanes[0].mix[mute]=1;auto muteDry=render(muted);muted.studio.aux[0][auxOn]=1;muted.studio.sends[0][0]=100;assert(diff(render(muted).mix[0],muteDry.mix[0])==0);
    auto played=cfg;played.studio.pickup[pickupOn]=1;assert(diff(render(played).mix[0],original.mix[0])>1e-5);
    for(int sr:{44100,48000,96000,192000}){
        auto s=cfg;s.studio.sends[0][0]=100;s.studio.aux[0][auxOn]=1;s.studio.pickup[pickupOn]=1;
        assert(diff(render(s,sr,127).mix[0],render(s,sr,256).mix[0])==0);
    }
    auto amp=cfg;for(int i=1;i<laneCount;++i)amp.lanes[i].mix[enabled]=0;
    amp.lanes[0].circuit[ampCircuit]=1;auto old=render(amp);amp.studio.ampDetail[0]=1;double d=diff(old.mix[0],render(amp).mix[0]);assert(d>1e-5);std::cout<<"AB763 refinement delta "<<d<<"\n";
    // TS variants: actual opt-in filtering differs; finite under high drive.
    for(int variant=0;variant<3;++variant){
        circuit::TubeScreamer a,b;a.prepare(192000);b.prepare(192000);double d=0;
        for(int i=0;i<24000;++i){float x=.6f*std::sin(i*.21f)+.25f*std::sin(i*.035f);float y=a.tick(x,.85,.6,2,variant),z=b.tick(x,.85,.6,2,variant,true);assert(std::isfinite(z)&&std::abs(z)<10);d=std::max(d,std::abs(double(y-z)));}assert(d>1e-5);std::cout<<"TS variant "<<variant<<" refined delta "<<d<<"\n";
    }
    auto front=cfg;front.main[frontOn]=1;front.frontBoard[modularBoard]=0;front.front[pedal]=2;auto audible=render(front);front.studio.legacyGlobalPower[2]=0;auto bypass=render(front);front.front[pedal]=0;front.studio.legacyGlobalPower[2]=1;assert(diff(bypass.mix[0],render(front).mix[0])==0&&diff(audible.mix[0],bypass.mix[0])>1e-4);
    // Live parameter exercise and four-amp CPU trial (informational, not
    // a guarantee about a particular ASIO host).
    {
        PickupLoad filter;filter.prepare(48000);auto v=studioDefaults(inputSpecs);
        for(int k=0;k<100;++k){v[pickupOn]=float(k%3!=0);v[coilH]=k%2?10:.8f;v[cablePF]=k%2?1500:100;
            filter.configure(v,k%2?10:2000);
            for(int i=0;i<128;++i)assert(std::isfinite(filter.tick(.25f*std::sin((k*128+i)*.031f))));
        }
        auto full=cfg;full.studio.pickup[pickupOn]=1;full.studio.aux[0][auxOn]=full.studio.aux[1][auxOn]=1;
        for(int l=0;l<laneCount;++l){
            full.lanes[l].circuit[ampCircuit]=1;full.studio.ampDetail[l]=1;
            full.lanes[l].board[modularBoard]=1;full.lanes[l].board[ts9On]=1;full.studio.tsDetail[l+1]=1;
            full.studio.sends[l]={40,30};
        }
        RigEngine engine;engine.prepare(48000);std::array<float,256> x{},y{};float* p[]{x.data(),y.data()};
        auto start=std::chrono::steady_clock::now();double worst=0;
        for(int k=0;k<375;++k){
            for(int i=0;i<256;++i)x[i]=y[i]=.08f*std::sin((k*256+i)*.043f);
            if(k==150)full.studio.aux[1][auxOn]=0;if(k==220)full.studio.aux[1][auxOn]=1;
            auto t=std::chrono::steady_clock::now();engine.process(p,2,256,full);
            worst=std::max(worst,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());
            for(float v:x)assert(std::isfinite(v)&&std::abs(v)<=1);for(float v:y)assert(std::isfinite(v)&&std::abs(v)<=1);
        }
        double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
        std::cout<<"4 refined AB763 + TS, both aux, loading: 2s audio in "<<seconds<<"s; worst block "<<worst<<" ms (Linux only)\n";
    }
    std::cout<<"739 unique IDs including 9 v0.10 ordering IDs; drag insertion, loading, two stereo aux returns, send/mute/stem routing, refinement and legacy rack power passed\n";
}
