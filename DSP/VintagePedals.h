#pragma once
#include "CircuitModels.h"
namespace srv::vintagepedal {
// Common-emitter incremental load-line, with a DC operating current,
// germanium/silicon junction voltage scale, emitter degeneration and rails.
// Solve the implicit emitter equation in log-current space (bounded Newton).
struct BJT {
    double state=0;
    void prepare(){state=0;}
    double tick(double input,double iq,double rc,double re,double vt,double supply){
        input=std::clamp(input,-1.2,1.2);
        const double a=std::max(1e-7,iq*re);
        double u=std::clamp(input/(vt+a),-9.,4.);
        for(int i=0;i<4;++i){double e=std::exp(u);
            u=std::clamp(u-(vt*u+a*(e-1)-input)/(vt+a*e),-11.,5.);}
        const double collector=std::clamp(supply-iq*std::exp(u)*rc,.12,supply-.04);
        state=collector-(supply-iq*rc);
        return state;
    }
};
class InductorWah {
    double fs=192000,p=.5,coil=0,cap=0,wg=0,a1=1,a2=0,a3=0,q=2;
    unsigned clock=0;int current=0;
    circuit::RC input,emitter,output; BJT q1,q2;
public:
    void prepare(double rate){fs=rate;p=.5;coil=cap=wg=0;a1=1;a2=a3=0;clock=0;current=0;input={};emitter={};output={};q1.prepare();q2.prepare();}
    float tick(float x,double position,int model){
        // Original L=500 mH, C=10 nF resonator operated in a two-transistor
        // feedback loop. Treadle pot controls the effective Miller capacitance;
        // core losses, winding resistance and pot taper are variant estimates.
        if(current!=model){current=model;clock=0;}
        p+=(std::clamp(position,0.,1.)-p)/(1+fs*.003);
        const double z=input.hp(x,fs,68000,10e-9);
        const double inputStage=q1.tick(z*.045,.00015,22000,220.,.031,9.);
        if((clock++&15)==0){
            const double sweep=model==1?5.55:model==2?5.85:6.20;
            const double heel=model==1?325:model==2?355:390;
            const double Ceff=1/(4*circuit::pi*circuit::pi*.5*heel*heel)*std::pow(sweep,-2*p);
            const double sat=1./(1.+(model==1?.08:model==2?.045:.025)*std::abs(coil));
            const double L=.5*sat;
            const double hz=std::clamp(1/(2*circuit::pi*std::sqrt(L*Ceff)),200.,2700.);
            // Loaded parallel 33k damping and 100k treadle, including loop gain.
            const double Qbase=model==1?3.6:model==2?3.05:4.25;
            const double windLoss=.10+.18*p;
            q=std::clamp(Qbase*(1-.22*p)/(1+windLoss+.04*std::abs(inputStage)),1.25,5.);
            wg=std::tan(circuit::pi*hz/fs);a1=1/(1+wg*(wg+1/q));a2=wg*a1;a3=wg*a2;
        }
        // Trapezoidal state update of the effective LC feedback impedance.
        const double v3=-inputStage*.52-cap,v1=a1*coil+a2*v3,v2=cap+a2*coil+a3*v3;
        coil=2*v1-coil;cap=2*v2-cap;
        const double filtered=v1*(1.55/q);
        const double buffer=q2.tick(filtered*.065,.00012,22000,680,.031,9.);
        return float(std::clamp(output.hp(-buffer*.40,fs,100000,10e-6),-4.,4.));
    }
};
// Bounded collector load-line solution for the fuzz variants. The old
// feedback direction inadvertently made their inverting cascade regenerative.
// Limit the log-current bracket to the actual rail endpoints; solve the
// monotonic emitter equation without allowing a spurious rail latch.
struct FuzzBJT {
    void prepare() noexcept {}
    double tick(double input,double iq,double rc,double re,double vt,double supply) noexcept {
        const double bias=supply-iq*rc, a=iq*re;
        const double low=std::log((supply-(supply-.04))/(iq*rc));
        const double high=std::log((supply-.12)/(iq*rc));
        auto equation=[&](double u){return vt*u+a*std::expm1(u);};
        const double target=std::clamp(input,equation(low),equation(high));
        double lo=low,hi=high,u=std::clamp(target/(vt+a),lo,hi);
        for(int k=0;k<6;++k){
            const double ex=std::exp(u),error=vt*u+a*(ex-1)-target;
            if(std::abs(error)<1e-10)break;
            if(error>0)hi=u;else lo=u;
            const double next=u-error/(vt+a*ex);
            u=next>lo&&next<hi?next:.5*(lo+hi);
        }
        return std::clamp(supply-iq*std::exp(u)*rc,.12,supply-.04)-bias;
    }
};
class Germanium {
    double fs=192000,feedback=0;int last=0;
    FuzzBJT q1,q2,q3;
    circuit::RC coupling,interstage,attack,out,emitter,filter;
public:
    void prepare(double rate){fs=rate;feedback=0;last=0;q1.prepare();q2.prepare();q3.prepare();coupling={};interstage={};attack={};out={};emitter={};filter={};}
    float tick(float x,double fuzz,int model){
        // Face: 2.2u input, 33k/8.2k collectors, 100k DC feedback,
        // 1k/22u attack network. MkII adds a 47k common-emitter front stage.
        fuzz=circuit::clamp01(fuzz);
        if(last!=model){prepare(fs);last=model;}
        double z=coupling.hp(x,fs,model==2?12000:8000,model==2?4.7e-6:2.2e-6);
        if(model==2){
            double a=q3.tick(z*.085,.000086,47e3,90.,.032,9.);
            z=interstage.hp(-a*.28,fs,100e3,100e-9);
        }
        // The emitter network retains a continuous response at low signal levels.
        const double env=attack.lp(std::abs(z),fs,1000,22e-6);
        const double re=100.+(1-fuzz)*900;
        // Emitter feedback into the first base reduces gain on pick attack.
        double a=q1.tick(z*(.08+.15*fuzz)+feedback*.035,.000115,33e3,120.,.034,9.);
        double second=q2.tick(-a*.060*(.65+2.1*fuzz),.00048,8200,re,.034,9.);
        feedback=emitter.lp(second*.09,fs,100e3,22e-9);
        // Gentle attack-dependent bias loading, not a low-level gate.
        double gated=model==2?.87+.13*std::clamp(env*4.,0.,1.):1.;
        double y=out.hp(second*.24*gated,fs,500e3,model==2?100e-9:10e-9);
        return float(std::clamp(filter.lp(y,fs,8200,3.3e-9),-4.,4.));
    }
};
// Incremental circuit-family models: nominal parts, not fitted transistor/transformer data.
class SiliconFace {
    double fs=192000,feedback=0;FuzzBJT q1,q2;
    circuit::RC input,emitter,out,collector;
public:
    void prepare(double rate){fs=rate;feedback=0;q1.prepare();q2.prepare();input={};emitter={};out={};collector={};}
    float tick(float x,double fuzz){
        fuzz=circuit::clamp01(fuzz);
        // BC108-family NPN, 2.2u input, nominal 33k/8.2k collector and
        // 100k feedback, 1k fuzz emitter resistance and 22u bypass.
        double z=input.hp(x,fs,8000,2.2e-6);
        double a=q1.tick(.14*z+feedback*.035,.00012,33e3,110.,.026,9.);
        double r=100.+900*(1-fuzz);
        double drive=-a*(.035+.14*fuzz);
        double bypass=emitter.hp(drive,fs,r,22e-6);
        double c=q2.tick(drive*.4+bypass*.6,.0005,8200,r,.026,9.);
        feedback=collector.lp(c*.14,fs,100e3,22e-9);
        return float(std::clamp(out.hp(c*.34,fs,500e3,10e-9),-4.,4.));
    }
};
class TransformerOctave {
    double fs=192000;BJT gain;
    circuit::RC input,primary,leak,dc,out;
public:
    void prepare(double rate){fs=rate;gain.prepare();input={};primary={};leak={};dc={};out={};}
    float tick(float x,double amount){
        // 1967 transformer/diode full-wave family. Winding and diode
        // balance are estimated; dual rectifier branches and DC block.
        double a=gain.tick(input.hp(x,fs,22000,100e-9)*.15,.00017,22000,150.,.030,9.);
        double flux=primary.hp(-a*.55,fs,10000,220e-9);
        flux=leak.lp(std::tanh(flux),fs,10000,3.3e-9);
        auto diode=[](double v,double drop){return std::max(0.,v-drop);};
        double r=diode(flux,.12)+.94*diode(-flux,.15);
        double wet=out.lp(dc.hp(r,fs,100000,100e-9)*2.1,fs,10000,4.7e-9);
        return float(std::clamp(x+(wet-x)*circuit::clamp01(amount),-4.,4.));
    }
};
class OpticalVibe {
    double fs=192000,phase=0,lamp=.5,wet=0,rate=1.5,depth=.5,active=0;
    int mode=0;unsigned clock=0;double volume=1,targetVolume=1;
    std::array<double,4> state{},coeff{};
public:
    void prepare(double sampleRate){fs=sampleRate;phase=0;lamp=.5;wet=active=0;clock=0;volume=targetVolume=1;state.fill(0);coeff.fill(0);}
    void configure(bool on,double speed,double intensity,int m,double db=0){targetVolume=db==0?1.:std::pow(10.,db/20.);active=on?1.:0.;rate=std::clamp(speed,.2,8.);depth=circuit::clamp01(intensity);mode=m;}
    float tick(float x){
        if(active==0&&wet==0)return x;
        wet+=(active-wet)/(1+fs*.008);
        if(active==0&&wet<1e-6){wet=0;return x;}
        phase+=rate/fs;if(phase>=1)phase-=1;
        double request=.5+.48*depth*std::sin(2*circuit::pi*phase);
        lamp+=(request-lamp)/(1+fs*(request>lamp?.018:.045));
        if((clock++&15)==0){
            // Nonuniform optical phase stages; nominal capacitance spread,
            // nonlinear illumination/resistance curve and incandescent lag.
            const double R=1600.+68000.*std::pow(1-lamp,2.2);
            constexpr double caps[]{15e-9,220e-9,470e-12,4.7e-9};
            for(size_t i=0;i<4;++i){double k=2.*fs*R*caps[i];coeff[i]=(1.-k)/(1.+k);}
        }
        double y=x;for(size_t i=0;i<4;++i){double z=coeff[i]*y+state[i];state[i]=y-coeff[i]*z;y=z;}
        const double result=mode==0?.5*(x+y):y;
        if(volume!=targetVolume){volume+=(targetVolume-volume)/(1+fs*.012);if(std::abs(volume-targetVolume)<1e-8)volume=targetVolume;}
        return volume==1.?float(x+(result-x)*wet):float(x+(result*volume-x)*wet);
    }
};
class Rangemaster {
    double fs=192000;
    BJT q;
    circuit::RC input,output,emitter;
public:
    void prepare(double rate){fs=rate;q.prepare();input={};output={};emitter={};}
    float tick(float x,double knob){
        // OC44, 470k/68k bias divider, 3.9k emitter bypassed by 47u,
        // 5n input and 10n output. Effective base load is estimated ~12k.
        const double z=input.hp(x,fs,12000,5e-9);
        const double a=q.tick(z*.16,.00042,10000,115.,.034,9.);
        const double env=emitter.lp(std::abs(a),fs,3900,47e-6);
        const double y=output.hp(-a/(1+.12*env),fs,100000,10e-9);
        return float(std::clamp(y*(.35+.95*std::clamp(knob,0.,1.)),-4.,4.));
    }
};
}
