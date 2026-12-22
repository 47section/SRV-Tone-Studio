#pragma once
#include "RigParameters.h"
#include <cstdint>
namespace srv {
// Two bounded, opt-in output-to-input returns. No physical monitor loop.
// The feedback line has a minimum delay greater than an internal DSP chunk;
// this avoids algebraic feedback and makes the result independent of host blocks.
class FeedbackReturn {
    std::array<std::vector<float>,2> history;
    std::array<double,2> band{},low{},dc{},env{};
    size_t write=0,valid=0;
    float fs=48000,acoustic=0,loop=0,acousticTarget=0,loopTarget=0,smooth=.001f;
    float freq=440,delayMs=50;
    bool used=false;
public:
    void prepare(float rate){
        fs=rate;for(auto& a:history)a.assign(size_t(fs*.31f)+512,0);
        write=valid=0;band.fill(0);low.fill(0);dc.fill(0);env.fill(0);
        acoustic=loop=acousticTarget=loopTarget=0;freq=440;delayMs=50;used=false;
        smooth=1.f-std::exp(-1.f/(fs*.02f));
    }
    void reset() noexcept {write=valid=0;band.fill(0);low.fill(0);dc.fill(0);env.fill(0);acoustic=loop=acousticTarget=loopTarget=0;used=false;}
    bool active() const noexcept {return used||acousticTarget>0||loopTarget>0;}
    void configure(float a,float hz,float l,float ms) noexcept {
        acousticTarget=std::clamp(a,0.f,100.f)*.01f;
        loopTarget=std::clamp(l,0.f,100.f)*.01f;
        freq=std::clamp(hz,90.f,1600.f);delayMs=std::clamp(ms,35.f,250.f);
        if(acousticTarget>0||loopTarget>0)used=true;
    }
    void add(float* const* input,int chs,int n) noexcept {
        if(!active()||history[0].empty())return;
        const size_t size=history[0].size();
        const int time=std::max(257,int(delayMs*.001f*fs));
        const int shortTime=std::max(257,int(.035f*fs));
        // State variable bandpass using trapezoidal integrators.
        const double g=std::tan(3.141592653589793*std::min(double(freq),.2*fs)/fs),q=.37;
        const double a=1./(1.+g*(g+q)),b=g*a,c=g*b;
        const double release=std::exp(-1./(.38*fs)),dca=1.-std::exp(-2*3.141592653589793*65./fs);
        for(int i=0;i<n;++i){
            acoustic+=smooth*(acousticTarget-acoustic);loop+=smooth*(loopTarget-loop);
            for(int ch=0;ch<chs;++ch){
                const double x=input[ch][i];env[ch]=std::max(std::abs(x),env[ch]*release);
                const auto read=[&](int delay){return valid+size_t(i)>=size_t(delay)?history[ch][(write+size_t(i)+size-size_t(delay))%size]:0.f;};
                const double wet=read(time),shortWet=read(shortTime);
                dc[ch]+=dca*(wet-dc[ch]);
                const double v3=shortWet-low[ch],v1=a*band[ch]+b*v3,v2=low[ch]+b*band[ch]+c*v3;
                band[ch]=2*v1-band[ch];low[ch]=2*v2-low[ch];
                // Excitation-dependent return: gradual recovery and release,
                // with a hard cap at the injection point, not the full signal.
                const double excite=std::clamp((env[ch]-.0004)*80.,0.,1.);
                const double ret=excite*(.085*acoustic*std::tanh(v1*9.)+.14*loop*std::tanh((wet-dc[ch])*4.));
                input[ch][i]=clean(float(x+ret));
            }
        }
    }
    void store(float* const* output,int chs,int n) noexcept {
        if(!active()||history[0].empty())return;
        const size_t size=history[0].size();
        for(int i=0;i<n;++i){for(int ch=0;ch<chs;++ch)history[ch][(write+size_t(i))%size]=clean(output[ch][i]);}
        write=(write+size_t(n))%size;valid=std::min(size,valid+size_t(n));
        if(acousticTarget==0&&loopTarget==0&&acoustic<1e-6f&&loop<1e-6f)reset();
    }
};
// Derive one constant correction per chain from the same playing window.
// No ongoing compressor/AGC, no changes to amp input, EQ, or mixer faders.
inline bool matchedTrims(const std::array<double,laneCount>& energy,const std::array<uint64_t,laneCount>& samples,unsigned mask,std::array<float,laneCount>& trim) noexcept {
    double low=1e9,high=0;int count=0;std::array<double,laneCount> rms{};
    for(int l=0;l<laneCount;++l)if(mask&(1u<<l)){
        if(!samples[l]||!std::isfinite(energy[l])||energy[l]<0)return false;
        rms[l]=std::sqrt(energy[l]/double(samples[l]));if(rms[l]<.0005)return false;
        low=std::min(low,rms[l]);high=std::max(high,rms[l]);++count;
    }
    if(count<2)return false;
    const double target=std::min({high,low*std::pow(10.,18./20.),.20});
    for(int l=0;l<laneCount;++l)if(mask&(1u<<l))trim[l]=float(std::clamp(20.*std::log10(target/rms[l]),-30.,18.));
    return true;
}
struct LevelCapture {
    std::array<double,laneCount> energy{};
    std::array<uint64_t,laneCount> samples{};
    unsigned mask=0;uint64_t played=0,total=0;
    void begin(unsigned m) noexcept{mask=m;energy.fill(0);samples.fill(0);played=total=0;}
    // Returns 0 collecting, 1 finished, -1 changed chains or insufficient signal.
    int add(unsigned m,const std::array<double,laneCount>& e,const std::array<uint64_t,laneCount>& ns,int n,float rate,float input,std::array<float,laneCount>& result) noexcept {
        if(m!=mask||n<=0)return -1;
        total+=uint64_t(n);
        if(input>.001f){played+=uint64_t(n);for(int l=0;l<laneCount;++l)if(mask&(1u<<l)){energy[l]+=e[l];samples[l]+=ns[l];}}
        if(played>=uint64_t(rate*2.f))return matchedTrims(energy,samples,mask,result)?1:-1;
        return total>uint64_t(rate*10.f)?-1:0;
    }
};
}
