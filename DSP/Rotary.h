#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <vector>

namespace srv {
// A standalone, mono-speaker / slotted-drum acoustic model. This is an
// engineered approximation, not an impulse-response capture or measured motor.
enum class RotaryRoute { Off, Parallel, Crossover, Only };
enum class MotorMode { Stop, Slow, Fast, Custom };
struct RotarySettings {
    RotaryRoute route=RotaryRoute::Off;
    MotorMode speed=MotorMode::Fast;
    float customHz=3.4f, amount=.75f, width=.90f, angleDeg=90.f, distance=.35f;
    float depth=.85f, lowHz=280.f, highHz=3700.f, rampUp=1.2f, rampDown=2.0f;
    int model=0;float direct=.35f,azimuth=0,height=.5f,room=.2f;
    // Type 0 retains the original transfer function. Only enhanced rotary
    // models use these optical/acoustic microphone-profile settings.
    int micType=0,hornMicType=0;bool separateMics=false;
    float hornAzimuth=0.f,hornHeight=.5f,hornDistance=.35f;
    float drumLevelDb=0.f,hornLevelDb=0.f,drumPan=0.f,hornPan=0.f;
};
class RotaryCabinet {
    static constexpr float p=3.14159265358979323846f;
    struct Pole {
        float z=0;
        float lp(float x,float a) noexcept {z+=a*(x-z);return z;}
    };
    struct Line {
        std::vector<float> buf;
        size_t w=0;
        void prepare(size_t n){buf.assign(n,0);w=0;}
        void write(float x) noexcept {buf[w]=x;if(++w==buf.size())w=0;}
        float read(float delay)const noexcept {
            const auto n=buf.size(); if(n<4)return 0;
            const float d=std::clamp(delay,1.f,float(n-2));
            size_t i=size_t(d); float f=d-float(i);
            return buf[(w+n-i)%n]*(1-f)+buf[(w+n-i-1)%n]*f;
        }
    };
    struct MicColour {
        Pole dc,body,presence,top,ribbonTop,condTop;
        float tick(float x,const std::array<float,3>& w,const std::array<float,6>& a) noexcept {
            // Explicit fast path: never filter original presets.
            if(w[0]==0.f&&w[1]==0.f&&w[2]==0.f)return x;
            const float hp=x-dc.lp(x,a[0]);
            const float warm=body.lp(hp,a[1]),pres=presence.lp(hp,a[2])-warm;
            const float dyn=top.lp(hp+.32f*pres,a[3])*.97f;
            const float ribbon=ribbonTop.lp(hp+.12f*warm,a[4])*.98f;
            const float condenser=condTop.lp(hp+.16f*(hp-warm),a[5])*.96f;
            return x+w[0]*(dyn-x)+w[1]*(ribbon-x)+w[2]*(condenser-x);
        }
    };
    struct Mic {
        Pole lo,hi,speakerHP,speakerLP,cone,shadow,reflection;
        Line line,hornLine;
        Pole enhancedHP,enhancedLP,split,drumShadow,hornShadow,roomLP;
        MicColour drumColour,hornColour;
    };
    std::array<Mic,2> m{};
    RotarySettings cfg{};
    float fs=48000, phase=0, speed=0, amount=0, width=0, angle=90, distance=.35f, depth=.85f;
    float targetSpeed=0, speedCoeff=0, sm=0, lowA=0,highA=0,spH=0,spL=0,coneA=0,shadowA=0,reflA=0;
    bool first=true;
    float hornPhase=0,hornSpeed=0,hornTarget=0,hornCoeff=0;
    float enhHP=0,enhLP=0,splitA=0,shadeA=0,hornShadeA=0,roomA=0;
    float direct=.35f,azimuth=0,height=.5f,room=.2f;
    std::array<float,6> micCoeffs{};
    std::array<float,3> drumVoice{},hornVoice{};
    float separate=0,hornAzimuth=0,hornHeight=.5f,hornDistance=.35f,drumGainTrim=1,hornGainTrim=1,drumPan=0,hornPan=0;
    float drumGainTarget=1,hornGainTarget=1;
    static float sat(float x,float a,float b,float def) noexcept {return std::isfinite(x)?std::clamp(x,a,b):def;}
    float pole(float hz) const noexcept {return 1-std::exp(-2*p*std::clamp(hz,10.f,fs*.45f)/fs);}
public:
    struct Split { float stationary, rotor; };
    void prepare(float rate){
        fs=rate;phase=0;speed=0;amount=0;first=true; sm=pole(12);
        hornPhase=0;hornSpeed=0;
        micCoeffs={pole(65),pole(700),pole(3500),pole(6200),pole(4300),pole(12500)};
        drumVoice={};hornVoice={};separate=0;drumGainTrim=hornGainTrim=drumGainTarget=hornGainTarget=1;drumPan=hornPan=0;
        for(auto& c:m){c=Mic{};c.line.prepare(size_t(fs*.055f)+8);c.hornLine.prepare(size_t(fs*.055f)+8);}
        splitA=pole(800);shadeA=pole(950);hornShadeA=pole(1800);roomA=pole(2400);
        spH=pole(115);spL=pole(4850);coneA=pole(1050);shadowA=pole(1050);reflA=pole(2300);
    }
    void configure(const RotarySettings& s) noexcept {
        cfg=s;
        cfg.model=std::clamp(s.model,0,2);
        cfg.direct=sat(s.direct,0,1,.35f);cfg.azimuth=sat(s.azimuth,-180,180,0);
        cfg.height=sat(s.height,0,1,.5f);cfg.room=sat(s.room,0,1,.2f);
        cfg.micType=std::clamp(s.micType,0,3);cfg.hornMicType=std::clamp(s.hornMicType,0,3);
        cfg.separateMics=s.separateMics&&cfg.model==2;
        cfg.hornAzimuth=sat(s.hornAzimuth,-180,180,0);cfg.hornHeight=sat(s.hornHeight,0,1,.5f);cfg.hornDistance=sat(s.hornDistance,.08f,1.8f,.35f);
        cfg.drumLevelDb=sat(s.drumLevelDb,-60,6,0);cfg.hornLevelDb=sat(s.hornLevelDb,-60,6,0);
        cfg.drumPan=sat(s.drumPan,-1,1,0);cfg.hornPan=sat(s.hornPan,-1,1,0);
        drumGainTarget=std::pow(10.f,cfg.drumLevelDb*.05f);hornGainTarget=std::pow(10.f,cfg.hornLevelDb*.05f);
        if(cfg.model){enhHP=pole(cfg.model==1?105.f:72.f);enhLP=pole(cfg.model==1?4700.f:6800.f);}
        cfg.amount=sat(s.amount,0,1,.75f);cfg.depth=sat(s.depth,0,1,.85f);
        cfg.width=sat(s.width,0,1,.9f);cfg.angleDeg=sat(s.angleDeg,0,180,90);
        cfg.distance=sat(s.distance,.08f,1.8f,.35f);
        float lo=sat(s.lowHz,100,800,280), hi=sat(s.highHz,1200,6500,3700);
        lowA=pole(lo); highA=pole(hi);
        switch(s.speed){
            case MotorMode::Stop:targetSpeed=0;break;
            case MotorMode::Slow:targetSpeed=40.f/60;break;
            case MotorMode::Fast:targetSpeed=340.f/60;break;
            default:targetSpeed=sat(s.customHz,.15f,8,3.4f);break;
        }
        // Time constant defined as time to ~95% of the requested speed.
        const float t=targetSpeed>speed?sat(s.rampUp,.1f,6,1.2f):sat(s.rampDown,.1f,8,2.f);
        speedCoeff=1-std::exp(-3.f/(fs*t));
        if(cfg.model){
            hornTarget=targetSpeed*(s.speed==MotorMode::Slow?1.20f:1.1765f);
            const float ht=(hornTarget>hornSpeed?sat(s.rampUp,.1f,6,1.2f):sat(s.rampDown,.1f,8,2.f))*.46f;
            hornCoeff=1-std::exp(-3.f/(fs*ht));
        }
        if(first){speed=targetSpeed;amount=cfg.amount;width=cfg.width;angle=cfg.angleDeg;distance=cfg.distance;depth=cfg.depth;hornSpeed=hornTarget;direct=cfg.direct;azimuth=cfg.azimuth;height=cfg.height;room=cfg.room;
            separate=cfg.separateMics?1.f:0.f;hornAzimuth=cfg.hornAzimuth;hornHeight=cfg.hornHeight;hornDistance=cfg.hornDistance;
            drumGainTrim=drumGainTarget;hornGainTrim=hornGainTarget;drumPan=cfg.drumPan;hornPan=cfg.hornPan;
            for(int j=0;j<3;++j){drumVoice[j]=cfg.micType==j+1?1.f:0.f;hornVoice[j]=(cfg.separateMics?cfg.hornMicType:cfg.micType)==j+1?1.f:0.f;}
            first=false;}
    }
    void advance() noexcept {
        speed+=speedCoeff*(targetSpeed-speed);phase+=2*p*speed/fs;
        if(phase>=2*p)phase-=2*p;
        amount+=sm*(cfg.amount-amount);width+=sm*(cfg.width-width);
        angle+=sm*(cfg.angleDeg-angle);distance+=sm*(cfg.distance-distance);depth+=sm*(cfg.depth-depth);
        if(cfg.model){
            hornSpeed+=hornCoeff*(hornTarget-hornSpeed);hornPhase+=2*p*hornSpeed/fs;
            if(hornPhase>=2*p)hornPhase-=2*p;
            direct+=sm*(cfg.direct-direct);azimuth+=sm*(cfg.azimuth-azimuth);height+=sm*(cfg.height-height);room+=sm*(cfg.room-room);
            // Smoothed parameter/type changes avoid hard switching clicks.
            auto approach=[&](float& v,float goal){v+=sm*(goal-v);if(std::abs(v-goal)<1e-6f)v=goal;};
            approach(separate,cfg.separateMics?1.f:0.f);approach(hornAzimuth,cfg.hornAzimuth);approach(hornHeight,cfg.hornHeight);approach(hornDistance,cfg.hornDistance);
            approach(drumGainTrim,drumGainTarget);approach(hornGainTrim,hornGainTarget);approach(drumPan,cfg.drumPan);approach(hornPan,cfg.hornPan);
            for(int j=0;j<3;++j){approach(drumVoice[j],cfg.micType==j+1?1.f:0.f);approach(hornVoice[j],(cfg.separateMics?cfg.hornMicType:cfg.micType)==j+1?1.f:0.f);}
        }
    }
    float rotorHz()const noexcept{return speed;}
    float rotorAngle()const noexcept{return phase;}
    float hornHz()const noexcept{return hornSpeed;}
    float hornAngle()const noexcept{return hornPhase;}
    Split tickEnhanced(float x,int channel) noexcept {
        auto& c=m[size_t(channel)];
        const float lo=c.lo.lp(x,lowA),up=x-lo,mid=c.hi.lp(up,highA);
        const float send=cfg.route==RotaryRoute::Crossover?mid:x;
        const float wetMix=cfg.route==RotaryRoute::Only?1.f:amount*(1-direct);
        const float dry=cfg.route==RotaryRoute::Only?0.f:cfg.route==RotaryRoute::Crossover?x-mid*wetMix:x*(1-wetMix);
        const float sp=c.enhancedLP.lp(send-c.enhancedHP.lp(send,enhHP),enhLP);
        const float low=cfg.model==2?c.split.lp(sp,splitA):sp,high=cfg.model==2?sp-low:0.f;
        const float micAngle=(azimuth+(channel==0?1.f:-1.f)*angle*.5f*width)*p/180.f;
        auto port=[&](Line& line,Pole& shade,float sample,float theta,float radius,float air,float h,float selectedDistance) {
            const float facing=std::cos(theta);
            const float r=radius*depth,dist=std::max(.08f,selectedDistance);
            const float path=std::sqrt(std::max(.0025f,dist*dist+r*r-2*dist*r*facing));
            const float d=1.f+path*fs/343.f;
            line.write(sample);
            const float v=line.read(d),shadow=shade.lp(v,air);
            const float open=std::clamp(.59f+.38f*depth*facing,.12f,1.f);
            const float amp=std::clamp(.72f+depth*(.25f*facing+.06f*std::cos(2*theta)),.22f,1.12f);
            const float gain=(.65f+.35f/(1+dist))*h;
            const float reflect=line.read(d+fs*.0026f);
            return gain*(amp*(shadow+(v-shadow)*open)+room*.27f*reflect);
        };
        // Height controls relative drum / horn pickup; on a single rotor it
        // models moving towards the upper or lower port, without a phantom horn.
        const float drumGain=cfg.model==2?1.25f-.65f*height:1.f-.23f*std::abs(height-.5f);
        float drum=port(c.line,c.drumShadow,low,phase+micAngle,.16f,shadeA,drumGain,distance);
        drum=c.drumColour.tick(drum,drumVoice,micCoeffs);
        auto balance=[&](float pan){return channel==0?std::min(1.f,1.f-pan):std::min(1.f,1.f+pan);};
        if(separate>0.f)drum*=1.f+separate*(drumGainTrim*balance(drumPan)-1.f);
        float wet=drum;
        if(cfg.model==2){
            // Shared remains the historical single virtual position. In split
            // mode each port has independent pickup coordinates and voicing.
            float angleH=micAngle,heightH=height,distH=distance;
            if(separate>0.f){
                angleH+=separate*(hornAzimuth-azimuth)*p/180.f;
                heightH+=separate*(hornHeight-height);distH+=separate*(hornDistance-distance);
            }
            float horn=port(c.hornLine,c.hornShadow,high,hornPhase-angleH,.09f,hornShadeA,.55f+.95f*heightH,distH);
            horn=c.hornColour.tick(horn,hornVoice,micCoeffs);
            if(separate>0.f)horn*=1.f+separate*(hornGainTrim*balance(hornPan)-1.f);
            wet+=horn;
        }
        return{dry,wet*wetMix};
    }
    Split tick(float x,int channel) noexcept {
        if(cfg.route==RotaryRoute::Off)return{x,0};
        if(cfg.model>0)return tickEnhanced(x,channel);
        auto& c=m[size_t(channel)];
        // Complementary, sample-exact low + mid + high split before cabinet
        // coloration. Crossover frequencies remain adjustable because wiring/load varies.
        const float low=c.lo.lp(x,lowA), upper=x-low;
        const float mid=c.hi.lp(upper,highA), high=upper-mid;
        const float send=cfg.route==RotaryRoute::Crossover?mid:x;
        float dry=x;
        if(cfg.route==RotaryRoute::Only) dry=0;
        else if(cfg.route==RotaryRoute::Crossover)dry=low+high+mid*(1-amount);
        else dry=x*(1-.65f*amount);
        const float sp=c.speakerLP.lp(send-c.speakerHP.lp(send,spH),spL);
        // Cone character, frequency-dependent shadowing, and acoustic travel
        // time of a ~15-inch drum opening observed at two side ports.
        const float cone=sp+.21f*(sp-c.cone.lp(sp,coneA));
        const float offset=(channel==0?1.f:-1.f)*angle*p/180.f*width;
        const float theta=phase+offset;
        const float facing=std::cos(theta);
        const float facing2=std::cos(theta*2.f+.35f);
        const float directivity=std::clamp(.60f+depth*(.29f*facing+.10f*facing2),.13f,1.05f);
        const float path=std::max(.035f,distance+.16f*(1-depth*facing));
        const float d=path*fs/343.f+1.f;
        c.line.write(cone);
        // Ring::read addresses the next write slot: offset one sample.
        const float direct=c.line.read(d);
        const float shaded=c.shadow.lp(direct,shadowA);
        const float bright=std::clamp(.58f+.39f*depth*facing,.05f,1.f);
        const float diffracted=shaded+(direct-shaded)*bright;
        const float reflection=c.reflection.lp(c.line.read(d+fs*(.0017f+.0006f*std::sin(theta))),reflA);
        // Opposite port / cabinet reflection keeps the sound from collapsing
        // into a simple pan. Distance attenuates close vs room sound.
        const float wet=(diffracted*directivity+.17f*reflection*(1-.4f*facing))
                        *(.62f+.38f/(1+distance))*.98f;
        return{dry,wet*(cfg.route==RotaryRoute::Only?1.f:amount)};
    }
};
}
