#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include "../DSP/ExternalAudio.h"
#include <cassert>
#include <iostream>
#include <chrono>
#include <numeric>
using namespace srv;
using namespace srv::external;
static double diff(const std::vector<float>& a,const std::vector<float>& b){double d=0;for(size_t i=0;i<a.size();++i)d+=std::abs(a[i]-b[i]);return d/a.size();}
static std::vector<float> render(RigSettings cfg,int n=8192,int sr=48000,float input=.15f){
    RigEngine r;r.prepare(sr);std::vector<float> a(n),b(n);for(int i=0;i<n;++i)a[i]=b[i]=input*(std::sin(i*.031f)+.25f*std::sin(i*.081f));
    for(int i=0;i<n;i+=128){float* p[]{a.data()+i,b.data()+i};r.process(p,2,std::min(n-i,128),cfg);}
    for(float x:a)assert(std::isfinite(x));for(float x:b)assert(std::isfinite(x));return a;
}
int main(){
    {
        WaveSpec s;s.input=s.channels=s.head=s.kernel=1;s.dilation={1};
        WaveNet model({s},{1,1,0,0,0,0,1,1});
        for(float x:{-.7f,-.1f,.0f,.3f,.7f})assert(std::abs(model.tick(x)-std::tanh(x))<1e-6);
        s.kernel=2;WaveNet delay({s},{1,1,0,0,0,0,0,1,1});
        assert(std::abs(delay.tick(.5f))<1e-6);assert(std::abs(delay.tick(0)-std::tanh(.5f))<1e-6);
        bool rejected=false;try{WaveNet bad({s},{1,2});}catch(const std::runtime_error&){rejected=true;}assert(rejected);
        std::vector<float> w(16,0);w[4]=1;w[14]=1;LSTM rec(1,1,w);float cell=0;
        for(float x:{.2f,.6f,-.3f,0.f,-.6f}){cell=.5f*cell+.5f*std::tanh(x);assert(std::abs(rec.tick(x)-.5f*std::tanh(cell))<1e-6);}
        std::cout<<"Classic WaveNet and LSTM analytic diagnostic vectors passed\n";
    }
    {
        std::vector<float> h(1003);for(size_t i=0;i<h.size();++i)h[i]=.1f*std::sin(float(i)*.8f)*std::exp(-float(i)/300);h[0]=.8f;
        std::vector<float> x(3301);for(size_t i=0;i<x.size();++i)x[i]=.05f*std::sin(i*.39f)+.02f*std::cos(i*.0031f);
        PartitionedIR ir(h);float maxErr=0;for(size_t i=0;i<x.size();++i){float expected=0;for(size_t k=0;k<std::min(i+1,h.size());++k)expected+=h[k]*x[i-k];maxErr=std::max(maxErr,std::abs(expected-ir.tick(x[i])));}
        assert(maxErr<2e-5f);assert(resampleIR(h,48000,48000)==h);assert(resampleIR(h,48000,96000).size()==2006);
        CabinetIR stereo({1.f},{.5f});assert(std::abs(stereo.tick(.1f,0)-.1f)<1e-6);assert(std::abs(stereo.tick(.1f,1)-.05f)<1e-6);
        std::cout<<"IR FFT vs direct convolution max error "<<maxErr<<"; stereo and resampling passed\n";
    }
    {
        auto original=programSettings(43);for(int j=1;j<laneCount;++j)original.lanes[j].mix[enabled]=0;
        original.lanes[0].tone[blend]=0;
        auto twin=original;twin.lanes[0].tone[ampModel]=6;twin.lanes[0].circuit[ampCircuit]=1;
        assert(diff(render(original),render(twin))>1e-4);
        auto nine=original;auto& p=nine.lanes[0].board;p=boardDefaults();p[modularBoard]=1;p[ts9On]=1;p[ts9Drive]=5;p[ts9Level]=4;
        auto ten=nine;auto& q=ten.lanes[0].board;q[ts9On]=0;q[ts10On]=1;q[ts10Drive]=5;q[ts10Level]=4;
        assert(diff(render(nine),render(ten))>1e-5);
        auto mono=original;mono.performance[monoDI]=1;assert(diff(render(original),render(mono))<1e-6);
        std::cout<<"Twin, TS10 distinction and mono DI equivalence passed\n";
    }
    {
        auto r=programSettings(49);for(int l=0;l<laneCount;++l){r.lanes[l]=makeLane(l%2?0:6,l%2?0:3,7,6,0,4);r.lanes[l].circuit[ampCircuit]=1;migratePedalsToBoard(r.lanes[l]);}
        r.main[mainLevel]=6;r.performance[monoDI]=1;r.performance[autoHeadroom]=1;
        RigEngine rig;rig.prepare(48000);std::array<float,128> a{},b{};float peak=0,pre=0;auto start=std::chrono::steady_clock::now();
        for(int j=0;j<120;++j){for(int i=0;i<128;++i)a[i]=b[i]=.6f*std::sin((j*128+i)*.044f);float* p[]{a.data(),b.data()};rig.process(p,2,128,r);pre=std::max(pre,rig.preLimiterPeak());for(float v:a){assert(std::isfinite(v));peak=std::max(peak,std::abs(v));}}
        assert(peak<=.901f&&pre>1.f);double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();std::cout<<"Four circuit lanes: pre-protection peak "<<pre<<", protected peak "<<peak<<", average block budget "<<100*seconds/(120*128/48000.)<<"%\n";
    }
    {
        std::vector<std::vector<float>> tails;
        for(int type=1;type<=7;++type){SpatialReverb rev;rev.prepare(48000,0);rev.configure(type,50,55,50,150,6700,12);double energy=0;std::vector<float> y(48000);for(size_t i=0;i<y.size();++i){float v=y[i]=rev.tick(i==0?1.f:0.f);assert(std::isfinite(v)&&std::abs(v)<2);energy+=v*v;}assert(energy>1e-7);tails.push_back(std::move(y));}
        for(size_t i=1;i<tails.size();++i)assert(diff(tails[i-1],tails[i])>1e-6);
        auto on=programSettings(49);on.lanes[0].tone[tremolo]=90;on.lanes[0].tone[delay]=80;on.lanes[0].tone[reverb]=70;on.lanes[0].tone[delayTime]=20;on.lanes[0].fx[tremOn]=on.lanes[0].fx[delayOn]=on.lanes[0].fx[reverbOn]=1;
        auto dry=on;dry.lanes[0].fx[tremOn]=dry.lanes[0].fx[delayOn]=dry.lanes[0].fx[reverbOn]=0;
        auto knobs=on;knobs.lanes[0].tone[tremolo]=knobs.lanes[0].tone[delay]=knobs.lanes[0].tone[reverb]=0;
        assert(diff(render(dry),render(knobs))<1e-6);assert(diff(render(on),render(dry))>1e-4);
        std::cout<<"Seven reverb algorithms, effect switch bypass and retained knob settings passed\n";
    }
    for(int i=previousProgramCount();i<historicalProgramCount();++i){auto v=render(programSettings(i),2048);assert(std::any_of(v.begin(),v.end(),[](float f){return std::abs(f)>1e-5f;}));}
    std::cout<<"All 26 researched song presets rendered\n";
}
