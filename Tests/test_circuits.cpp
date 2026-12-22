#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
#include <set>
#include <complex>
#include <chrono>
using namespace srv;
using namespace srv::circuit;
static double toneResponse(bool super,bool normal,double b,double m,double t,int hz){
    ToneStack s;s.prepare(192000);s.configure(super,normal,b,m,t);
    double power=0;for(int i=0;i<38400;++i){
        double y=s.tick(std::sin(2*circuit::pi*hz*i/192000.));
        assert(std::isfinite(y));if(i>=19200)power+=y*y;
    }return std::sqrt(2*power/19200.);
}
static std::vector<float> boardRender(BoardValues b){
    PedalBoard board;board.prepare(192000);board.configure(b);
    std::vector<float> out(8192);
    for(size_t i=0;i<out.size();++i){float x=.15f*std::sin(float(2*circuit::pi)*440*i/192000)+.02f*std::sin(float(2*circuit::pi)*1310*i/192000);out[i]=board.tick(x);assert(std::isfinite(out[i]));}
    return out;
}
static double difference(const std::vector<float>& a,const std::vector<float>& b){
    double e=0;for(size_t i=0;i<a.size();++i)e+=std::abs(a[i]-b[i]);return e/a.size();
}
struct AmpMock:ExternalAmp{int calls=0;bool cab=false;float tick(float x,int)noexcept override{++calls;return x*.6f;}bool includesCabinet()const noexcept override{return cab;}};
struct CabMock:ExternalCabinet{int calls=0;float tick(float x,int)noexcept override{++calls;return x*.5f;}};
int main(){
    std::set<std::string> ids;
    for(auto& s:mainSpecs)assert(ids.insert(s.id).second);
    for(size_t i=0;i<frontCount;++i)assert(ids.insert(frontId(i)).second);
    for(int l=0;l<laneCount;++l){for(size_t i=0;i<Count;++i)assert(ids.insert(laneId(l,i)).second);for(size_t i=0;i<MixCount;++i)assert(ids.insert(mixId(l,i)).second);for(size_t i=0;i<CircuitCount;++i)assert(ids.insert(circuitId(l,i)).second);}
    for(int l=-1;l<laneCount;++l)for(size_t i=0;i<(l<0?size_t(extraMask):size_t(BoardCount));++i)assert(ids.insert(boardId(l,i)).second);
    for(auto& s:perfSpecs)assert(ids.insert(s.id).second);
    for(int l=0;l<laneCount;++l)for(size_t i=0;i<FXCount;++i)assert(ids.insert(fxId(l,i)).second);
    for(int l=0;l<laneCount;++l)for(size_t i=0;i<CabCount;++i)assert(ids.insert(cabId(l,i)).second);
    assert(ids.size()==MainCount+frontCount+extraMask+PerfCount+laneCount*(Count+MixCount+CircuitCount+BoardCount+FXCount+CabCount));
    assert(historicalProgramCount()==75&&srvProgramCount()==77&&legacyProgramCount()==43);
    for(int i=0;i<legacyProgramCount();++i){auto r=programSettings(i);if(r.main[frontOn]<.5f)assert(r.frontBoard[modularBoard]==1&&activePedalMask(r.frontBoard)==0);else assert(r.frontBoard==originalProgramSettings(i).frontBoard);for(auto& l:r.lanes)assert(l.board[modularBoard]==0&&l.circuit[ampCircuit]==0);}
    std::cout<<"Unique parameter IDs: "<<ids.size()<<"; 43 legacy + 6 circuit presets + 26 researched\n";
    // DC bias, diode KCL, passive tone-stack response and channel distinction.
    Triode v;v.prepare(192000,250,100000,1500,25e-6);
    assert(v.cathodeVolts()>.5&&v.cathodeVolts()<3&&v.plateVolts()>50&&v.plateVolts()<230);
    double maxResidual=0;
    for(double r:{51000.,100000.,551000.})for(int i=-100;i<=100;++i){
        double rhs=i*1e-5,g=1/r+2*192000*51e-12;double d=solveDiodes(rhs,g,ts808);
        maxResidual=std::max(maxResidual,std::abs(g*d+diodeCurrent(d,ts808)-rhs));
    }
    assert(maxResidual<1e-8);
    double bassLow=toneResponse(true,false,.1,.5,.5,100),bassHigh=toneResponse(true,false,.9,.5,.5,100);
    double trebleLow=toneResponse(true,false,.5,.5,.1,3500),trebleHigh=toneResponse(true,false,.5,.5,.9,3500);
    assert(bassHigh>bassLow*1.1&&trebleHigh>trebleLow*1.1);
    double midLow=toneResponse(true,false,.5,.1,.5,500),midHigh=toneResponse(true,false,.5,.9,.5,500);
    assert(midHigh>midLow*1.1);
    assert(std::abs(toneResponse(false,false,.5,.1,.5,500)-toneResponse(false,false,.5,.9,.5,500))<1e-12);
    assert(std::abs(toneResponse(true,true,.5,.5,.5,500)-toneResponse(false,false,.5,.5,.5,500))>1e-4);
    std::cout<<"Tone stack, bias and diode KCL passed (max residual "<<maxResidual<<" A)\n";
    auto b=boardDefaults();auto dry=boardRender(b);auto noKnobs=b;noKnobs[ts808Drive]=10;noKnobs[ts9Level]=12;assert(boardRender(noKnobs)==dry);
    auto a=b;a[ts808On]=1;auto aOut=boardRender(a);auto n=b;n[ts9On]=1;auto nOut=boardRender(n);
    auto both=a;both[ts9On]=1;auto bothOut=boardRender(both);
    assert(difference(aOut,dry)>.001&&difference(nOut,dry)>.001&&difference(aOut,nOut)>1e-5&&difference(aOut,bothOut)>.001);
    both[ts808Order]=7;both[ts9Order]=1;assert(difference(boardRender(both),bothOut)>1e-5);
    PedalBoard sw;sw.prepare(192000);sw.configure(a);for(int i=0;i<4096;++i)sw.tick(.1f*std::sin(i*.08f));sw.configure(b);
    for(int i=0;i<192000/10;++i)sw.tick(0);assert(std::abs(sw.tick(.2f)-.2f)<1e-5);
    std::cout<<"Independent switches, TS variants, stacking, order and bypass smoothing passed\n";
    int cases=0;float peak=0;
    for(int sr:{44100,48000,96000,192000})for(int ch:{1,2})for(int p=legacyProgramCount();p<previousProgramCount();++p){
        RigEngine r;r.prepare(sr);std::array<float,4096> l{},rr{};for(size_t i=0;i<l.size();++i)l[i]=rr[i]=.08f*std::sin(float(2*circuit::pi)*220*i/sr);
        float* io[]{l.data(),rr.data()};auto cfg=programSettings(p);
        for(int i=0;i<4096;i+=113){float* ptr[]{io[0]+i,io[1]+i};r.process(ptr,ch,std::min(113,4096-i),cfg);}
        double e=0;for(float x:l){assert(std::isfinite(x)&&std::abs(x)<1);peak=std::max(peak,std::abs(x));e+=x*x;}assert(e>1e-6);++cases;
    }
    std::cout<<"Circuit presets: "<<cases<<" mono/stereo sample-rate cases; peak "<<peak<<"\n";
    auto cfg=programSettings(43);for(int i=1;i<laneCount;++i)cfg.lanes[i].mix[enabled]=0;
    RigEngine r;r.prepare(48000);AmpMock amp;CabMock cab;std::array<ExternalLane,laneCount> ex{};ex[0]={&amp,&cab};
    std::array<float,256> l{},rr{};l.fill(.05f);rr=l;float* io[]{l.data(),rr.data()};
    r.process(io,2,256,cfg,&ex);assert(amp.calls==512&&cab.calls==512);
    amp.cab=true;r.process(io,2,256,cfg,&ex);assert(amp.calls==1024&&cab.calls==512);
    std::cout<<"External amp/cab hook and captured-cab double-filter avoidance passed\n";
}
