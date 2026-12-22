#pragma once
#include "CircuitModels.h"

// Independent reduced-order model of the publicly circulated #002 circuit.
// See Docs/SSS002_CIRCUIT.md for component provenance and approximations.
namespace srv::sss002 {
struct Config {
    bool use=false, jazz=false, bright=false, deep=false, midAccent=false;
    int high=3,low=2; // zero-based seven-position switches
    bool refined=false; // opt-in corrected high branch; legacy presets retain their topology
};
inline constexpr double plateR=100e3, gridStop=68e3, gridLeak=1e6;
inline constexpr double slopeR=100e3, trebleC=360e-12, bassC=100e-9, midC=47e-9;
inline constexpr double coilH=.300, coilSeriesR=500.;
inline constexpr std::array<double,6> lowSteps{{39e3,68e3,100e3,180e3,270e3,390e3}};
// Provisional detent order combining the Colgan component list and
// the annotated draft wiring. Position 7 is the open capacitor branch.
inline constexpr std::array<double,7> highCaps{{10e-9,1e-9,510e-12,330e-12,240e-12,150e-12,0}};

// Trapezoidal companion R/C/L network. All node voltages are eliminated
// once per control change. Per-sample work only depends on reactive count.
// Units: microSiemens, microAmperes and volts. No allocation in audio path.
template<int N,int K> class Network {
    using Vec=std::array<double,N>;
    using Matrix=std::array<Vec,N>;
    struct Branch {int a=0,b=-1;double g=0,h=0;bool inductive=false;};
    Matrix a{};
    std::array<Branch,K> branches{};
    std::array<std::array<double,K+1>,K+1> coeff{};
    double gs=0,fs=192000;
    int count=0;
    bool valid=false;
    void stamp(int i,int j,double g){
        if(i>=0)a[i][i]+=g;
        if(j>=0)a[j][j]+=g;
        if(i>=0&&j>=0){a[i][j]-=g;a[j][i]-=g;}
    }
public:
    void start(double rate,double sourceR){
        a={}; count=0;valid=false;fs=rate;gs=1e6/sourceR;stamp(0,-1,gs);
    }
    void R(int i,int j,double r){stamp(i,j,1e6/std::max(1.,r));}
    void reactive(int i,int j,double val,bool L){
        if(count>=K)return;
        double g=L?1e6/(2*fs*val):2*fs*val*1e6;
        auto& b=branches[count++];
        // Preserve a capacitor's voltage if value changes; clear histories
        // on topology transitions or a disconnected switch branch.
        double h=(b.a==i&&b.b==j&&b.inductive==L&&b.g>0&&g>0)?b.h*(L?1.:g/b.g):0.;
        b={i,j,g,h,L};stamp(i,j,g);
    }
    void C(int i,int j,double c){reactive(i,j,c,false);}
    void L(int i,int j,double l){reactive(i,j,l,true);}
    bool finish(int out){
        Matrix inv{};
        for(int i=0;i<N;++i)inv[i][i]=1;
        for(int i=0;i<N;++i){
            int p=i;for(int j=i+1;j<N;++j)if(std::abs(a[j][i])>std::abs(a[p][i]))p=j;
            if(std::abs(a[p][i])<1e-13)return false;
            std::swap(a[p],a[i]);std::swap(inv[p],inv[i]);
            double d=a[i][i];for(int j=0;j<N;++j){a[i][j]/=d;inv[i][j]/=d;}
            for(int j=0;j<N;++j)if(j!=i){double f=a[j][i];for(int k=0;k<N;++k){a[j][k]-=f*a[i][k];inv[j][k]-=f*inv[i][k];}}
        }
        for(int r=0;r<=count;++r){
            const int i=r?branches[r-1].a:out,j=r?branches[r-1].b:-1;
            auto get=[&](int c){return c<0?0.:(i<0?0.:inv[i][c])-(j<0?0.:inv[j][c]);};
            coeff[r][0]=get(0)*gs;
            for(int k=0;k<count;++k)coeff[r][k+1]=get(branches[k].a)-get(branches[k].b);
        }
        return valid=true;
    }
    double tick(double x){
        if(!valid)return 0;
        std::array<double,K+1> u{};u[0]=x;
        for(int k=0;k<count;++k)u[k+1]=branches[k].h;
        auto dot=[&](int r){double v=0;for(int k=0;k<=count;++k)v+=coeff[r][k]*u[k];return v;};
        for(int k=0;k<count;++k){auto& b=branches[k];double v=dot(k+1);
            b.h=b.inductive?b.h-2*b.g*v:2*b.g*v-b.h;}
        return dot(0);
    }
};
class ToneNetwork {
    Network<10,5> net;
    std::array<double,4> old{{-1,-1,-1,-1}};
    bool oldJazz=false,oldBright=false,oldDeep=false;
public:
    void prepare(){*this=ToneNetwork{};}
    void configure(double fs,double bass,double mid,double treble,double volume,Config c){
        std::array<double,4> v{{bass,mid,treble,volume}};
        if(v==old&&c.jazz==oldJazz&&c.bright==oldBright&&c.deep==oldDeep)return;
        old=v;oldJazz=c.jazz;oldBright=c.bright;oldDeep=c.deep;
        // 0 plate Thevenin source, 1 slope, 2 treble top, 3 bass top,
        // 4 bass wiper, 5 treble/volume top, 6 volume wiper, 7 deep junction, 8 mid junction, 9 deep return.
        net.start(fs,38000);
        net.R(0,1,slopeR);
        net.C(0,2,trebleC);net.C(1,3,bassC);
        // Middle cap and pot to ground at the lower bass junction.
        net.C(1,8,midC);net.R(8,-1,1+100e3*circuit::audioTaper(mid));
        const double b=circuit::audioTaper(bass),t=circuit::audioTaper(treble),vol=circuit::audioTaper(volume);
        net.R(2,5,(1-t)*250e3);net.R(5,3,t*250e3);
        net.R(3,4,c.jazz?(1-b)*250e3:1.);
        net.R(4,8,1800+b*250e3);
        net.R(5,4,c.jazz?100e3:1e12);
        net.R(5,6,(1-vol)*100e3);net.R(6,-1,vol*100e3+1);
        net.R(6,-1,gridLeak);
        net.C(5,6,c.bright?250e-12:0.);
        net.R(3,7,c.deep?270e3:1e12);net.R(6,7,c.deep?270e3:1e12);
        net.R(7,9,c.deep?1e6:1.);net.R(9,-1,10e3);
        net.C(7,9,c.deep?10e-9:0.);
        net.finish(6);
    }
    double tick(double x){return net.tick(x);}
};
class FilterNetwork {
    Network<8,6> net;
    int oldHigh=-1,oldLow=-1;
    bool oldRefined=false;
public:
    void prepare(){*this=FilterNetwork{};}
    void configure(double fs,int high,int low,bool refined=false){
        high=std::clamp(high,0,6);low=std::clamp(low,0,6);
        if(high==oldHigh&&low==oldLow&&refined==oldRefined)return;
        oldHigh=high;oldLow=low;oldRefined=refined;
        // 0 plate; 1 coupling cap; 2 coil; 3 red; 4 white;
        // 5 selected low tap; 6 next grid. Resistor ladder collapsed
        // around its selected tap (unused taps are open).
        net.start(fs,38000);
        net.C(0,1,10e-9);net.L(1,2,coilH);net.R(2,3,coilSeriesR);
        net.C(0,4,1e-9);net.R(3,4,470e3);
        net.C(4,-1,2e-9); // Colgan 2019 revision, originally 3 nF
        if(refined)net.R(4,6,820e3); // documented high-branch mixing resistor
        net.C(4,6,highCaps[size_t(high)]);
        double above=1,below=1;
        for(int i=0;i<6;++i){if(i<low)above+=lowSteps[size_t(i)];else below+=lowSteps[size_t(i)];}
        // Node 7 is the final ladder tap, below the selected wiper.
        // Unused ladder taps are open, so these sums are exact resistances
        // (1 ohm stands in for a short at either switch endpoint).
        net.R(3,5,above);net.R(5,7,below);net.R(7,-1,12e3);
        net.C(3,7,10e-9);
        net.R(5,6,270e3);net.R(6,-1,100e3);
        net.finish(6);
    }
    double tick(double x){return net.tick(x);}
};

// 5751-inspired triode curve, reduced-order current law. Table solves
// the 100k plate-resistor load line at mu=70; not tube-curve measurements.
class Valve5751 {
    static constexpr double mu=70., k=.0011, offset=.45;
    double vk=1.5,pdc=0,alpha=0,dcA=0,B=280,Rk=1600;
    static const auto& table(){
        static const auto t=[]{
            std::array<double,32769> a{};
            constexpr double f=plateR*k/mu;
            for(size_t i=1;i<a.size();++i){
                const double q=double(i)/4096.;double u=q;
                for(int j=0;j<12;++j){double r=std::sqrt(u);u=std::max(0.,u-(u+f*u*r-q)/(1+1.5*f*r));}
                a[i]=u;
            }return a;
        }();return t;
    }
    static double solve(double vg,double supply,double cathode){
        const double q=vg-cathode+offset+supply/mu;
        if(q<=0)return supply;
        const double ix=std::min(q,7.99999)*4096.;
        const auto i=size_t(ix);const auto& a=table();
        const double u=a[i]+(ix-i)*(a[i+1]-a[i]);
        return std::clamp(supply+mu*(u-q),0.,supply);
    }
public:
    void prepare(double fs,double supply,double rk,double ck){
        (void)table();B=supply;Rk=rk;vk=1.5;
        alpha=1-std::exp(-1/(fs*rk*ck));dcA=1-std::exp(-1/(fs*.025));
        for(int i=0;i<100;++i)vk+=.12*((B-solve(0,B,vk))*Rk/plateR-vk);
        pdc=solve(0,B,vk);
    }
    double tick(double v,double supply){
        const double p=solve(std::clamp(v,-8.,std::max(.2,vk+.1)),supply,vk);
        vk+=alpha*((supply-p)*Rk/plateR-vk);pdc+=dcA*(p-pdc);
        return p-pdc;
    }
};
class Amp {
    double fs=192000, prev2=0,prevFollower=0,prevOut=0,energy=0;
    Valve5751 v1,v2;
    circuit::Triode v3;
    ToneNetwork tone;
    FilterNetwork filter;
    circuit::RC input,lnfb1,lnfb2,coupling,feedback,accentRC,transformer,presenceRC,supply;
    Config cfg{};
public:
    void prepare(double rate){
        *this=Amp{};fs=rate;
        v1.prepare(fs,280,1600,5e-6);v2.prepare(fs,280,2500,5e-6);
        v3.prepare(fs,280,100e3,1000,1e-6);
        tone.prepare();filter.prepare();
    }
    void configure(Config c,double b,double m,double t,double vol){
        cfg=c;tone.configure(fs,b,m,t,vol,c);filter.configure(fs,c.high,c.low,c.refined);
    }
    float tick(float x,double level,double presence,double sag,double bias){
        level=circuit::clamp01(level);presence=circuit::clamp01(presence);
        const double B=280*(1-.035*sag*energy);
        // 68k input stopper and estimated effective Miller C, 1M leak.
        const double grid=input.lp(double(x)*.8,fs,gridStop,100e-12)*gridLeak/(gridLeak+5000.);
        // AC-coupled taps, nominal divider ratios; one-sample feedback delay.
        const double f1=lnfb1.hp(prev2,fs,1e6,.1e-6)*100./1000100.;
        const double p1=v1.tick(grid-f1,B);
        const double vol=tone.tick(p1);
        const double f2=lnfb2.hp(prevFollower,fs,470e3,1e-6)*1000./471000.;
        // Unbypassed portions of cathode resistors captured as gain reduction.
        prev2=v2.tick(vol*.48-f2,B);
        const double filtered=filter.tick(prev2);
        const double p3=v3.tick(filtered*.13,B);
        prevFollower=std::clamp(p3*.92,-95.,95.); // cathode follower
        // 220k/220k dry/reverb mix, reduced dry branch; plugin reverb
        // remains the existing independent downstream effect.
        const double dry=coupling.hp(prevFollower*.5,fs,1e6,10e-9);
        double fb=feedback.lp(prevOut,fs,47000,1e-9);
        // 2021 Colgan/Richard revision: 1 uF across the 270 ohm
        // feedback resistor. Reduced-order feedback shelf relationship.
        const double accent=accentRC.hp(fb,fs,270,1e-6);
        if(cfg.midAccent)fb-=.68*accent;
        // Level pot -> phase inverter -> cathode followers -> two 6L6
        // pairs. Symmetric reduced-order push-pull current, not SPICE.
        const double drive=dry*circuit::audioTaper(level)*.105-fb*.28;
        const double b=.35+(bias-.5)*.24;
        auto current=[&](double g){double u=std::max(0.,b+g);return u*std::sqrt(u);};
        const double pp=2*(current(drive)-current(-drive));
        energy=supply.lp(std::min(1.,std::abs(pp)),fs,12000,8.2e-6);
        double y=std::tanh(pp*.44/(1+.16*sag*energy));
        y=transformer.lp(y,fs,2200,8.2e-9);
        y+=.12*(presence-.5)*presenceRC.hp(y,fs,10000,8e-9);
        prevOut=y;
        // Nominal DI-to-plugin output scaling: independent of the internal
        // feedback loop and conduction curve. Calibrated for useful lane
        // levels against the existing clean model, not a measured amp gain.
        return float(4.*y);
    }
};
} // namespace srv::sss002
