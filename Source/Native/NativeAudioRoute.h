#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>

namespace srvNative {
// Native monitor output only. This does not change the saved main mixer,
// DAW automation, synth/DSP parameters or the processor's stereo result.
inline constexpr int maxBlock=4096;
inline constexpr float initialMonitorDb=-12.f;
inline float safeSample(float x) noexcept {return std::isfinite(x)?x:0.f;}
inline float monitorGain(float db) noexcept {
    return std::pow(10.f,std::clamp(std::isfinite(db)?db:initialMonitorDb,-60.f,0.f)/20.f);
}
inline void clearOutputs(float* const* outputs,int count,int n) noexcept {
    if(outputs&&n>0)for(int ch=0;ch<count;++ch)if(outputs[ch])std::fill_n(outputs[ch],n,0.f);
}
// Callback channel arrays may contain null slots for unselected physical
// channels. Require exactly one real input and one or two real outputs;
// never mix headset/microphone channels into the guitar or guess a pair.
struct Channels {
    const float* guitar=nullptr;
    std::array<float*,2> output{};
    int inputs=0,outputs=0;
    bool valid()const noexcept{return inputs==1&&outputs>=1&&outputs<=2;}
};
inline Channels channels(const float* const* in,int ni,float* const* out,int no) noexcept {
    Channels c;
    if(in)for(int i=0;i<ni;++i)if(in[i]){if(c.inputs==0)c.guitar=in[i];++c.inputs;}
    if(out)for(int i=0;i<no;++i)if(out[i]){if(c.outputs<2)c.output[size_t(c.outputs)]=out[i];++c.outputs;}
    return c;
}
class MonitorRoute {
    std::atomic<bool> ready_{false},armed_{false},fault_{false};
    std::atomic<float> gain_{monitorGain(initialMonitorDb)};
    float level=0.f,step=1.f;
    std::array<float,maxBlock> left{},right{};
public:
    // Lifecycle calls occur before/after the callback, never concurrently with
    // a render. Arm/mute/volume and fault reads are lock-free scalar controls.
    void start(double rate,bool usable) noexcept {
        armed_.store(false);level=0;fault_.store(!usable);
        step=1.f/float(std::max(1.0,(std::isfinite(rate)?rate:48000.)*.025));
        ready_.store(usable);
    }
    void stop() noexcept {ready_.store(false);armed_.store(false);}
    void fail() noexcept {fault_.store(true);armed_.store(false);}
    bool ready()const noexcept{return ready_.load()&&!fault_.load();}
    bool armed()const noexcept{return ready()&&armed_.load();}
    bool fault()const noexcept{return fault_.load();}
    bool arm() noexcept {
        if(!ready())return false;
        armed_.store(true);return armed();
    }
    void mute() noexcept {armed_.store(false);}
    void setMonitorDb(float db) noexcept {gain_.store(monitorGain(db));}
    template<class Process>
    bool render(const float* const* in,int ni,float* const* out,int no,int n,Process&& process){
        if(n<=0)return true;
        if(!ready()){level=0;clearOutputs(out,no,n);return false;}
        const auto c=channels(in,ni,out,no);
        if(!c.valid()){level=0;fail();clearOutputs(out,no,n);return false;}
        for(int start=0;start<n;){
            const int count=std::min(maxBlock,n-start);
            // Copy before writing any output; this also handles driver buffers
            // sharing storage with the selected input.
            for(int i=0;i<count;++i)left[size_t(i)]=safeSample(c.guitar[start+i]);
            std::fill_n(right.data(),count,0.f);
            process(left.data(),right.data(),count);
            for(int i=0;i<count;++i){
                const float goal=armed()?gain_.load(std::memory_order_relaxed):0.f;
                if(goal==0.f)level=0.f; // immediate monitor mute
                else level+=std::clamp(goal-level,-step,step); // ramp unmute/trim
                const float l=std::clamp(safeSample(left[size_t(i)])*level,-1.f,1.f);
                const float r=std::clamp(safeSample(right[size_t(i)])*level,-1.f,1.f);
                if(c.outputs==1)c.output[0][start+i]=std::clamp((safeSample(left[size_t(i)])*.5f+safeSample(right[size_t(i)])*.5f)*level,-1.f,1.f);
                else {c.output[0][start+i]=l;c.output[1][start+i]=r;}
            }
            start+=count;
        }
        return true;
    }
};
struct Fit {int x,y;float scale;};
inline Fit fitEditor(int availableW,int availableH,int logicalW=1280,int logicalH=960) noexcept {
    const float scale=std::max(0.f,std::min(float(availableW)/logicalW,float(availableH)/logicalH));
    return {int((availableW-logicalW*scale)*.5f),int((availableH-logicalH*scale)*.5f),scale};
}
}
