#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/Engine.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <numeric>

using namespace srv;
struct Result { double rms=0, peak=0, checksum=0; };
Result render(int preset,int sr,int channels,int block,int total=8192){
    Engine e; e.prepare(sr);
    auto p=presets().at(static_cast<std::size_t>(preset)).values;
    std::vector<float> left(block),right(block);
    float* ptrs[]{left.data(),right.data()};
    Result r{};
    for(int pos=0;pos<total;pos+=block) {
        const int n=std::min(block,total-pos);
        for(int i=0;i<n;++i){
            float t=float(pos+i)/sr;
            // Deterministic multi-harmonic decaying DI-like synthetic test signal.
            float env=std::exp(-3.f*std::fmod(t,.19f));
            left[i]=env*(.11f*std::sin(2*pi*110*t)+.045f*std::sin(2*pi*330*t)+.025f*std::sin(2*pi*660*t));
            right[i]=left[i]*.83f;
        }
        e.process(ptrs,channels,n,p);
        for(int c=0;c<channels;++c)for(int i=0;i<n;++i){
            double x=ptrs[c][i];
            assert(std::isfinite(x)); assert(std::abs(x)<1.f);
            r.rms+=x*x; r.peak=std::max(r.peak,std::abs(x));
            r.checksum+=x*(1+((pos+i)%13));
        }
    }
    r.rms=std::sqrt(r.rms/(total*channels)); assert(r.rms>1.e-5);
    return r;
}
int main(){
    // Preset metadata completeness and ranges.
    for(std::size_t i=0;i<Count;++i){
        assert(specs[i].min<=specs[i].def&&specs[i].def<=specs[i].max);
        for(std::size_t j=i+1;j<Count;++j)assert(std::string(specs[i].id)!=specs[j].id);
    }
    for(auto& p:presets())for(std::size_t i=0;i<Count;++i)assert(safeValue(i,p.values[i])==p.values[i]);

    // Oversampling FIR identity impulse latency and DC response.
    Oversampler os; os.prepare();
    float peak=0,dc=0;int at=0;
    for(int i=0;i<180;++i){
        float y=os.process(i==0?1.f:0.f,[](float x){return x;});
        if(std::abs(y)>peak){peak=std::abs(y);at=i;} dc+=y;
    }
    assert(at==Oversampler::latency); assert(std::abs(dc-1.f)<.005f);
    std::cout<<"Oversampling: FIR latency "<<at<<" samples; impulse sum "<<dc<<"\n";

    auto start=std::chrono::steady_clock::now();
    double minRms=1,maxRms=0,maxPeak=0;
    int cases=0;
    for(int sr:{44100,48000,88200,96000,192000})for(int c:{1,2})for(int j=0;j<int(presets().size());++j){
        auto r=render(j,sr,c,127,4096);
        minRms=std::min(minRms,r.rms);maxRms=std::max(maxRms,r.rms);maxPeak=std::max(maxPeak,r.peak);++cases;
    }
    std::cout<<"Preset sweep: "<<cases<<" cases, RMS "<<minRms<<" .. "<<maxRms<<", max peak "<<maxPeak<<"\n";

    // Same values + same samples, independent of host block partition.
    auto a=render(9,48000,2,17), b=render(9,48000,2,512);
    assert(std::abs(a.checksum-b.checksum)<1.e-5);
    std::cout<<"Block-size invariance: passed\n";

    // Distinct presets and controls, silence, malformed and extreme input.
    auto cleanTone=render(7,48000,1,256), fuzzTone=render(30,48000,1,256);
    assert(std::abs(cleanTone.checksum-fuzzTone.checksum)>.01);
    Engine e;e.prepare(96000);
    Values p=defaults();
    std::vector<float> l(1024,0),r(1024,0); float* ptrs[]{l.data(),r.data()};
    e.process(ptrs,2,1024,p);
    for(float f:l)assert(std::abs(f)<1.e-7f);
    for(int j=0;j<60;++j){
        for(std::size_t i=0;i<Count;++i)p[i]=(j%2)?specs[i].min:specs[i].max;
        p[input]=std::numeric_limits<float>::quiet_NaN();
        for(int i=0;i<1024;++i)l[i]=r[i]=(i%2?1.f:-1.f);
        l[4]=std::numeric_limits<float>::infinity();
        e.process(ptrs,2,1024,p);
        for(float x:l)assert(std::isfinite(x)&&std::abs(x)<1.f);
        for(float x:r)assert(std::isfinite(x)&&std::abs(x)<1.f);
    }
    // Maximum feedback/decay must settle.
    e.prepare(48000);p=defaults();p[feedback]=75;p[delay]=100;p[reverb]=100;p[reverbDecay]=100;
    double lastPeak=0;
    for(int j=0;j<470;++j){
        std::fill(l.begin(),l.end(),0);std::fill(r.begin(),r.end(),0);
        if(j==0)l[0]=r[0]=.4f;
        e.process(ptrs,2,1024,p);
        if(j>460)for(float x:l)lastPeak=std::max(lastPeak,double(std::abs(x)));
    }
    assert(lastPeak<.001);
    std::cout<<"Silence, malformed input, extreme automation and feedback decay: passed\n";
    const auto elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"All DSP checks passed in "<<std::fixed<<std::setprecision(2)<<elapsed<<" s\n";
}
