#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include "../DSP/ExternalAudio.h"
#include <cassert>
#include <iostream>
#include <set>
using namespace srv;
using namespace srv::external;
constexpr int N=4096;
using Audio=std::array<std::array<std::vector<float>,2>,laneCount>;
static RigSettings config(){
    auto s=rigDefaults();s.main[rigMode]=1;s.main[frontOn]=0;s.performance[monoDI]=1;
    for(auto& l:s.lanes){l=makeLane(0,0,4,-9,0);l.tone[reverb]=l.tone[delay]=l.tone[rotary]=l.tone[tremolo]=0;
        l.cabExtra[cabMode]=1;l.cabExtra[secondCab]=0;l.cabExtra[laneRoute]=2;l.tone[micPosition]=20;l.cabExtra[secondPosition]=20;l.cabExtra[secondMic]=l.tone[microphone];}
    return s;
}
static Audio render(const RigSettings& s,const std::array<ExternalLane,laneCount>* ext=nullptr,int block=113,int sr=48000){
    RigEngine r;r.prepare(sr);Audio a;
    std::vector<float> l(N),z(N);for(int i=0;i<N;++i)l[i]=z[i]=.1f*std::sin(i*.031f)+.04f*std::sin(i*.47f);
    for(auto& lane:a)for(auto& ch:lane)ch.resize(N);
    for(int i=0;i<N;i+=block){
        float* p[]{l.data()+i,z.data()+i};StemOutputs stems{};
        for(int k=0;k<laneCount;++k)stems[k]={a[k][0].data()+i,a[k][1].data()+i};
        r.process(p,2,std::min(block,N-i),s,ext,&stems);
    }
    return a;
}
static float diff(const std::vector<float>& a,const std::vector<float>& b){
    float d=0;assert(a.size()==b.size());for(size_t i=0;i<a.size();++i){assert(std::isfinite(a[i])&&std::isfinite(b[i]));d=std::max(d,std::abs(a[i]-b[i]));}return d;
}
static float peak(const std::vector<float>& a){float m=0;for(float x:a){assert(std::isfinite(x));m=std::max(m,std::abs(x));}return m;}
static void onlyChanged(const Audio& a,const Audio& b,int l,int ch){for(int i=0;i<laneCount;++i)for(int j=0;j<2;++j){
    float d=diff(a[i][j],b[i][j]);if(i==l&&j==ch)assert(d>1e-4f);else assert(d<1e-7f);
}}
struct Amp:ExternalAmp{
    int count[2]{};bool full=false;float tick(float x,int ch)noexcept override{++count[ch];return x*.7f;}
    bool includesCabinet()const noexcept override{return full;}
};
int main(){
    // All 12 new parameters have unique IDs in each lane, and coordinate
    // routing is disjoint for A/B x mic 1/2. v0.6 X range is unchanged.
    std::set<std::string> ids;
    for(int l=0;l<laneCount;++l)for(int c=0;c<2;++c)for(int m=0;m<2;++m){
        auto a=micAxes[c][m];for(auto p:{a.side,a.y,a.distance})assert(ids.insert(cabId(l,p)).second);
    }
    assert(ids.size()==48&&specs[micPosition].min==0&&specs[micPosition].max==100&&firstSide==13);
    auto cabDefaultsRef=cabDefaults();for(int c=0;c<2;++c)for(int m=0;m<2;++m){auto a=micAxes[c][m];assert(cabValue(cabDefaultsRef,a.side)==1&&cabValue(cabDefaultsRef,a.y)==0&&cabValue(cabDefaultsRef,a.distance)==2);}
    auto s=config();auto base=render(s);
    auto unique=s;unique.lanes[2].tone[cabModel]=4;onlyChanged(base,render(unique),2,0);
    unique=s;unique.lanes[3].cabExtra[secondCab]=1;onlyChanged(base,render(unique),3,1);
    // Eight independent IR backends, each with its own impulse and delay state.
    // Change ONLY C/B and verify seven other stereo stem channels identical.
    auto irRender=[&](float cB){
        std::array<std::unique_ptr<CabinetIR>,8> irs;
        std::array<ExternalLane,laneCount> ext{};
        std::array<Amp,laneCount> amps{};
        for(int l=0;l<laneCount;++l){for(int c=0;c<2;++c){float a=(l==2&&c==1)?cB:.15f+.07f*(2*l+c);
            std::vector<float> h{a,0.f,.1f*a};irs[l*2+c]=std::make_unique<CabinetIR>(h,h);}
            ext[l]={&amps[l],irs[l*2].get(),irs[l*2+1].get()};
        }
        auto out=render(s,&ext);for(auto& amp:amps)assert(amp.count[0]==N&&amp.count[1]==0);
        return out;
    };
    auto ir=irRender(.35f),irChanged=irRender(.8f);
    onlyChanged(ir,irChanged,2,1);
    for(int l=0;l<laneCount;++l)for(int c=0;c<2;++c)assert(peak(ir[l][c])>.0001f);
    std::cout<<"Four lanes, eight independent native/IR cabinet routes and distinct NAM-like amp objects passed\n";
    // Native 3D axes must alter only the selected microphone path.
    auto xy=s;xy.lanes[1].tone[micPosition]=90;onlyChanged(base,render(xy),1,0);
    xy=s;xy.lanes[1].cabExtra[firstY]=85;onlyChanged(base,render(xy),1,0);
    xy=s;xy.lanes[1].cabExtra[firstDistance]=85;auto distant=render(xy);onlyChanged(base,distant,1,0);
    assert(peak(distant[1][0])<peak(base[1][0]));
    // Symmetric cone: at equal radius, left/right and up/down have equal response.
    xy=s;xy.lanes[1].cabExtra[firstSide]=0;assert(diff(base[1][0],render(xy)[1][0])<1e-7f);
    xy=s;xy.lanes[1].cabExtra[firstY]=75;auto up=render(xy);xy.lanes[1].cabExtra[firstY]=-75;assert(diff(up[1][0],render(xy)[1][0])<1e-7f);
    // Mic 2 at blend zero never affects tone; at 100% its 3 axes are audible.
    xy=s;xy.lanes[1].cabExtra[firstY2]=-75;xy.lanes[1].cabExtra[firstDistance2]=100;assert(diff(base[1][0],render(xy)[1][0])<1e-7f);
    xy.lanes[1].cabExtra[firstBlend]=100;auto blend=render(xy);onlyChanged(base,blend,1,0);
    xy.lanes[1].cabExtra[firstY2]=0;onlyChanged(blend,render(xy),1,0);
    xy=s;xy.lanes[3].cabExtra[secondBlend]=100;auto b2=render(xy);xy.lanes[3].cabExtra[secondDistance2]=100;onlyChanged(b2,render(xy),3,1);
    // IR paths bypass spatial modeling and full-capture amp bypasses both cabinets.
    std::array<ExternalLane,laneCount> ext{};CabinetIR fixed({.8f,.1f},{.8f,.1f});ext[0].cabinet=&fixed;
    auto fixed1=render(s,&ext);CabinetIR fixedAgain({.8f,.1f},{.8f,.1f});ext[0].cabinet=&fixedAgain;
    xy=s;xy.lanes[0].cabExtra[firstY]=100;xy.lanes[0].cabExtra[firstDistance]=100;
    assert(diff(fixed1[0][0],render(xy,&ext)[0][0])<1e-7f);
    Amp full;full.full=true;ext[0].amp=&full;auto f1=render(s,&ext);auto f2=render(xy,&ext);assert(diff(f1[0][0],f2[0][0])<1e-7f);
    std::cout<<"X/Y/distance, symmetric cone, independent mic 2 and captured IR/full NAM bypass passed\n";
    // Propagation delay at distance is relative, smooth, and sample-rate correct.
    for(int sr:{8000,44100,48000,96000,192000}){
        auto close=micSpatialCoeffs(float(sr),3000,12000,0,0,0,2);
        auto far=micSpatialCoeffs(float(sr),3000,12000,0,0,0,100);
        assert(close.delaySamples==0&&close.level==1&&close.proximity==0);
        assert(far.top<close.top&&far.level<close.level&&far.proximity<0);
        assert(std::abs(far.delaySamples-98.f*sr/34300.f)<1e-3f);
        MicSpatialState m;m.prepare(float(sr));m.update(far,.01f);
        int first=-1;for(int j=0;j<1000;++j){float out=m.tick(j==0?1.f:0.f,pole(float(sr),180));assert(std::isfinite(out));if(first<0&&std::abs(out)>1e-6f)first=j;}
        assert(first>=int(far.delaySamples)-1&&first<=int(far.delaySamples)+1);
        m.prepare(float(sr));m.update(close,.01f);assert(m.tick(.125f,pole(float(sr),180))==.125f);
    }
    // Static settings are block-invariant; rapid motion at multiple rates is finite.
    xy=s;xy.lanes[0].cabExtra[firstDistance]=100;xy.lanes[0].cabExtra[firstY]=-95;
    assert(diff(render(xy,nullptr,17)[0][0],render(xy,nullptr,127)[0][0])<2e-6f);
    for(int sr:{48000,96000,192000}){
        Engine e;e.prepare(sr);auto values=defaults();auto cab=cabDefaults();values[reverb]=values[delay]=values[rotary]=0;EngineOptions o;o.cabExtra=&cab;
        float prev=0,maxStep=0;for(int b=0;b<80;++b){cab[firstDistance]=(b%2)?100:2;cab[firstY]=(b%2)?100:-100;std::array<float,64> a{};for(int j=0;j<64;++j)a[j]=.04f*std::sin((b*64+j)*.04f);float* p[]{a.data()};e.process(p,1,64,values,o);for(float x:a){assert(std::isfinite(x)&&std::abs(x)<1);maxStep=std::max(maxStep,std::abs(x-prev));prev=x;}}
        assert(maxStep<.5f);
    }
    std::cout<<"Distance propagation at 8–192 kHz, block invariance and bounded rapid motion passed\n";
}
