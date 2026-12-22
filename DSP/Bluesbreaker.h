#pragma once
#include "CircuitModels.h"

namespace srv::bluesbreaker {
// Early JTM45/1962 tremolo family: reference values and explicit topology.
// Physical tube/transformer parameters are reduced-order estimates, not a
// measured capture or a complete SPICE netlist. Nominal DI 1 V peak scale.
struct Config {
    bool use=false;
    int jack=0; // bright high/low, normal high/low, jumped high/low
    bool brightCap=true;
    double normalVolume=.5,speed=.5,intensity=0;
};
struct Parts {
    static constexpr double gridStop=68e3,gridLeak=1e6,plateR=100e3,
        sharedR=820.,sharedC=250e-6,coupling=.02e-6,volumePot=1e6,
        mixerR=270e3,brightVolumeC=100e-12,brightMixC=500e-12,
        followerR=100e3,slopeR=56e3,trebleC=270e-12,bassC=.02e-6,midC=.02e-6,
        treblePot=250e3,bassPot=1e6,midPot=25e3,piCouple=.02e-6,piGrid=1e6,
        piPlateA=82e3,piPlateB=100e3,piTail=10e3,
        feedbackR=27e3,presenceR=5e3,presenceC=.1e-6,
        outputGridR=220e3,outputCoupling=.1e-6,screenR=470.,
        reservoirC=32e-6,nominalB=420.,transformerPrimary=6600.;
};
// Seven-node component-level stack. The middle capacitor connects to
// the mid-pot wiper, not to the bass-pot endpoint. Both halves of the mid
// and treble pots are included. Trapezoidal companion capacitor stamps;
// reduce the inverse to the output and capacitor voltages once per setting.
class ToneStack {
    using Vec=std::array<double,7>;
    using Matrix=std::array<Vec,7>;
    struct Cap {int a,b;double c,g=0,h=0;};
    std::array<Cap,3> caps{{{0,2,Parts::trebleC},{1,3,Parts::bassC},{1,5,Parts::midC}}};
    std::array<std::array<double,4>,4> reduced{};
    double fs=192000,lastB=-1,lastM=-1,lastT=-1;
    static constexpr double sourceG=1e6/600.;
    bool valid=false;
    static void stamp(Matrix& a,int x,int y,double g) noexcept{
        if(x>=0)a[x][x]+=g;if(y>=0)a[y][y]+=g;
        if(x>=0&&y>=0){a[x][y]-=g;a[y][x]-=g;}
    }
public:
    void prepare(double rate) noexcept{fs=rate;valid=false;for(auto& c:caps)c.h=0;}
    void configure(double bass,double mid,double treble) noexcept{
        bass=circuit::clamp01(bass);mid=circuit::clamp01(mid);treble=circuit::clamp01(treble);
        if(valid&&bass==lastB&&mid==lastM&&treble==lastT)return;
        lastB=bass;lastM=mid;lastT=treble;
        Matrix a{},inv{};
        auto r=[&](int x,int y,double ohms){stamp(a,x,y,1e6/std::max(1.,ohms));};
        stamp(a,0,-1,sourceG);
        r(0,1,Parts::slopeR);
        r(2,6,(1.-treble)*Parts::treblePot);r(6,3,treble*Parts::treblePot);
        r(3,4,circuit::audioTaper(bass)*Parts::bassPot);
        r(4,5,(1.-mid)*Parts::midPot);r(5,-1,mid*Parts::midPot);
        r(6,-1,Parts::piGrid);
        for(auto& c:caps){c.g=2*fs*c.c*1e6;stamp(a,c.a,c.b,c.g);}
        for(int k=0;k<7;++k)inv[k][k]=1.;
        for(int k=0;k<7;++k){
            int pivot=k;for(int j=k+1;j<7;++j)if(std::abs(a[j][k])>std::abs(a[pivot][k]))pivot=j;
            if(std::abs(a[pivot][k])<1.e-14){valid=false;return;}
            std::swap(a[k],a[pivot]);std::swap(inv[k],inv[pivot]);
            const double d=a[k][k];
            for(int j=0;j<7;++j){a[k][j]/=d;inv[k][j]/=d;}
            for(int i=0;i<7;++i)if(i!=k){const double q=a[i][k];for(int j=0;j<7;++j){a[i][j]-=q*a[k][j];inv[i][j]-=q*inv[k][j];}}
        }
        for(int row=0;row<4;++row){
            auto coeff=[&](int col){return row==0?inv[6][col]:inv[caps[row-1].a][col]-inv[caps[row-1].b][col];};
            reduced[row][0]=coeff(0)*sourceG;
            for(int j=0;j<3;++j)reduced[row][j+1]=coeff(caps[j].a)-coeff(caps[j].b);
        }
        valid=true;
    }
    double tick(double x) noexcept{
        if(!valid)return 0.;
        const double h0=caps[0].h,h1=caps[1].h,h2=caps[2].h;
        auto dot=[&](const std::array<double,4>& r){return r[0]*x+r[1]*h0+r[2]*h1+r[3]*h2;};
        const double out=dot(reduced[0]);
        for(int i=0;i<3;++i)caps[i].h=2*caps[i].g*dot(reduced[i+1])-caps[i].h;
        return out;
    }
};
class Amp {
    double fs=192000;
    circuit::Triode bright,normal,voltage;
    ToneStack stack;
    circuit::RC inputB,inputN,brightBypass,brightMix,normalShunt,cfDC,piInput,
        presenceFilter,feedbackFilter,blockA,blockB,screen,supply,outputLP;
    Config cfg{};
    double commonCathode=1.5,commonAlpha=0,phase=0,previous=0,energy=0,cf=0;
    double normalVolume=.5,speed=.5,intensity=0;
    bool initialized=false;
    static double follower(double grid,double B,double seed) noexcept {
        // Constant-plate-voltage triode load equation, cathode to 100k.
        constexpr double mu=100.,k=.00125,offset=.45;
        double v=std::clamp(seed,0.,B);
        for(int i=0;i<6;++i){
            const double u=std::max(0.,grid-v+(B-v)/mu+offset);
            const double root=std::sqrt(u);
            const double f=v-Parts::followerR*k*u*root;
            const double df=1.+Parts::followerR*k*1.5*root*(1.+1./mu);
            const double next=std::clamp(v-f/df,0.,B);
            if(std::abs(next-v)<1.e-5){v=next;break;}v=next;
        }
        return v;
    }
public:
    void prepare(double rate) noexcept {
        fs=rate;
        // Each half at quiescence sees twice the shared resistor; dynamic
        // shared cathode state below integrates the sum of the two currents.
        bright.prepare(fs,310.,Parts::plateR,2*Parts::sharedR,Parts::sharedC);
        normal.prepare(fs,310.,Parts::plateR,2*Parts::sharedR,Parts::sharedC);
        voltage.prepare(fs,310.,Parts::plateR,820.,1e-6);
        commonCathode=bright.cathodeVolts();
        commonAlpha=1.-std::exp(-1./(fs*Parts::sharedR*Parts::sharedC));
        cf=follower(voltage.plateVolts(),310.,voltage.plateVolts());
        inputB={};inputN={};brightBypass={};brightMix={};normalShunt={};
        cfDC={};cfDC.z=cf;piInput={};presenceFilter={};feedbackFilter={};
        blockA={};blockB={};screen={};supply={};outputLP={};
        phase=previous=energy=0;stack.prepare(fs);initialized=false;
    }
    void configure(Config c,double bass,double mid,double treble) noexcept {
        cfg=c;cfg.jack=std::clamp(cfg.jack,0,5);
        cfg.normalVolume=circuit::clamp01(cfg.normalVolume);cfg.speed=circuit::clamp01(cfg.speed);
        cfg.intensity=circuit::clamp01(cfg.intensity);
        if(!initialized){normalVolume=cfg.normalVolume;speed=cfg.speed;intensity=cfg.intensity;}
        stack.configure(bass,mid,treble);initialized=true;
    }
    float tick(float input,double volume,double master,double presence,double sag,double bias) noexcept {
        if(!initialized)return 0.f;
        volume=circuit::audioTaper(volume);master=circuit::clamp01(master);
        presence=circuit::clamp01(presence);sag=circuit::clamp01(sag);bias=circuit::clamp01(bias);
        // Smoothing the added controls prevents discontinuous pot automation.
        const double a=1./(1.+fs*.012);
        normalVolume+=a*(cfg.normalVolume-normalVolume);speed+=a*(cfg.speed-speed);intensity+=a*(cfg.intensity-intensity);
        const double nv=circuit::audioTaper(normalVolume);
        const bool b=cfg.jack<2||cfg.jack>=4,n=cfg.jack>=2;
        const double inputGain=(cfg.jack&1)?.5:1.;
        const double B=310.*(1.-.13*sag*energy);
        const double grid=double(input)*.8*inputGain,R=(cfg.jack&1)?Parts::gridStop:Parts::gridStop*.5;
        const double vB=bright.tickShared(inputB.lp(b?grid:0.,fs,R,100e-12),B,commonCathode);
        const double vN=normal.tickShared(inputN.lp(n?grid:0.,fs,R,100e-12),B,commonCathode);
        commonCathode+=commonAlpha*(Parts::sharedR*(bright.plateCurrent(B)+normal.plateCurrent(B))-commonCathode);
        // Two 1M channel volume pots, 100p bright bypass and 270k
        // mixer branches. 500p mixer bypass is a documented estimate.
        double wB=vB*volume,wN=vN*nv;
        const double vbResistance=std::max(1.,Parts::volumePot*(1.-volume));
        const double capSignal=brightBypass.hp(vB,fs,vbResistance,Parts::brightVolumeC);
        if(cfg.brightCap&&volume>0.)wB+=(1.-volume)*capSignal;
        // Approximate the phase-shift oscillator and its transistor shunt
        // at the normal channel wiper (not a post-cabinet modulation).
        const double hz=2.2+7.8*speed;
        phase+=2*circuit::pi*hz/fs;if(phase>=2*circuit::pi)phase-=2*circuit::pi;
        const double shuntR=10e3+50e3*(1.-intensity);
        const double sourceR=38e3;
        const double potR=(Parts::volumePot*nv)*(Parts::volumePot*(1.-nv)+sourceR)/(Parts::volumePot+sourceR);
        const double ac=normalShunt.hp(wN,fs,std::max(1.,potR+shuntR),.1e-6);
        const double lfo=.5+.5*std::sin(phase);
        if(n)wN-=ac*(potR/(potR+shuntR))*lfo*intensity;
        // Reduce the passive two-input summing node by conductance. The
        // bright mixing cap supplies an additional frequency-dependent path.
        const double brightPotR=(Parts::volumePot*volume)*(Parts::volumePot*(1.-volume)+sourceR)/(Parts::volumePot+sourceR);
        const double gB=1./(Parts::mixerR+brightPotR);
        const double gN=1./(Parts::mixerR+potR);
        const double gLoad=1./Parts::gridLeak;
        double mixed=(wB*gB+wN*gN)/(gB+gN+gLoad);
        const double lift=brightMix.hp(wB-mixed,fs,Parts::mixerR,Parts::brightMixC);
        mixed+=.35*lift;
        // V3a unbypassed triode, directly coupled V3b cathode follower,
        // passive 56k/270p/20n/20n stack with 250k/1M/25k controls.
        voltage.tickUnbypassed(mixed,B);
        cf=follower(voltage.plateVolts(),B,cf);
        const double pre=stack.tick(cfDC.hp(cf,fs,1e6,Parts::coupling));
        const double pi=piInput.hp(pre,fs,Parts::piGrid,Parts::piCouple);
        // Reduced-order 12AX7 long-tail-pair with unequal plate loads,
        // 27k/5k feedback divider and presence capacitor.
        const double fb=feedbackFilter.lp(previous,fs,2200.,1.5e-8);
        const double fbHi=presenceFilter.hp(fb,fs,Parts::presenceR,Parts::presenceC);
        const double diff=pi*.25-(fb-presence*fbHi)*Parts::presenceR/(Parts::presenceR+Parts::feedbackR);
        const double pair=std::tanh(diff);
        double ga=pair*(Parts::piPlateA/Parts::piPlateB)*.95;
        double gb=-pair*.95;
        // 220k/100n grid blocking and KT66 class-AB beam current curves.
        ga-=.24*blockA.lp(std::max(0.,ga-.36),fs,Parts::outputGridR,Parts::outputCoupling);
        gb-=.24*blockB.lp(std::max(0.,gb-.36),fs,Parts::outputGridR,Parts::outputCoupling);
        const double idle=.30+.25*(bias-.5);
        auto current=[&](double g){const double u=std::max(0.,idle+g);return u*std::sqrt(u);};
        const double ia=current(ga),ib=current(gb);
        const double pp=ia-ib;
        // Reservoir and screen droop: effective GZ34 supply impedance,
        // 32u reservoir and 470-ohm screen resistors. This does not
        // simulate rectifier ripple, transformer hysteresis or measured KT66s.
        const double dynamicCurrent=std::clamp(ia+ib-2.*idle*std::sqrt(idle),0.,2.);
        energy=supply.lp(dynamicCurrent,fs,2200.,Parts::reservoirC);
        const double screenLoss=screen.lp(dynamicCurrent,fs,Parts::screenR,Parts::reservoirC);
        const double sagScale=1./(1.+sag*(.50*energy+.12*screenLoss));
        double x=std::tanh(pp*.92*sagScale);
        x=outputLP.lp(x,fs,1600.,1.6e-8);
        previous=x;
        return float(x*master); // virtual output trim, not a physical master volume
    }
};
}
