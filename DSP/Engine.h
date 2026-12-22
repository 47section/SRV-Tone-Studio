#pragma once
#include "Parameters.h"
#include "Rotary.h"
#include "Board.h"
#include "ExternalModels.h"
#include "Effects.h"
#include "NamTone.h"
#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <limits>

namespace srv {
inline constexpr float pi = 3.14159265358979323846f;
inline float gain(float db) noexcept { return std::pow(10.0f, db * .05f); }
inline float percent(float x) noexcept { return x * .01f; }
inline float pole(float fs,float hz) noexcept {
    return 1.0f-std::exp(-2.0f*pi*std::clamp(hz,1.f,fs*.46f)/fs);
}
inline float mix(float a,float b,float t) noexcept { return a+(b-a)*t; }
inline float clean(float x) noexcept { return std::isfinite(x)?std::clamp(x,-8.f,8.f):0.f; }
inline float squash(float x, float offset=0.f) noexcept {
    return std::tanh(x+offset)-std::tanh(offset);
}
inline float limiter(float x) noexcept {
    // Unity below the knee; bounded soft ceiling above it.
    const float a=std::abs(x);
    return a<=.92f?x:std::copysign(.92f+.079f*std::tanh((a-.92f)/.079f),x);
}

struct OnePole {
    float z=0.f;
    float lp(float x,float a) noexcept { z+=a*(x-z); return z; }
    float hp(float x,float a) noexcept { return x-lp(x,a); }
};

struct SVF {
    float s1=0.f,s2=0.f,g=0.f,k=1.f,a1=1.f,a2=0.f,a3=0.f;
    void tune(float fs,float hz,float q) noexcept {
        g=std::tan(pi*std::clamp(hz,15.f,fs*.43f)/fs);
        k=1.f/std::max(.25f,q); a1=1.f/(1.f+g*(g+k)); a2=g*a1; a3=g*a2;
    }
    struct Out { float lo,band,hi; };
    Out tick(float x) noexcept {
        const float v3=x-s2;
        const float v1=a1*s1+a2*v3, v2=s2+a2*s1+a3*v3;
        s1=2*v1-s1; s2=2*v2-s2;
        return {v2,v1,x-k*v1-v2};
    }
};

struct Ring {
    std::vector<float> v;
    std::size_t pos=0;
    void prepare(std::size_t n) { v.assign(std::max<std::size_t>(n,4),0.f); pos=0; }
    float read(float samples) const noexcept {
        const auto n=v.size(); if(n<4) return 0.f;
        samples=std::clamp(samples,1.f,static_cast<float>(n-2));
        const auto whole=static_cast<std::size_t>(samples);
        const auto i=pos>=whole?pos-whole:pos+n-whole, j=i?i-1:n-1;
        return mix(v[i],v[j],samples-static_cast<float>(whole));
    }
    void write(float x) noexcept { v[pos]=x; if(++pos==v.size()) pos=0; }
};

// 65-tap windowed sinc, four polyphase interpolation branches and full
// decimation FIR. Two 32-sample high-rate group delays => 16 base-rate samples.
struct Oversampler {
    static constexpr int factor=4, taps=65, latency=16;
    std::array<float,taps> h{};
    // Mirrored histories keep every FIR read contiguous, with identical tap order.
    std::array<float,taps*2> hi{};
    std::array<float,34> lo{};
    int inputPos=0,highPos=0;
    void prepare() noexcept {
        hi.fill(0); lo.fill(0); inputPos=highPos=0;
        float sum=0;
        for(int i=0;i<taps;++i){
            const float n=static_cast<float>(i-32), fc=.109f;
            const float sinc=n==0?2*fc:std::sin(2*pi*fc*n)/(pi*n);
            const float w=.42f-.5f*std::cos(2*pi*i/64.f)+.08f*std::cos(4*pi*i/64.f);
            h[static_cast<std::size_t>(i)]=sinc*w; sum+=sinc*w;
        }
        for(auto& v:h) v/=sum;
    }
    template<class Nonlin> float process(float x,Nonlin&& fn) noexcept {
        lo[inputPos]=lo[inputPos+17]=x;
        float out=0;
        for(int phase=0;phase<factor;++phase){
            float up=0; int j=inputPos+17;
            for(int k=phase;k<taps;k+=factor) {
                up += h[static_cast<std::size_t>(k)]*lo[static_cast<std::size_t>(j)];
                --j;
            }
            const float value=fn(up*factor);hi[highPos]=hi[highPos+taps]=value;
            if(phase==0) {
                int z=highPos+taps;
                for(int k=0;k<taps;++k){ out+=h[static_cast<std::size_t>(k)]*hi[static_cast<std::size_t>(z)]; --z; }
            }
            if(++highPos==taps) highPos=0;
        }
        if(++inputPos==17)inputPos=0;
        return out;
    }
};

struct AmpProfile {
    float preGain, powerDrive, preHP, preLP, bassShape, midShape, highShape, sagStrength, asym;
};
inline constexpr std::array<AmpProfile,8> amps {{
    {1.00f,1.05f,90,5900, .96f,.83f,1.08f,.72f,.075f},
    {1.12f,1.12f,62,5100,1.13f,.94f, .91f,.88f,.11f},
    {1.28f,1.25f,70,4900,1.12f,1.15f,.95f,1.1f,.15f},
    {1.48f,1.05f,100,5300,.97f,1.24f,.89f,.70f,.13f},
    {1.36f,1.28f,115,6700,.92f,1.23f,1.08f,.50f,.16f},
    {.47f,.72f,65,7200,1.06f,1.02f,1.15f,.20f,.035f},
    {.65f,.85f,79,6600,1.05f,.78f,1.16f,.28f,.05f},
    {.62f,.79f,85,6100,.91f,1.08f,1.06f,.26f,.055f}
}};
struct CabProfile { float bassRes, bassQ, coneRes, coneQ, coneGain, top, warm; };
inline constexpr std::array<CabProfile,nativeCabCount> cabs {{
    {112,1.05f,2450,1.05f,.34f,6200,.10f},
    {83,1.10f,1800,1.00f,.27f,5100,.18f},
    {119,.9f,2850,1.15f,.26f,6500,.06f},
    {101,1.0f,2300,.87f,.23f,6000,.13f},
    {105,1.1f,3200,1.4f,.43f,5650,.08f},
    {143,.9f,1500,.85f,.28f,4700,.06f},
    {143,.9f,1500,.85f,.28f,4700,.06f}, // bypass: keep valid filter coefficients
    {105,1.30f,2850,1.80f,.51f,5150,.14f}, // closed Greenback 4x12
    {172,.82f,1950,.72f,.25f,4450,.08f}, // small tweed 8
    {94,.78f,3100,1.20f,.34f,7100,.10f}, // JBL 2x12 open
    {115,.94f,2700,1.28f,.45f,6450,.12f}, // Alnico 2x12
    {68,1.10f,2100,1.15f,.30f,6900,.18f}, // JBL 2x15 closed
    {151,.77f,2350,.88f,.31f,5600,.07f}, // blackface 8
    {82,1.36f,2550,1.28f,.40f,5450,.17f}, // 55 Hz free-air driver; loaded resonance estimate
    {88,1.25f,2740,1.18f,.38f,5700,.14f}, // slant baffle proxy
    {107,1.30f,2900,1.62f,.47f,5350,.12f}, // 75 Hz free-air driver
    {73,1.03f,2450,1.00f,.32f,7600,.14f}, // JBL D130F closed box proxy
    {106,.84f,2600,1.04f,.33f,6500,.12f}, // American twin open-back proxy
    {115,.95f,2200,1.05f,.35f,5250,.15f}, // P12Q open-back voicing estimate
    {100,1.25f,2600,1.4f,.44f,5800,.12f} // C12Q twin cabinet voicing estimate
}};

struct Spring {
    std::array<Ring,4> comb;
    std::array<Ring,2> allpass;
    std::array<OnePole,4> damp;
    std::array<float,4> lengths{};
    std::array<float,2> apLengths{};
    OnePole hp,lp;
    void prepare(float fs,int channel){
        const std::array<float,4> times{{.0297f,.0371f,.0411f,.0473f}};
        for(std::size_t i=0;i<4;++i){
            lengths[i]=(times[i]+channel*.0017f)*fs;
            comb[i].prepare(static_cast<std::size_t>(lengths[i])+5); damp[i]={};
        }
        apLengths={.0047f*fs,.0113f*fs};
        for(std::size_t i=0;i<2;++i) allpass[i].prepare(static_cast<std::size_t>(apLengths[i])+5);
        hp={};lp={};
    }
    float tick(float x,int type,float decay,float fs,float damping,float hpA,float lpA) noexcept {
        const bool spring=(type!=2);
        float sum=0;
        // Stable feedback gain: decay control varies effective reverberation time.
        const float g=.44f+.47f*decay;
        for(std::size_t i=0;i<4;++i){
            float y=comb[i].read(lengths[i]); float d=damp[i].lp(y,damping);
            comb[i].write(x+d*g); sum+=(i==1 && spring ? -.8f:1.f)*y;
        }
        sum*=.25f;
        for(std::size_t i=0;i<2;++i){
            const float r=allpass[i].read(apLengths[i]), a=(spring? .65f:.48f);
            const float y=r-a*sum; allpass[i].write(sum+a*y); sum=y;
        }
        (void)fs;
        return lp.lp(hp.hp(sum,hpA),lpA);
    }
};

// Analytic close-mic model. The y=0, distance=2 cm reference preserves
// the v0.6 response exactly (including the original X magnitude).
// A symmetric driver responds to radial offset; moving vertically or
// horizontally away from the dust cap reduces high-frequency on-axis energy.
struct MicSpatialCoeffs {
    float top=0,level=1,proximity=0,delaySamples=0;
};
inline MicSpatialCoeffs micSpatialCoeffs(float fs,float cabTop,float hiCut,int type,float x,float y,float distance) noexcept {
    const float r=std::min(1.35f,(y==0.f?std::abs(x):std::sqrt(x*x+y*y))*.01f);
    const float d=std::clamp(distance,2.f,100.f)-2.f,far=d/98.f;
    const float micFactor=type==1?.77f:type==2?1.15f:1.f;
    // Softened level loss approximates a finite speaker, not a point source.
    // Additional path delay is relative to the 2 cm reference; phase
    // differences between mics are intentional acoustic effects, not PDC.
    return {pole(fs,std::min(hiCut,cabTop*micFactor*(1.f-.47f*r)*(1.f-.22f*far))),
            1.f/(1.f+.014f*d),-far*(type==1?.35f:type==0?.27f:.13f),d*fs/34300.f};
}
struct MicSpatialState {
    Ring propagation;
    OnePole low;
    MicSpatialCoeffs now{};
    bool initialized=false;
    void prepare(float fs){propagation.prepare(size_t(fs*.0032f)+8);low={};initialized=false;now={};}
    void update(const MicSpatialCoeffs& t,float a) noexcept {
        if(!initialized){now=t;initialized=true;return;}
        now.top+=a*(t.top-now.top);now.level+=a*(t.level-now.level);
        now.proximity+=a*(t.proximity-now.proximity);now.delaySamples+=a*(t.delaySamples-now.delaySamples);
    }
    float tick(float x,float lowA) noexcept {
        // Warm the delay even at the close-mic reference, so motion is smooth.
        const float bass=low.lp(x,lowA);
        const float colored=(x+now.proximity*bass)*now.level;
        const float d=now.delaySamples;
        const float out=d==0.f?colored:d<=1.f?mix(colored,propagation.read(1.f),d):propagation.read(d);
        propagation.write(colored);
        return out;
    }
};
struct Channel {
    Oversampler os;
    PedalBoard board;
    circuit::AB763Amp circuitAmp;
    sss002::Amp steelString;
    bluesbreaker::Amp bluesbreakerAmp; vintage::Amp vintageAmp;
    float compSmooth=0;
    OnePole inputHP,pedalHP,pedalLP,ampHP,ampLP,ampLow,ampHigh,dc,powerEnv;
    OnePole cleanHP,cleanLP,cleanLow,cleanHigh,cleanEnv,octHP,octLP;
    OnePole cabDC,cabRoll1,cabRoll2,delayDamp,cab2Roll1,cab2Roll2;
    SVF wah,cabLowRes,cabCone,cabHighPass,cab2LowRes,cab2Cone,cab2HighPass;
    Ring rotaryLine,delayLine;
    std::array<MicSpatialState,2> micSpatial;
    float micBlend=0;bool micBlendReady=false;
    Spring spring;SpatialReverb spatial;
    float env=0,gateEnv=0,gateGain=1,idleEnv=0,idleGain=0;bool idleActive=false;
    float wahEnv=0;
    unsigned wahClock=0;
    void prepare(float fs,int index){
        *this=Channel{};
        os.prepare();board.prepare(fs*4);circuitAmp.prepare(fs*4);steelString.prepare(fs*4);bluesbreakerAmp.prepare(fs*4);vintageAmp.prepare(fs*4);
        rotaryLine.prepare(static_cast<std::size_t>(.035f*fs)+6);
        delayLine.prepare(static_cast<std::size_t>(1.0f*fs)+6);
        spring.prepare(fs,index);spatial.prepare(fs,index);
        for(auto& m:micSpatial)m.prepare(fs);
    }
};

struct EngineOptions { const RotarySettings* rotaryModel=nullptr; bool pedalsOnly=false; bool rawOutput=false; const BoardValues* board=nullptr; circuit::AmpConfig circuitAmp{}; const ExternalLane* external=nullptr; const FxValues* fx=nullptr; bool monoCore=false; const CabValues* cabExtra=nullptr; sss002::Config sss{}; bool refinedTS=false; bluesbreaker::Config bb{}; float idleThresholdDb=-100; vintage::Config vintageAmp{}; const NamToneValues* namTone=nullptr; };

class Engine {
public:
    static constexpr int latencySamples=Oversampler::latency;
    void prepare(double sampleRate) {
        fs=std::isfinite(sampleRate)?std::clamp(static_cast<float>(sampleRate),8000.f,192000.f):44100.f;
        highFs=fs*Oversampler::factor;
        physicalRotary.prepare(fs);
        lastNam=nullptr;for(auto& tone:namToneChannels)tone.prepare(fs);
        smoothA=1.f-std::exp(-1.f/(.018f*fs));
        for(int ch=0;ch<2;++ch) channels[static_cast<std::size_t>(ch)].prepare(fs,ch);
        smooth=defaults(); toInternal(smooth); target=smooth;
        first=true;fxFirst=true; fxMix.fill(1); tremPhase=rotPhase=0; rotorSpeed=3.4f; prepared=true;
        inputA=pole(fs,30); envAttack=pole(fs,85); envRelease=pole(fs,3);
        gateAttack=pole(fs,70); gateRelease=pole(fs,5); gateOpen=pole(fs,140); gateClose=pole(fs,16);
        dcA=pole(highFs,22); ampLowA=pole(highFs,245); ampHighA=pole(highFs,2100);
        envPowerA=pole(highFs,8); wahEnvA=pole(highFs,14);
        octHighA=pole(highFs,180); octLowA=pole(highFs,2600);
        delayDampA=pole(fs,2900);
    }
    void reset() { prepare(fs); }
    bool isPrepared() const noexcept { return prepared; }
    // Mono or stereo, in place. No heap allocation, locks or OS calls here.
    float physicalRotorHz()const noexcept {return physicalRotary.rotorHz();}
    float physicalRotorAngle()const noexcept {return physicalRotary.rotorAngle();}
    float physicalHornHz()const noexcept {return physicalRotary.hornHz();}
    float physicalHornAngle()const noexcept {return physicalRotary.hornAngle();}
    void process(float* const* data,int nChannels,int samples,const Values& values,EngineOptions options={}) noexcept {
        if(!prepared||nChannels<1||nChannels>2||samples<=0||data==nullptr)return;
        for(int i=0;i<nChannels;++i) if(data[i]==nullptr) return;
        for(std::size_t i=0;i<Count;++i)target[i]=safeValue(i,values[i]);
        toInternal(target);
        if(first){smooth=target; first=false;}
        if(options.rotaryModel)physicalRotary.configure(*options.rotaryModel);
        const int model=int(target[ampModel]), cab=int(target[cabModel]), mic=int(target[microphone]);
        const int pedalType=int(target[pedal]), wahType=int(target[wahMode]), revType=int(target[reverbType]);
        const bool modular=options.board&&boardValue(*options.board,modularBoard)>.5f;
        const bool externalAmp=options.external&&options.external->amp&&!options.pedalsOnly;
        const auto* capture=externalAmp?options.external->amp:nullptr;
        if(capture!=lastNam){for(auto& tone:namToneChannels)tone.prepare(fs);lastNam=capture;}
        if(externalAmp)for(auto& tone:namToneChannels)tone.configure(options.namTone?*options.namTone:NamToneValues{});
        const bool capturedCab=externalAmp&&(options.external->amp->includesCabinet()||(options.fx&&fxValue(*options.fx,namCab)>.5f));
        const auto cp=options.cabExtra?*options.cabExtra:cabDefaults();
        const bool dual=cabValue(cp,cabMode)>.5f&&nChannels==2&&!capturedCab&&!options.pedalsOnly;
        struct CabConfig {int cab=0,mic=0,mic2=0;float blend=0,gain=1;std::array<MicSpatialCoeffs,2> spatial{};ExternalCabinet* ir=nullptr;};
        std::array<CabConfig,2> cb{};
        for(int ch=0;ch<2;++ch){
            bool b=dual&&ch==1;auto& c=cb[ch];
            c.cab=nativeCabModel(cp,b,b?int(cabValue(cp,secondCab)):cab);c.mic=b?int(cabValue(cp,secondMic)):mic;
            c.mic2=int(cabValue(cp,b?secondMic2:firstMic2));c.blend=percent(cabValue(cp,b?secondBlend:firstBlend));
            c.gain=b?gain(cabValue(cp,secondLevel)):1.f;
            auto& voice=cabs[size_t(c.cab==6?5:c.cab)];
            const int slot=b?1:0;
            for(int m=0;m<2;++m){
                const auto axes=micAxes[slot][m];
                const float magnitude=m?(b?cabValue(cp,secondPos2):cabValue(cp,firstPos2)):(b?cabValue(cp,secondPosition):target[micPosition]);
                c.spatial[m]=micSpatialCoeffs(fs,voice.top,target[cabHighCut],m?c.mic2:c.mic,
                    signedMicX(magnitude,cabValue(cp,axes.side)),cabValue(cp,axes.y),cabValue(cp,axes.distance));
            }
            if(options.external&&!capturedCab&&!options.pedalsOnly)c.ir=b?options.external->cabinetB:options.external->cabinet;
        }
        const bool useCircuit=!externalAmp&&options.circuitAmp.use&&(model==0||model==1||model==6)&&!options.pedalsOnly;
        options.circuitAmp.model=model;
        const bool useVintage=!externalAmp&&options.vintageAmp.model>0&&!options.pedalsOnly;
        const bool useBB=!externalAmp&&options.bb.use&&model==7&&!options.pedalsOnly;
        const bool useSSS=!externalAmp&&options.sss.use&&model==5&&!options.pedalsOnly;
        const bool positionedDynamics=modular&&positionedBoardDynamics(*options.board);
        const float boardGate=modular&&!positionedDynamics&&pedalEnabled(*options.board,0)?boardValue(*options.board,gateThresh):0;
        const float boardComp=modular&&!positionedDynamics&&pedalEnabled(*options.board,1)?boardValue(*options.board,compAmount):0;
        FxValues f=options.fx?*options.fx:fxDefaults();
        std::array<float,4> fxTarget{};for(size_t i=0;i<4;++i)fxTarget[i]=fxValue(f,FxParam(i));
        for(int i=0;i<3;++i)if(!fxInstalled(f,i))fxTarget[size_t(i)]=0;
        // Old legacy projects retain their original effect order; explicit reorder opts in.
        const auto sequence=options.rotaryModel||fxValue(f,fxLegacyOrder)>.5f?effectOrder(f):effectOrders[0];
        const bool reordered=sequence!=effectOrders[0];
        if(fxFirst){fxMix=fxTarget;fxFirst=false;}
        const int spatialType=int(fxValue(f,spaceType));
        const bool mono=options.monoCore&&nChannels==2;
        const bool idleEnabled=!options.pedalsOnly&&options.idleThresholdDb>-99.5f;
        const float idleThreshold=gain(std::clamp(options.idleThresholdDb,-100.f,-30.f));
        const float idleRelease=pole(fs,6.f),idleOpen=pole(fs,250.f),idleClose=pole(fs,8.f);
        const auto& amp=amps[static_cast<std::size_t>(model)];
        const auto& cleanAmp=amps[5];
        const float preHP=pole(highFs,amp.preHP), preLP=pole(highFs,amp.preLP);
        const float cleanH=pole(highFs,cleanAmp.preHP), cleanL=pole(highFs,cleanAmp.preLP);
        const float pedalH=pole(highFs,pedalType==1?630.f:pedalType==2?710.f:120.f);
        const float pedalL=pole(highFs, 950.f+target[pedalTone]*440.f);
        const float cabDCA=pole(fs,26), micLowA=pole(fs,180);
        const float rvDamp=pole(fs,revType==2?3700.f:2300.f);
        const float rvHP=pole(fs,revType==2?130.f:250.f), rvLP=pole(fs,revType==2?5000.f:3800.f);
        for(int ch=0;ch<nChannels;++ch){
            auto& s=channels[static_cast<std::size_t>(ch)];
            if(modular)s.board.configure(*options.board,options.refinedTS);
            if(useCircuit&&!useVintage&&(!mono||ch==0))s.circuitAmp.configure(options.circuitAmp,target[bass]*.1,target[mid]*.1,target[treble]*.1);
            if(useVintage&&(!mono||ch==0))s.vintageAmp.configure(options.vintageAmp,target[bass]*.1,target[mid]*.1,target[treble]*.1);
            if(useBB&&!useVintage&&(!mono||ch==0))s.bluesbreakerAmp.configure(options.bb,target[bass]*.1,target[mid]*.1,target[treble]*.1);
            if(useSSS&&!useVintage&&(!mono||ch==0))s.steelString.configure(options.sss,target[bass]*.1,target[mid]*.1,target[treble]*.1,target[drive]*.1);
            if(spatialType)s.spatial.configure(spatialType,fxValue(f,spaceSize),target[reverbDecay],fxValue(f,spaceDamp),fxValue(f,spaceLow),fxValue(f,spaceHigh),fxValue(f,preDelay));
            const auto& c=cb[ch];const auto& cabVoice=cabs[size_t(c.cab==6?5:c.cab)];
            s.cabLowRes.tune(fs,cabVoice.bassRes,cabVoice.bassQ);
            s.cabCone.tune(fs,cabVoice.coneRes,cabVoice.coneQ);
            s.cabHighPass.tune(fs,target[cabLowCut],.76f);
            if(!c.ir&&(c.blend>0||s.micBlend>0)){s.cab2LowRes.tune(fs,cabVoice.bassRes,cabVoice.bassQ);s.cab2Cone.tune(fs,cabVoice.coneRes,cabVoice.coneQ);s.cab2HighPass.tune(fs,target[cabLowCut],.76f);}
        }
        // Preserve all smoothing operations during automation; skip only settled blocks.
        const bool moving=smooth!=target;
        for(int i=0;i<samples;++i){
            if(moving)for(std::size_t k=0;k<Count;++k){
                if(specs[k].choices) smooth[k]=target[k];
                else smooth[k]+=smoothA*(target[k]-smooth[k]);
            }
            for(size_t k=0;k<4;++k)fxMix[k]+=smoothA*(fxTarget[k]-fxMix[k]);
            if(options.rotaryModel)physicalRotary.advance();
            rotorSpeed+=smoothA*.16f*(smooth[rotaryRate]-rotorSpeed);
            tremPhase+=2*pi*smooth[tremoloRate]/fs;
            rotPhase+=2*pi*rotorSpeed/fs;
            if(tremPhase>=2*pi)tremPhase-=2*pi;
            if(rotPhase>=2*pi)rotPhase-=2*pi;
            const float tremDepth=.83f*percent(smooth[tremolo])*fxMix[0];
            const float tremGain=tremDepth==0?1.f:1.f-tremDepth*(.5f+.5f*std::sin(tremPhase));
            const float depth=percent(smooth[rotary])*fxMix[3], wetDelay=percent(smooth[delay])*fxMix[1], wetRev=(revType==0&&spatialType==0?0.f:percent(smooth[reverb]))*fxMix[2];
            float sharedCore=0;
            for(int ch=0;ch<nChannels;++ch){
                auto& s=channels[static_cast<std::size_t>(ch)];
                float x=0;
                if(mono&&ch==1)x=sharedCore;else{
                const float di=clean(data[ch][i]);
                x=s.inputHP.hp(di*smooth[input],inputA);
                if(idleEnabled){
                    float a=std::abs(di);
                    s.idleEnv=std::max(a,s.idleEnv+idleRelease*(a-s.idleEnv));
                    if(!s.idleActive){s.idleGain=s.idleEnv>=idleThreshold?1.f:0.f;s.idleActive=true;}
                    const float goal=std::clamp((s.idleEnv-idleThreshold*.70f)/(idleThreshold*.30f),0.f,1.f);
                    s.idleGain+=(goal>s.idleGain?idleOpen:idleClose)*(goal-s.idleGain);
                }else if(s.idleActive){s.idleGain+=idleOpen*(1.f-s.idleGain);if(s.idleGain>.99999f){s.idleActive=false;s.idleGain=1.f;s.idleEnv=0;}}
                const float av=std::abs(x);
                s.env+=(av>s.env?envAttack:envRelease)*(av-s.env);
                s.gateEnv+=(av>s.gateEnv?gateAttack:gateRelease)*(av-s.gateEnv);
                const float gateAmount=modular?boardGate:smooth[gate];
                const float threshold=.0005f+.03f*percent(gateAmount);
                float request=gateAmount<=.01f?1.f:std::clamp((s.gateEnv-threshold)/(threshold+.00001f),0.f,1.f);
                s.gateGain+=(request>s.gateGain?gateOpen:gateClose)*(request-s.gateGain);
                if(modular){const float c=boardComp; s.compSmooth+=smoothA*(c-s.compSmooth);}
                if(!positionedDynamics)x*=s.gateGain/(1.f+percent(modular?s.compSmooth:smooth[compression])*8.f*std::max(0.f,s.env-.075f));
                x=s.os.process(x,[&](float v) noexcept {
                    float cleanInput=v;
                    if(modular){v=s.board.tick(v);}
                    else{
                    // Resonant wah sweeps before clipping; expression via host automation.
                    if(wahType!=0){
                        s.wahEnv+=wahEnvA*(std::abs(v)-s.wahEnv);
                        if((s.wahClock++&15u)==0u){
                            const float pos=wahType==1?percent(smooth[wahPosition]):std::clamp(s.wahEnv*5.f,0.f,1.f);
                            s.wah.tune(highFs,320.f*std::pow(6.1f,pos),3.0f);
                        }
                        v=mix(v,s.wah.tick(v).band*2.15f,percent(smooth[wahMix]));
                    }
                    // Parallel path takes the post-wah signal before the dirt pedals.
                    cleanInput=v;
                    const float octaveAmount=percent(smooth[octave]);
                    float oct=s.octHP.hp(v,octHighA);
                    oct=s.octLP.lp(std::abs(oct)*1.9f,octLowA);
                    if(octaveAmount>0.f)v=mix(v,oct,octaveAmount*.84f);
                    if(pedalType!=0){
                        const float pd=smooth[pedalDrive];
                        const float tight=s.pedalHP.hp(v,pedalH);
                        if(pedalType==1||pedalType==2){
                            // Frequency-selective feedback-clipping approximation.
                            const float staged=v+(pedalType==1?1.2f:1.45f)*tight*(.65f+pd*.40f);
                            v=mix(v,squash(staged*(1.15f+pd*.40f),.015f),.84f);
                        } else if(pedalType==3||pedalType==4){
                            const float off=pedalType==3?.23f:.095f;
                            v=squash((v+.20f*tight)*(3.0f+pd*1.05f),off)*.82f;
                        } else v*=1.f+pd*.13f;
                        v=s.pedalLP.lp(v,pedalL)*smooth[pedalLevel];
                    }
                    v*=smooth[boost];
                    cleanInput*=std::sqrt(smooth[boost]);
                    }
                    if(options.pedalsOnly||externalAmp)return v;
                    auto stage=[&](float sig,const AmpProfile& a,bool cleanPath) noexcept {
                        auto& hp=cleanPath?s.cleanHP:s.ampHP; auto& lp=cleanPath?s.cleanLP:s.ampLP;
                        auto& lo=cleanPath?s.cleanLow:s.ampLow; auto& hi=cleanPath?s.cleanHigh:s.ampHigh;
                        auto& e=cleanPath?s.cleanEnv:s.powerEnv;
                        sig=hp.hp(sig,cleanPath?cleanH:preHP);
                        const float d=cleanPath?2.15f:(.9f+smooth[drive]*.66f);
                        const float asym=a.asym+(percent(smooth[bias])-.5f)*.20f;
                        sig=squash(sig*d*a.preGain,asym);
                        sig=lp.lp(sig,cleanPath?cleanL:preLP);
                        const float low=lo.lp(sig,ampLowA), high=hi.hp(sig,ampHighA), middle=sig-low-high;
                        sig=low*a.bassShape*(.42f+.116f*smooth[bass])
                            +middle*a.midShape*(.38f+.124f*smooth[mid])
                            +high*a.highShape*(.38f+.105f*smooth[treble]+.035f*smooth[presence]);
                        const float power=.45f+.18f*smooth[master];
                        const float sagAmt=percent(smooth[sag])*a.sagStrength;
                        const float envelope=e.lp(std::abs(sig),envPowerA);
                        const float supply=1.f/(1.f+sagAmt*envelope*1.8f);
                        return squash(sig*power*a.powerDrive*supply,-asym*.3f)*(.48f+.052f*smooth[master]);
                    };
                    if(useVintage)return s.dc.hp(s.vintageAmp.tick(v,smooth[drive]*.1,smooth[master]*.1,smooth[presence]*.1,percent(smooth[sag]),percent(smooth[bias])),dcA);
                    if(useBB)return s.dc.hp(s.bluesbreakerAmp.tick(v,smooth[drive]*.1,smooth[master]*.1,smooth[presence]*.1,percent(smooth[sag]),percent(smooth[bias])),dcA);
                    if(useSSS)return s.dc.hp(s.steelString.tick(v,smooth[master]*.1,smooth[presence]*.1,percent(smooth[sag]),percent(smooth[bias])),dcA);
                    const float dirt=useCircuit?s.circuitAmp.tick(v,smooth[drive]*.1,smooth[master]*.1,smooth[presence]*.1,percent(smooth[sag]),percent(smooth[bias])):stage(v,amp,false);
                    const float clear=useCircuit&&smooth[blend]==0&&target[blend]==0?0.f:stage(cleanInput,cleanAmp,true);
                    return s.dc.hp(mix(dirt,clear,percent(smooth[blend])),dcA);
                });
                if(externalAmp)x=namToneChannels[size_t(ch)].tick(clean(options.external->amp->tick(x,ch)));
                if(s.idleActive)x*=s.idleGain;
                sharedCore=x;}
                if(options.pedalsOnly){data[ch][i]=x;continue;}
                float rotaryWet=0;
                if(options.rotaryModel&&!capturedCab){auto split=physicalRotary.tick(x,ch);x=fxMix[3]>=1.f?split.stationary:mix(x,split.stationary,fxMix[3]);rotaryWet=split.rotor*fxMix[3];}
                const auto& c=cb[ch];
                if(c.ir)x=clean(c.ir->tick(x,ch))*c.gain;
                else if(c.cab!=6&&!capturedCab){
                    const auto& voice=cabs[size_t(c.cab)];
                    const float dry=x;
                    x=s.cabHighPass.tick(x).hi;
                    const float bassBand=s.cabLowRes.tick(x).band, coneBand=s.cabCone.tick(x).band;
                    x+=voice.warm*bassBand+voice.coneGain*coneBand;
                    auto& m1=s.micSpatial[0];m1.update(c.spatial[0],smoothA);
                    x=s.cabRoll2.lp(s.cabRoll1.lp(x,m1.now.top),std::min(.99f,m1.now.top*1.38f));
                    x*=c.mic==1?.96f:1.f;x=m1.tick(x,micLowA);
                    if(!s.micBlendReady){s.micBlend=c.blend;s.micBlendReady=true;}
                    else s.micBlend+=smoothA*(c.blend-s.micBlend);
                    if(s.micBlend>1.e-6f||c.blend>0){
                        float y=s.cab2HighPass.tick(dry).hi;const float lb=s.cab2LowRes.tick(y).band,hb=s.cab2Cone.tick(y).band;
                        y+=voice.warm*lb+voice.coneGain*hb;
                        auto& m2=s.micSpatial[1];m2.update(c.spatial[1],smoothA);
                        y=s.cab2Roll2.lp(s.cab2Roll1.lp(y,m2.now.top),std::min(.99f,m2.now.top*1.38f));y*=c.mic2==1?.96f:1.f;
                        y=m2.tick(y,micLowA);x=mix(x,y,s.micBlend);
                    }else s.micBlend=0;
                    x*=c.gain;
                }else if(!capturedCab)x*=c.gain;
                auto delayStage=[&](float v) noexcept {
                    const float delayed=s.delayLine.read(smooth[delayTime]*.001f*fs);
                    s.delayLine.write(v+s.delayDamp.lp(delayed,delayDampA)*percent(smooth[feedback])*.93f);
                    return mix(v,delayed,wetDelay*.65f);
                };
                auto reverbStage=[&](float v) noexcept {
                    const float verb=spatialType?s.spatial.tick(v):s.spring.tick(v,revType,percent(smooth[reverbDecay]),fs,rvDamp,rvHP,rvLP);
                    return mix(v,verb,wetRev*.62f);
                };
                if(!reordered){
                    // Exact original operation order, including legacy rotary.
                    x=(s.cabDC.hp(x,cabDCA)+rotaryWet)*tremGain;
                    if(!options.rotaryModel&&!capturedCab){
                        const float phase=rotPhase+(ch==1?pi*.83f:0.f);
                        const float rotating=s.rotaryLine.read((.0035f+.0019f*std::sin(phase))*fs);
                        s.rotaryLine.write(x);
                        x=mix(x,rotating*(.74f+.26f*std::cos(phase)),depth*.83f);
                    }else s.rotaryLine.write(x);
                    x=delayStage(x);x=reverbStage(x);
                }else{
                    x=s.cabDC.hp(x,cabDCA)+rotaryWet;
                    // In explicitly reordered legacy chains keep rotary ahead of
                    // the post-cabinet rack. The original sequence above is unchanged.
                    if(!options.rotaryModel&&!capturedCab){
                        const float phase=rotPhase+(ch==1?pi*.83f:0.f);
                        const float rotating=s.rotaryLine.read((.0035f+.0019f*std::sin(phase))*fs);
                        s.rotaryLine.write(x);x=mix(x,rotating*(.74f+.26f*std::cos(phase)),depth*.83f);
                    }else s.rotaryLine.write(x*tremGain);
                    for(int stage:sequence){
                        if(stage==0)x*=tremGain;
                        else if(stage==1)x=delayStage(x);
                        else x=reverbStage(x);
                    }
                }
                data[ch][i]=options.rawOutput?x*smooth[output]:limiter(x*smooth[output]);
            }
        }
    }
private:
    static void toInternal(Values& v) noexcept {
        for(Param id:{input,pedalLevel,boost,output})v[id]=gain(v[id]);
    }
    std::array<Channel,2> channels{};
    std::array<NamToneChannel,2> namToneChannels{};
    const ExternalAmp* lastNam=nullptr;
    RotaryCabinet physicalRotary;
    Values smooth{},target{};
    float fs=44100,highFs=176400,smoothA=.001f;
    float inputA=0,envAttack=0,envRelease=0,gateAttack=0,gateRelease=0,gateOpen=0,gateClose=0;
    float dcA=0,ampLowA=0,ampHighA=0,envPowerA=0,wahEnvA=0,octHighA=0,octLowA=0,delayDampA=0;
    float tremPhase=0,rotPhase=0,rotorSpeed=3.4f;
    bool prepared=false,first=true,fxFirst=true;std::array<float,4> fxMix{{1,1,1,1}};
};
} // namespace srv
