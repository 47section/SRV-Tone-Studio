#pragma once
#include "CircuitModels.h"

// Reduced-order circuit models: idealized op amp stages, physical RC
// networks and nonlinear diode KCL. References and limitations in Docs.
// No measured hardware/individual unit calibration is claimed.
namespace srv::drivepedals {
using circuit::RC;
struct FeedbackClip {
    double prev=0;
    // Solve i = v/R + I_D(v) with independently selectable diode
    // stacks. 1N4148 nominal Is/n; no arbitrary static tanh substitute.
    double tick(double current,double r,int positive,int negative) noexcept {
        double lo=-3.8,hi=3.8,v=std::clamp(prev,lo,hi);
        constexpr double is=2.52e-9,vt=1.75*.02585;
        const double a=positive*vt,b=negative*vt;
        if(std::abs(current)>1e-8 && v*current<=0)
            v=std::clamp((current>0?a:-b)*std::log1p(std::abs(current)/is),lo,hi);
        for(int k=0;k<10;++k){
            const double ep=std::exp(std::clamp(v/a,-40.,40.)),en=std::exp(std::clamp(-v/b,-40.,40.));
            const double f=v/r+is*(ep-en)-current;
            if(std::abs(f)<1e-11)break;
            if(f>0)hi=v;else lo=v;
            const double n=v-f/(1/r+is*(ep/a+en/b));
            v=n>lo&&n<hi?n:(lo+hi)*.5;
        }
        prev=v;return v;
    }
};
struct BluesBreaker {
    // Original black enclosure, 4k7/3k3 / 47p variant, 4 x 1N4148.
    double fs=192000;RC in,leg1,leg2,feedback,inter,tone,output;FeedbackClip diodes;
    void prepare(double rate){*this={};fs=rate;}
    float tick(float x,double drive,double colour,double volume) noexcept {
        const double v=in.hp(x,fs,1e6,10e-9);
        const double r=100e3*circuit::clamp01(drive)+1.;
        const double i=leg1.hp(v,fs,4700,10e-9)/4700+leg2.hp(v,fs,3300,10e-9)/3300;
        double a=std::clamp(v+feedback.lp(r*i,fs,r,47e-12),-3.3,3.3);
        a=inter.hp(a,fs,4700,.22e-6);
        // Inverting feedback stage with two series silicon junctions
        // per direction (220k feedback and nominal 4k7 input).
        double y=-diodes.tick(a/4700,220e3,2,2);
        // Reduced loaded passive 25k tone network, 10n capacitors.
        y=tone.lp(y,fs,1000+6800+25000*(1-colour),10e-9);
        return float(-output.hp(y,fs,100e3,.1e-6)*circuit::audioTaper(volume));
    }
};
struct Timmy {
    double fs=192000;RC in,bassFull,bassCut,feedback,treble,second,out;FeedbackClip diodes;
    void prepare(double rate){*this={};fs=rate;}
    float tick(float x,double gain,double bass,double trebleCut,double volume,int clip) noexcept {
        double v=in.hp(x,fs,510e3,39e-9);
        // V2: clockwise bass and treble are cuts, not boosts. The bass
        // branch changes the signal entering the diode feedback network.
        double low=bassFull.hp(v,fs,3300+50000*bass,1e-6);
        double high=bassCut.hp(v,fs,3300,39e-9);
        double i=(low*(1-bass)+high*bass)/3300;
        const double r=3300+1e6*circuit::audioTaper(gain);
        i=feedback.lp(i,fs,r,100e-12);
        double y=std::clamp(v+diodes.tick(i,r,clip==1?1:2,clip==0?2:1),-3.3,3.3);
        y=treble.lp(y,fs,1000+50000*trebleCut,10e-9);
        y=std::clamp(y+second.lp(y,fs,10000,2.2e-9),-3.3,3.3);
        return float(out.hp(y,fs,25000,1e-6)*circuit::audioTaper(volume));
    }
};
struct GladioSC {
    double fs=192000;RC in,leg,feedback,tone,cleanCouple,driveCouple,out;FeedbackClip diodes;
    void prepare(double rate){*this={};fs=rate;}
    float tick(float x,double gain,double colour,double clean,double volume,bool comp) noexcept {
        // Scenario trace: TL072 buffer, JRC4558 drive, six silicon
        // junctions, 500k gain, 5k tone, 25k clean, 10k volume.
        // The multiple buffered gain/summing stages are reduced to
        // their signal-path equivalents; not a full eight-op-amp MNA.
        double v=in.hp(x,fs,1e6,47e-9);
        double i=leg.hp(v,fs,3300+25000,33e-9)/3300;
        const double r=3300+500e3*gain;
        i=feedback.lp(i,fs,r,27e-12);
        double d=std::clamp(v+diodes.tick(i,r,comp?1:2,comp?1:2),-3.3,3.3);
        d=tone.lp(d,fs,1500+5000*(1-colour),68e-9);
        const double wet=driveCouple.hp(d,fs,10000,1e-6);
        const double dry=cleanCouple.hp(v,fs,10000,1e-6);
        // Additive dry path, rather than lowering the gain of the wet
        // branch. Both branches remain independently buffered.
        const double sum=std::clamp(wet+clean*dry,-3.3,3.3);
        return float(out.hp(sum,fs,10000,1e-6)*volume);
    }
};
}
