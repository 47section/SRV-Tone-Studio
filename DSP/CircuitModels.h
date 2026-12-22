#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>

namespace srv {
namespace circuit {
constexpr double pi=3.14159265358979323846;
inline double clamp01(double x){return std::clamp(x,0.,1.);}
inline double audioTaper(double x){x=clamp01(x);return x*x*x*.9+x*.1;}
struct RC {
    double z=0,lastRate=0,lastRC=0,a=0;
    double lp(double x,double fs,double resistance,double capacitance) noexcept {
        const double rc=std::max(1e-12,resistance*capacitance);
        if(fs!=lastRate||rc!=lastRC){a=1.0-std::exp(-1.0/(fs*rc));lastRate=fs;lastRC=rc;}
        z+=a*(x-z);return z;
    }
    double hp(double x,double fs,double r,double c) noexcept {return x-lp(x,fs,r,c);}
};
struct AB763Spec {
    double slope,trebleCap,bassCap,midCap,treblePot,bassPot,midPot,midFixed,volumePot,brightCap;
    double plateR,cathodeR,cathodeC,preB,screenB,outputLoad;
};
inline constexpr AB763Spec superAB763{100e3,250e-12,.1e-6,.022e-6,250e3,250e3,10e3,0,1e6,120e-12,100e3,1500,25e-6,250,440,2};
inline constexpr AB763Spec twinAB763{100e3,250e-12,.1e-6,.047e-6,250e3,250e3,10e3,0,1e6,120e-12,100e3,1500,25e-6,270,460,4};
inline constexpr AB763Spec vibroAB763{100e3,250e-12,.1e-6,.047e-6,250e3,250e3,0,6800,1e6,120e-12,100e3,1500,25e-6,250,440,8};
// Passive six-node AB763 tone stack. Trapezoidal companion capacitors and
// nodal conductance matrix. The component network is solved, not EQ-matched.
// node 0 plate Thevenin source, 1 slope, 2 treble top, 3 bass top,
// 4 mid junction, 5 treble wiper/output. Resistor/pot endpoints see next stage.
class ToneStack {
    static constexpr size_t N=6;
    using Vec=std::array<double,N>;
    using Matrix=std::array<Vec,N>;
    struct Cap {int a,b;double c,g=0,h=0;};
    Matrix inv{}; std::array<std::array<double,4>,4> reduced{};
    std::array<Cap,3> caps{};
    double fs=192000,srcG=1.e6/38000.,bLast=-2,mLast=-2,tLast=-2;
    int modelLast=-1; bool normalLast=false,valid=false;
    static void stamp(Matrix& A,int a,int b,double g) noexcept {
        if(a>=0)A[a][a]+=g;
        if(b>=0)A[b][b]+=g;
        if(a>=0&&b>=0){A[a][b]-=g;A[b][a]-=g;}
    }
    bool invert(Matrix a) noexcept {
        inv={};for(size_t i=0;i<N;++i)inv[i][i]=1;
        for(size_t i=0;i<N;++i){
            size_t pivot=i;for(size_t j=i+1;j<N;++j)if(std::abs(a[j][i])>std::abs(a[pivot][i]))pivot=j;
            if(std::abs(a[pivot][i])<1e-14)return false;
            std::swap(a[pivot],a[i]);std::swap(inv[pivot],inv[i]);
            double d=a[i][i];for(size_t j=0;j<N;++j){a[i][j]/=d;inv[i][j]/=d;}
            for(size_t j=0;j<N;++j)if(j!=i){
                double q=a[j][i];for(size_t k=0;k<N;++k){a[j][k]-=q*a[i][k];inv[j][k]-=q*inv[i][k];}
            }
        }return true;
    }
public:
    void prepare(double rate){fs=rate;valid=false;caps={};}
    void configure(bool super,bool normal,double bass,double mid,double treble) noexcept {configureModel(super?0:1,normal,bass,mid,treble);}
    void configureModel(int model,bool normal,double bass,double mid,double treble) noexcept {
        bass=clamp01(bass);mid=clamp01(mid);treble=clamp01(treble);
        if(valid&&model==modelLast&&normal==normalLast&&bass==bLast&&mid==mLast&&treble==tLast)return;
        bool typeChange=!valid||model!=modelLast;
        modelLast=model;normalLast=normal;bLast=bass;mLast=mid;tLast=treble;
        const auto& s=model==0?superAB763:model==6?twinAB763:vibroAB763;
        Matrix a{};
        auto R=[&](int l,int r,double ohm){stamp(a,l,r,1e6/std::max(1.,ohm));};
        stamp(a,0,-1,srcG);R(0,1,s.slope);
        const double tr=audioTaper(treble);
        R(2,5,(1-tr)*s.treblePot);R(5,3,tr*s.treblePot);
        R(3,4,audioTaper(bass)*s.bassPot);
        R(4,-1,(model==6||(model==0&&!normal))?(1+mid*s.midPot):6800.);
        R(5,-1,s.volumePot);
        std::array<Cap,3> nc{{{0,2,s.trebleCap},{1,3,s.bassCap},{1,4,s.midCap}}};
        for(size_t i=0;i<3;++i){
            nc[i].g=2*fs*nc[i].c*1e6;
            nc[i].h=typeChange?0:caps[i].h;
            stamp(a,nc[i].a,nc[i].b,nc[i].g);
        }
        caps=nc;valid=invert(a);
        // Reduce six node voltages to the one output and three capacitor
        // voltages. Column 0 is source input; columns 1..3 are cap histories.
        if(valid)for(int row=0;row<4;++row){
            auto coeff=[&](int col){return row==0?inv[5][col]:inv[caps[row-1].a][col]-inv[caps[row-1].b][col];};
            reduced[row][0]=coeff(0)*srcG;
            for(int j=0;j<3;++j)reduced[row][j+1]=coeff(caps[j].a)-coeff(caps[j].b);
        }
    }
    double tick(double input) noexcept {
        if(!valid)return 0;
        const double x0=input,x1=caps[0].h,x2=caps[1].h,x3=caps[2].h;
        auto dot=[&](const std::array<double,4>& r){return r[0]*x0+r[1]*x1+r[2]*x2+r[3]*x3;};
        const double out=dot(reduced[0]);
        for(int i=0;i<3;++i)caps[i].h=2*caps[i].g*dot(reduced[i+1])-caps[i].h;
        return out;
    }
};
// A calibrated analytic 3/2-power triode law with instantaneous plate load
// solution and cathode-bypass state. Not a measured 12AX7 model; grid current,
// Miller capacitance and inter-stage loading remain reduced-order.
class Triode {
    double fs=192000,B=250,Rp=100000,Rk=1500,Ck=25e-6;
    double vk=1.5,plate=140,plateDC=140,kAlpha=0,dcAlpha=0;
    static constexpr double mu=100,k=.00125,offset=.45;
    // Algebraic reduction: u + (Rp*k/mu)*u^(3/2) = q.
    // Cache its monotone inverse once, linearly interpolate a dense grid.
    static const auto& inverseTable(){
        static const auto table=[]{
            std::array<double,32769> a{};
            for(size_t i=1;i<a.size();++i){double q=double(i)/4096.,u=q;
                for(int j=0;j<12;++j){double r=std::sqrt(u);u=std::max(0.,u-(u+1.25*u*r-q)/(1+1.875*r));}
                a[i]=u;
            }return a;
        }();return table;
    }
    double solve(double vg,double supply,double cathode,double seed) const noexcept {
        const double q=vg-cathode+offset+supply/mu;
        if(q<=0)return supply;
        if(Rp==100000&&q<8){
            const double ix=q*4096.;const auto i=size_t(ix);const auto& a=inverseTable();
            const double u=a[i]+(ix-double(i))*(a[i+1]-a[i]);
            return std::clamp(supply+mu*(u-q),0.,supply);
        }
        double vp=std::clamp(seed,0.,supply);
        for(int i=0;i<7;++i){
            double u=std::max(0.,vg-cathode+vp/mu+offset),rt=std::sqrt(u);
            double f=vp+Rp*k*u*rt-supply;
            double df=1.+Rp*k*1.5*rt/mu;
            const double next=std::clamp(vp-f/df,0.,supply);
            if(std::abs(next-vp)<1e-5){vp=next;break;}vp=next;
        }return vp;
    }
public:
    void prepare(double rate,double supply,double r,double rk,double ck) noexcept {
        (void)inverseTable();fs=rate;B=supply;Rp=r;Rk=rk;Ck=ck;
        kAlpha=1-std::exp(-1/(fs*Rk*Ck));dcAlpha=1-std::exp(-1/(fs*1.e6*.022e-6));
        vk=1.5;plate=B*.55;
        // DC solve with a damped load-line iteration; initialize coupling cap.
        for(int i=0;i<100;++i){plate=solve(0,B,vk,plate);vk+=.12*((B-plate)*Rk/Rp-vk);}
        plate=solve(0,B,vk,plate);plateDC=plate;
    }
    double tick(double grid,double supply) noexcept {
        grid=std::clamp(grid,-15.,std::max(.2,vk+.15)); // approximate grid conduction
        supply=std::clamp(supply,B*.65,B*1.12);
        plate=solve(grid,supply,vk,plate);
        double current=(supply-plate)/Rp;
        vk+=kAlpha*(Rk*current-vk);
        plateDC+=dcAlpha*(plate-plateDC);
        return plate-plateDC;
    }
    // Bluesbreaker shared V1 cathode: solve each plate with the common
    // external cathode voltage. The caller integrates both plate currents.
    double tickShared(double grid,double supply,double commonCathode) noexcept {
        supply=std::clamp(supply,B*.65,B*1.12);
        grid=std::clamp(grid,-15.,std::max(.2,commonCathode+.15));
        plate=solve(grid,supply,commonCathode,plate);
        plateDC+=dcAlpha*(plate-plateDC);
        return plate-plateDC;
    }
    double plateCurrent(double supply)const noexcept{return std::max(0.,(supply-plate)/Rp);}
    // Unbypassed cathode: substitute Vk=Rk*(B-Vp)/Rp in the
    // plate load equation, rather than treating the cathode as AC ground.
    double tickUnbypassed(double grid,double supply) noexcept {
        supply=std::clamp(supply,B*.65,B*1.12);
        grid=std::clamp(grid,-15.,std::max(.2,vk+.15));
        double vp=std::clamp(plate,0.,supply);
        for(int i=0;i<7;++i){
            const double u=std::max(0.,grid+offset+vp/mu-(supply-vp)*Rk/Rp);
            const double root=std::sqrt(u);
            const double f=vp+Rp*k*u*root-supply;
            const double df=1.+Rp*k*1.5*root*(1./mu+Rk/Rp);
            const double next=std::clamp(vp-f/df,0.,supply);
            if(std::abs(next-vp)<1e-5){vp=next;break;}vp=next;
        }
        plate=vp;vk=(supply-vp)*Rk/Rp;
        plateDC+=dcAlpha*(plate-plateDC);
        return plate-plateDC;
    }
    double cathodeVolts()const{return vk;}
    double plateVolts()const{return plate;}
};
struct AmpConfig {bool use=false,normal=false,bright=true,lowInput=false; int model=0; bool refined=false;};
class AB763Amp {
    double fs=192000;
    Triode v1,v2,v3;
    ToneStack stack;
    RC brightRC,powerFeedback,low,high,blocking,sagFilter,gridMiller,interstage,gridCharge,screenDroop;
    AmpConfig cfg{};
    double previous=0,energy=0;
    bool initialized=false;
    double b=0,m=0,t=0;
public:
    void prepare(double rate){
        fs=rate;stack.prepare(rate);
        v1.prepare(rate,250,100e3,1500,25e-6);v2.prepare(rate,250,100e3,1500,25e-6);v3.prepare(rate,250,100e3,1500,25e-6);
        brightRC={};powerFeedback={};low={};high={};blocking={};sagFilter={};gridMiller={};interstage={};gridCharge={};screenDroop={};previous=energy=0;initialized=false;
    }
    void configure(AmpConfig c,double bass,double mid,double treble) noexcept {
        cfg=c;b=bass;m=mid;t=treble;
        stack.configureModel(cfg.model,cfg.normal,b,m,t);initialized=true;
    }
    float tick(float input,double volume,double master,double presence,double sag,double bias) noexcept {
        if(!initialized)return 0;
        const auto& s=cfg.model==0?superAB763:cfg.model==6?twinAB763:vibroAB763;
        volume=audioTaper(volume);master=clamp01(master);presence=clamp01(presence);sag=clamp01(sag);bias=clamp01(bias);
        // Signal normalized to a nominal 1 V peak DI scale; actual
        // instrument/interface voltage calibration remains a separate step.
        double grid=double(input)*.8*(cfg.lowInput?.5:1.);
        double B=s.preB*(1-(cfg.model==6?.065:.18)*sag*energy);
        if(cfg.refined){
            // AB763 input grid-stopper and approximate effective Miller C.
            // High jack has two 68k stoppers in parallel; low is reduced input.
            grid=gridMiller.lp(grid,fs,cfg.lowInput?68000.:34000.,100e-12);
        }
        double p1=v1.tick(grid,B);
        double ts=stack.tick(p1);
        // 120 pF bright bypass across the volume control, reduced-order load.
        double vol=ts*volume;
        if(cfg.bright){double r=std::max(100.,s.volumePot*(1-volume));vol+=(1-volume)*brightRC.hp(ts,fs,r,s.brightCap);}
        // Channel output and reverb recovery loading approximations.
        if(cfg.refined){
            // AC coupling to the next grid plus approximate conduction-driven
            // charge on the coupling capacitor (blocking/recovery).
            vol=interstage.hp(vol,fs,1e6,.022e-6);
            double excess=std::max(0.,vol-v2.cathodeVolts()-.15);
            vol-=gridCharge.lp(excess,fs,470e3,.022e-6)*.65;
        }
        double p2=v2.tick(vol,B);
        double p3=cfg.normal?p2*.23:v3.tick(p2*.055,B)*.20;
        const double phase=blocking.hp(p3,fs,220e3,.1e-6);
        // Reduced-order 12AT7 long-tail pair and class-AB 6L6GC push-pull
        // current curves. Not yet an explicit transformer or screen-grid model.
        const double fb=powerFeedback.lp(previous,fs,22000,1.5e-9);
        const double phaseDrive=phase*(cfg.model==6?(.08+.16*master):(.105+.21*master))-fb*(cfg.model==1?.12:.16);
        double bgrid=.31+(bias-.5)*.28;
        auto current=[&](double g){double u=std::max(0.,bgrid+g);return u*std::sqrt(u);};
        double pp=current(phaseDrive)-current(-phaseDrive);
        if(cfg.refined){
            // Screen supply dynamic voltage loss, separate from existing sag.
            // Effective RC models supply recovery; not a full transformer model.
            const double drop=screenDroop.lp(std::min(2.,std::abs(pp)),fs,4700,22e-6);
            pp/=1.+.12*drop*(.3+.7*sag);
        }
        energy=sagFilter.lp(std::min(1.,std::abs(pp)),fs,12000,8.2e-6);
        double x=std::tanh(pp*(cfg.model==6?.62:.80)/(1+(cfg.model==6?.32:.85)*sag*energy));
        // Damped low/high behavior represents transformer/speaker load only
        // approximately. Legacy cabinet filtering is still downstream.
        x=high.lp(x,fs,2200,1.6e-8);
        x+=.10*(presence-.5)*low.hp(x,fs,10000,8e-9);
        previous=x;return float(x*(.35+.65*master));
    }
};
struct TSSpec {double feedbackMin,drivePot,feedbackC,legR,legC,diodeIs,diodeN,outputR,outputShunt,outputC;};
inline constexpr TSSpec ts808{51000,500000,51e-12,4700,47e-9,2.52e-9,1.75,100,10000,10e-6};
inline constexpr TSSpec ts10{51000,500000,51e-12,4700,47e-9,2.52e-9,1.75,470,100000,10e-6};
inline constexpr TSSpec ts9{51000,500000,51e-12,4700,47e-9,2.52e-9,1.75,470,100000,10e-6};
// Implicit nonlinear antiparallel feedback diode pair. Monotonic KCL
// residual solved with safeguarded Newton; no lookup or waveshaper.
inline double diodeCurrent(double v,const TSSpec& s) noexcept{
    return 2*s.diodeIs*std::sinh(std::clamp(v/(s.diodeN*.02585),-40.,40.));
}
inline double solveDiodes(double rhs,double g,const TSSpec& s,double seed=0) noexcept{
    double lo=-2.,hi=2.,v=std::clamp(seed,lo,hi);
    // Analytic diode-only inversion provides a close initial bound for large signals.
    if(std::abs(rhs)>1e-6&&(v*rhs<=0||std::abs(g*v+diodeCurrent(v,s)-rhs)>std::abs(rhs)*1.5))v=std::clamp(s.diodeN*.02585*std::asinh(rhs/(2*s.diodeIs)),lo,hi);
    for(int i=0;i<12;++i){
        double q=std::clamp(v/(s.diodeN*.02585),-40.,40.);
        double f=g*v+2*s.diodeIs*std::sinh(q)-rhs;
        if(std::abs(f)<1e-11)return v;
        if(f>0)hi=v;else lo=v;
        double d=g+2*s.diodeIs*std::cosh(q)/(s.diodeN*.02585);
        double next=v-f/d;
        v=(next>lo&&next<hi)?next:(lo+hi)*.5;
    }return v;
}
class TubeScreamer {
    double fs=192000,feedbackH=0,delta=0,levelLast=1e9,levelGain=1,clipOut=0,toneOut=0,clipA=1,toneA=1,prevRf=-1;
    RC inputCoupling,leg,passive,activeTone,outCoupling;
public:
    void prepare(double rate){fs=rate;feedbackH=delta=clipOut=toneOut=0;prevRf=-1;toneA=1-std::exp(-2*pi*3e6/(4*fs));levelLast=1e9;levelGain=1;inputCoupling={};leg={};passive={};activeTone={};outCoupling={};}
    float tick(float signal,double drive,double tone,double levelDb,int variant,bool refined=false) noexcept{
        const auto& s=variant==2?ts10:variant==1?ts9:ts808;
        double x=inputCoupling.hp(std::clamp(double(signal),-4.,4.),fs,446e3,27e-9);
        // TS10 inserts Ra=220 ohms between the input follower coupling
        // capacitor and the 10k bias feed. Its small divider loss is real;
        // do not invent a large EQ change for this closely related revision.
        if(variant==2)x*=10000./10220.;
        // Inverting-terminal series R/C leg with exact RC time constant;
        // ideal op-amp enforces the virtual short while inside its rail limit.
        double i=leg.hp(x,fs,s.legR,s.legC)/s.legR;
        double Rf=s.feedbackMin+s.drivePot*clamp01(drive);
        double Gc=2*fs*s.feedbackC;
        delta=solveDiodes(i+feedbackH,1/Rf+Gc,s,delta);
        double y=std::clamp(x+delta,-3.25,3.25); // finite op-amp headroom
        if(refined){
            // Reduced-order 4558-family finite gain-bandwidth and slew limit.
            // The nominal GBW is divided by the high-frequency noise gain;
            // output is bounded by approximately 1 V/us. This is a
            // behavioral approximation, not a transistor-level op amp.
            if(Rf!=prevRf){prevRf=Rf;const double bw=3e6/(1+Rf/s.legR);clipA=1-std::exp(-2*pi*bw/fs);}
            clipOut+=std::clamp(clipA*(y-clipOut),-1e6/fs,1e6/fs);y=clipOut;
        }else clipOut=y;
        delta=y-x;feedbackH=2*Gc*delta-feedbackH;
        // Tone stage: documented 1k/220nF passive pole; active pot response
        // is a reduced-order shelf using the 20k + 220 ohm / 220nF time constant.
        double q=passive.lp(y,fs,1000,.22e-6);
        double pos=clamp01(tone);
        double bright=activeTone.hp(q,fs,220+(1-pos)*20000,.22e-6);
        y=std::clamp(q+(pos*2.4-.65)*bright,-3.25,3.25);
        if(refined){
            toneOut+=std::clamp(toneA*(y-toneOut),-1e6/fs,1e6/fs);y=toneOut;
        }else toneOut=y;
        // Explicit output shunt/series component variants and 1M next load.
        const double load=1/(1/s.outputShunt+1/1e6);
        y=outCoupling.hp(y,fs,s.outputR+load,s.outputC)*load/(s.outputR+load);
        if(levelDb!=levelLast){levelLast=levelDb;levelGain=std::pow(10.,levelDb*.05);}
        return float(y*levelGain);
    }
};
}
}
