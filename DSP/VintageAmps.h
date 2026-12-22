#pragma once
#include "CircuitModels.h"
#include "Bluesbreaker.h"
#include <vector>
namespace srv::vintage {
enum Model { Legacy, Jtm100, TweedChamp, MusicMan, AC30, DualShowman, SuperLead, SilverChamp, HendrixKT66, BlackFlagEL34, HendrixLead, Showman, Filmosound385, Silvertone1484, ModelCount };
inline constexpr const char* names[]{"Legacy","JTM45/100 KT66","Champ 5F1","HD-130 Reverb","AC30 Top Boost","Dual Showman Reverb","Super Lead 100 EL34","Blackface / Silverface Champ","JTM45/100 KT66 (early revision)","JTM100 Black Flag EL34 (1967)","Super Lead 100 EL34 (1969-70)","Blackface Showman (non-reverb)","Filmosound 385 (6V6)","Silvertone 1484 Twin Twelve"};
inline constexpr const char* name(int m){return names[std::clamp(m,0,int(ModelCount)-1)];}
inline constexpr int preferredCab[]{0,7,8,9,10,11,4,12,13,13,14,16,18,19};
struct Config {int model=Legacy,channel=0; bool bright=true,low=false,halfPower=false;double normal=.5,filmoTone=.5,silverVol=.5,silverBass=.5,silverTreble=.5,silverReverb=0,silverSpeed=.5,silverDepth=0;int silverChannel=0;};
// Explicit nominal part sets. Output current/screen/supply parameters below
// are engineering estimates; not a fitted valve or output transformer model.
struct Parts {double B,r1,c1,r2,c2,coupling,feedback,powerGrid,powerCap,reservoir,preGain,piGain,powerDrive,outputScale,sagScale;};
inline constexpr std::array<Parts,ModelCount> parts{{
 {250,1500,25e-6,1500,25e-6,22e-9,27e3,220e3,100e-9,32e-6,1,1,1,1,.2},
 {310,1640,250e-6,820,1e-6,22e-9,27e3,220e3,100e-9,50e-6,.80,.28,.95,.91,.27},
 {250,1500,25e-6,1500,25e-6,22e-9,22e3,220e3,22e-9,16e-6,.85,.023,1.75,.48,.72},
 {270,1500,25e-6,1500,25e-6,22e-9,47e3,220e3,47e-9,100e-6,.75,.24,.9,.98,.12},
 {290,1500,25e-6,1500,25e-6,47e-9,0,220e3,100e-9,32e-6,.76,.23,1.5,.82,.58},
 {270,1500,25e-6,1500,25e-6,22e-9,820,220e3,100e-9,70e-6,.78,.26,.85,.94,.15},
 {330,2700,.68e-6,820,.68e-6,2.2e-9,47e3,220e3,22e-9,50e-6,.84,.30,1.3,.91,.22},
 {250,1500,25e-6,1500,25e-6,22e-9,2700,220e3,22e-9,20e-6,.84,.023,1.80,.48,.45},
 // Nominal revision families; supply, transformer and valve behavior are estimates.
 {325,1640,250e-6,820,250e-6,22e-9,27e3,220e3,100e-9,32e-6,.80,.27,.95,.92,.33},
 {330,1640,250e-6,820,250e-6,22e-9,27e3,220e3,100e-9,50e-6,.80,.30,1.2,.94,.22},
 {335,2700,.68e-6,820,.68e-6,2.2e-9,47e3,220e3,22e-9,50e-6,.84,.31,1.35,.94,.18},
 {270,1500,25e-6,1500,25e-6,22e-9,820,220e3,100e-9,70e-6,.78,.28,.88,.96,.14}
}};
class BritishStack {
    using Vec=std::array<double,7>;using Matrix=std::array<Vec,7>;
    struct Cap{int a,b;double c,g=0,h=0;};
    std::array<Cap,3> caps{{{0,2,270e-12},{1,3,22e-9},{1,5,22e-9}}};
    std::array<std::array<double,4>,4> reduced{};
    double fs=192000,lastB=-1,lastM=-1,lastT=-1;int lastModel=-1;bool valid=false;
    static constexpr double source=1e6/600.;
    static void stamp(Matrix& a,int x,int y,double g){
        if(x>=0)a[x][x]+=g;if(y>=0)a[y][y]+=g;
        if(x>=0&&y>=0){a[x][y]-=g;a[y][x]-=g;}
    }
public:
    void prepare(double rate){fs=rate;valid=false;lastModel=-1;for(auto& c:caps)c.h=0;}
    void configure(int model,double b,double m,double t){
        b=circuit::clamp01(b);m=circuit::clamp01(m);t=circuit::clamp01(t);
        if(valid&&model==lastModel&&b==lastB&&m==lastM&&t==lastT)return;
        const bool changed=model!=lastModel;lastModel=model;lastB=b;lastM=m;lastT=t;
        // 1966 shared-cathode Marshall 56k/270p; later EL34 33k/500p;
        // Vox top boost 100k slope, 50p treble, 22n bass and fixed 10k mid.
        const double slope=(model==SuperLead||model==HendrixLead)?33e3:model==AC30?100e3:56e3;
        const double tc=(model==SuperLead||model==HendrixLead)?500e-12:model==AC30?50e-12:270e-12;
        caps[0].c=tc;caps[1].c=caps[2].c=22e-9;
        Matrix a{},inv{};
        auto r=[&](int x,int y,double R){stamp(a,x,y,1e6/std::max(1.,R));};
        stamp(a,0,-1,source);r(0,1,slope);
        const double tp=model==AC30?1e6:250e3,bp=1e6,mp=model==AC30?10e3:25e3;
        r(2,6,(1-t)*tp);r(6,3,t*tp);r(3,4,circuit::audioTaper(b)*bp);
        if(model==AC30)m=.68;
        r(4,5,(1-m)*mp);r(5,-1,m*mp);r(6,-1,1e6);
        for(auto& c:caps){if(changed)c.h=0;c.g=2*fs*c.c*1e6;stamp(a,c.a,c.b,c.g);}
        for(int i=0;i<7;++i)inv[i][i]=1;
        for(int k=0;k<7;++k){
            int p=k;for(int i=k+1;i<7;++i)if(std::abs(a[i][k])>std::abs(a[p][k]))p=i;
            if(std::abs(a[p][k])<1e-14){valid=false;return;}
            std::swap(a[k],a[p]);std::swap(inv[k],inv[p]);double d=a[k][k];
            for(int i=0;i<7;++i){a[k][i]/=d;inv[k][i]/=d;}
            for(int i=0;i<7;++i)if(i!=k){double q=a[i][k];for(int j=0;j<7;++j){a[i][j]-=q*a[k][j];inv[i][j]-=q*inv[k][j];}}
        }
        for(int row=0;row<4;++row){
            auto coeff=[&](int col){return row==0?inv[6][col]:inv[caps[row-1].a][col]-inv[caps[row-1].b][col];};
            reduced[row][0]=coeff(0)*source;
            for(int j=0;j<3;++j)reduced[row][j+1]=coeff(caps[j].a)-coeff(caps[j].b);
        }valid=true;
    }
    double tick(double x){
        if(!valid)return 0;
        const double h0=caps[0].h,h1=caps[1].h,h2=caps[2].h;
        auto dot=[&](const std::array<double,4>& r){return r[0]*x+r[1]*h0+r[2]*h1+r[3]*h2;};
        const double out=dot(reduced[0]);
        for(int i=0;i<3;++i)caps[i].h=std::clamp(2*caps[i].g*dot(reduced[i+1])-caps[i].h,-1e6,1e6);
        return out;
    }
};
// Component-informed reduced-order models: no measured transformer or valve curves.
class MidCenturyAmp {
    double fs=192000,energy=0,b=.5,t=.5,phase=0,previous=0;
    int model=-1;Config cfg{};
    circuit::Triode v1,v2,driver;
    circuit::RC inputHP,pentodeBias,low,high,couple,gridA,gridB,cathode,supply,out,rvDamp;
    std::vector<float> spring;size_t pos=0;
public:
    void prepare(double rate){fs=rate;spring.assign(size_t(fs*.047)+1,0.f);model=-1;}
    void invalidate(){model=-1;}
    void configure(Config c,double bass,double treble){
        if(model!=c.model){
            model=c.model;const bool filmo=model==Filmosound385;
            v1.prepare(fs,filmo?250:300,100e3,1500,25e-6);
            v2.prepare(fs,filmo?250:300,100e3,1500,25e-6);
            driver.prepare(fs,filmo?250:300,47e3,1500,25e-6);
            inputHP={};pentodeBias={};low={};high={};couple={};gridA={};gridB={};cathode={};supply={};out={};rvDamp={};
            energy=phase=previous=0;pos=0;std::fill(spring.begin(),spring.end(),0.f);
        }
        cfg=c;b=bass;t=treble;
    }
    float tick(float x,double volume,double master,double sag,double bias){
        const bool f=model==Filmosound385;
        const double B=(f?250.:300.)*(1-.07*energy*sag);
        double q=inputHP.hp(x*(cfg.low&&!f?.5:1.),fs,1e6,22e-9);
        // 5879 pentode voltage gain and cathode dynamics; 12AX7 channels on 1484.
        double pre;
        if(f){
            const double k=pentodeBias.lp(std::abs(q),fs,2200,50e-6);
            pre=8.5*std::tanh(q*1.25/(1.+.35*k));
        }else pre=v1.tick(q*.8,B)*.16;
        // Reduced-order passive bass/treble shelves; opposing ganged Filmo tone.
        const double tone=circuit::clamp01(cfg.filmoTone);
        const double bass=f?1-tone:(cfg.silverChannel?cfg.silverBass:b);
        const double treble=f?tone:(cfg.silverChannel?cfg.silverTreble:t);
        const double l=low.lp(pre,fs,100e3,4.7e-9),h=high.hp(pre,fs,100e3,680e-12);
        const double eq=(.25+.75*bass)*l+.60*(pre-l-h)+(.18+.82*treble)*h;
        const double vol=circuit::audioTaper(!f&&cfg.silverChannel?cfg.silverVol:volume);
        double signal=v2.tick(eq*vol*.17,B)*.16;
        if(!f&&cfg.silverChannel){
            if(!spring.empty()){
                const size_t other=(pos+spring.size()/3)%spring.size();
                const double wet=.7*spring[pos]+.3*spring[other];
                spring[pos]=float(std::clamp(signal+.52*rvDamp.lp(wet,fs,10e3,4.7e-9),-3.,3.));
                pos=(pos+1)%spring.size();signal+=wet*.45*cfg.silverReverb;
            }
            phase+=6.283185307179586*(2.0+8.0*cfg.silverSpeed)/fs;
            if(phase>6.283185307179586)phase-=6.283185307179586;
            signal*=1.-.8*cfg.silverDepth*(.5+.5*std::sin(phase));
        }
        double pair=std::tanh(driver.tick(couple.hp(signal,fs,220e3,22e-9)*.20,B)*.045-previous*.06)*(f?1.0:1.2);
        double ga=pair-.25*gridA.lp(std::max(0.,pair-.35),fs,220e3,22e-9);
        double gb=-pair-.25*gridB.lp(std::max(0.,-pair-.35),fs,220e3,22e-9);
        const double idle=(f?.36:.26)+.25*(bias-.5);
        const double shift=f?.22*cathode.lp(std::abs(pair),fs,225,50e-6):0.;
        auto current=[&](double g){double u=std::max(0.,idle+g-shift);return std::min(2.8,u*std::sqrt(u));};
        const double ia=current(ga),ib=current(gb);
        energy=supply.lp(std::max(0.,ia+ib-2*idle*std::sqrt(idle)),fs,f?1200:470,f?20e-6:100e-6);
        previous=out.lp(std::tanh((ia-ib)/(1.+(f?.55:.13)*sag*energy)),fs,1500,16e-9);
        return float(previous*master*(f?.65:.92));
    }
};
class Amp {
    MidCenturyAmp special;
    double fs=192000,energy=0,prev=0,opState=0,common=1.5,commonAlpha=0;
    double normalVol=.5,b=.5,m=.5,t=.5,cf=0;
    Config cfg{};int active=-1;
    circuit::Triode v1,vN,v2,v3;
    circuit::ToneStack american;BritishStack british;
    circuit::RC in,brightRC,normalCouple,couple1,mixBright,cfDC,couple2,fb,fbHigh,blockA,blockB,screen,supply,output,opLow,opHigh,opFilter,powerBias;
    static double follower(double grid,double B,double seed){
        double v=std::clamp(seed,0.,B);
        for(int i=0;i<5;++i){double u=std::max(0.,grid-v+(B-v)/100.+.45),rt=std::sqrt(u);
            double f=v-125.*u*rt,df=1.+125.*1.5*rt*1.01;double next=std::clamp(v-f/df,0.,B);
            if(std::abs(v-next)<1e-5){v=next;break;}v=next;}
        return v;
    }
    void reset(int model){
        const auto& p=parts[size_t(model)];
        v1.prepare(fs,p.B,100e3,p.r1,p.c1);vN.prepare(fs,p.B,100e3,1640,250e-6);
        v2.prepare(fs,p.B,100e3,p.r2,p.c2);v3.prepare(fs,p.B,100e3,1500,25e-6);
        common=v1.cathodeVolts();commonAlpha=1-std::exp(-1/(fs*820*250e-6));
        in={};brightRC={};normalCouple={};couple1={};mixBright={};cfDC={};couple2={};fb={};fbHigh={};blockA={};blockB={};screen={};supply={};output={};opLow={};opHigh={};opFilter={};powerBias={};
        cf=follower(v2.plateVolts(),p.B,v2.plateVolts());cfDC.z=cf;
        energy=prev=opState=0;american.prepare(fs);british.prepare(fs);active=model;
    }
public:
    void prepare(double rate){fs=rate;special.prepare(rate);active=-1;reset(Legacy);}
    void configure(Config c,double bass,double mid,double treble){
        c.model=std::clamp(c.model,1,int(ModelCount)-1);
        if(c.model>=Filmosound385){special.configure(c,bass,treble);active=c.model;return;}
        if(c.model!=active){special.invalidate();reset(c.model);normalVol=c.normal;}
        cfg=c;b=circuit::clamp01(bass);m=circuit::clamp01(mid);t=circuit::clamp01(treble);
        if(active==Jtm100||active==SuperLead||active==AC30||active==HendrixKT66||active==BlackFlagEL34||active==HendrixLead)british.configure(active,b,m,t);
        if(active==DualShowman||active==SilverChamp||active==Showman)american.configureModel((active==DualShowman||active==Showman)?6:1,false,b,m,t);
    }
    float tick(float input,double volume,double master,double presence,double sag,double bias){
        if(active<=0)return input;
        if(active>=Filmosound385)return special.tick(input,volume,master,sag,bias);
        const auto& p=parts[size_t(active)];volume=circuit::audioTaper(volume);master=circuit::clamp01(master);
        presence=circuit::clamp01(presence);sag=circuit::clamp01(sag);bias=circuit::clamp01(bias);
        normalVol+=(cfg.normal-normalVol)/(1+fs*.012);const double nv=circuit::audioTaper(normalVol);
        const double B=p.B*(1-.11*sag*std::min(energy,1.)); // preamp / phase-inverter supply remains separate
        const double grid=in.lp(input*p.preGain*(cfg.low?.5:1.),fs,cfg.low?68e3:34e3,100e-12);
        const bool isBritish=active==Jtm100||active==SuperLead||active==AC30||active==HendrixKT66||active==BlackFlagEL34||active==HendrixLead;
        const bool single=active==TweedChamp||active==SilverChamp;
        double pre=0;
        if(isBritish){
            const bool high=cfg.channel!=1,normal=cfg.channel!=0;
            double a=0,n=0;
            if(active==Jtm100||active==HendrixKT66||active==BlackFlagEL34){
                a=v1.tickShared(high?grid:0,B,common);n=vN.tickShared(normal?grid:0,B,common);
                common+=commonAlpha*(820*(v1.plateCurrent(B)+vN.plateCurrent(B))-common);
            }else{a=v1.tick(high?grid:0,B);n=vN.tick(normal?grid:0,B);}
            a=couple1.hp(a,fs,1e6,p.coupling);n=normalCouple.hp(n,fs,1e6,22e-9);
            const double brightC=(active==SuperLead||active==HendrixLead)?4700e-12:active==BlackFlagEL34?500e-12:100e-12;
            double highSignal=a*volume;
            if(cfg.bright&&volume>0&&high)highSignal+=(1-volume)*brightRC.hp(a,fs,std::max(1.,1e6*(1-volume)),brightC);
            double normalSignal=n*nv;
            const double mixer=(active==SuperLead||active==HendrixLead||active==BlackFlagEL34)?470e3:270e3;
            const double g=1/mixer,load=1/1e6;
            double sum=(highSignal*g+normalSignal*g)/(2*g+load);
            if(high&&active!=AC30)sum+=.28*mixBright.hp(highSignal-sum,fs,mixer,500e-12);
            // Normal AC30 channel does not traverse the Top Boost EQ.
            if(active==AC30&&cfg.channel==1)pre=v2.tick(normalSignal*.16,B)*.48;
            else{v2.tickUnbypassed(sum*.20,B);cf=follower(v2.plateVolts(),B,cf);
                pre=british.tick(cfDC.hp(cf,fs,1e6,22e-9));}
        }else if(active==MusicMan){
            // LM301 input and active tone network. Band shelves are derived
            // from RC time constants; simplified compensation and slew limit.
            double z=couple1.hp(grid,fs,220e3,47e-9);
            const double lo=opLow.lp(z,fs,10e3,100e-9),hi=opHigh.hp(z,fs,10e3,3e-9);
            const double eq=lo*(.35+1.65*b)+(z-lo-hi)*(.30+1.7*m)+hi*(.30+1.7*t);
            const double goal=std::clamp(eq*(1+18*volume),-9.,9.);
            opState+=std::clamp(goal-opState,-500000./fs,500000./fs);
            const double solid=opFilter.lp(opState,fs,10e3,3e-9);
            pre=v3.tick(solid*.31*master,B)*.48;
        }else{
            double a=v1.tick(grid,B);
            if(active==DualShowman||active==SilverChamp||active==Showman)a=american.tick(a);
            if(cfg.bright&&(active==DualShowman||active==Showman)&&volume>0)a+=(1-volume)*brightRC.hp(a,fs,std::max(1.,(1-volume)*1e6),120e-12);
            const double f=fb.lp(prev,fs,2200,15e-9);
            const double feedback=single?(active==TweedChamp?.024:.034):.10;
            double second=v2.tick(couple1.hp(a*volume,fs,1e6,22e-9)*.23-f*feedback,B);
            pre=(single||active==Showman)?second:v3.tick(second*.09,B)*.52;
        }
        double sig=couple2.hp(pre,fs,1e6,22e-9);
        double f=fbHigh.lp(prev,fs,5e3,100e-9);
        const double nfb=isBritish?(active==AC30?0:5000./(5000.+p.feedback)):(active==DualShowman||active==Showman)?.12:active==MusicMan?.15:0;
        sig=sig*p.piGain-nfb*(f+(1-presence)*(prev-f));
        // Champ uses a single-ended cathode-biased 6V6 with grid blocking,
        // rather than a push-pull differential transfer.
        const double rail=active==MusicMan&&cfg.halfPower?.72:1.;
        const double idle=single?.34+.24*(bias-.5):active==AC30?.42+.18*(bias-.5):.28+.25*(bias-.5);
        const double droop=p.sagScale*sag*energy;
        auto current=[&](double g){double u=std::max(0.,idle+g);return std::min(2.8*rail,u*std::sqrt(u));};
        double ia,ib,pp;
        if(single){
            double g=std::clamp(sig,-1.4,1.4)*p.powerDrive;
            g-=.28*blockA.lp(std::max(0.,g-.26),fs,p.powerGrid,p.powerCap);
            ia=current(g-.16*powerBias.lp(std::abs(g),fs,470,25e-6));ib=idle*std::sqrt(idle);
            pp=ia-ib;
        }else{
            double pair=std::tanh(sig/rail)*p.powerDrive*rail;
            double ga=pair,gb=-pair;
            ga-=.24*blockA.lp(std::max(0.,ga-.33),fs,p.powerGrid,p.powerCap);
            gb-=.24*blockB.lp(std::max(0.,gb-.33),fs,p.powerGrid,p.powerCap);
            double cath=(active==AC30?.16:0)*powerBias.lp(std::abs(pair),fs,50,250e-6);
            ia=current(ga-cath);ib=current(gb-cath);pp=ia-ib;
        }
        const double draw=std::clamp(ia+(single?0:ib)-(single?1:2)*idle*std::sqrt(idle),0.,2.);
        energy=supply.lp(draw,fs,single?2200:1000,p.reservoir);
        const double screenLoss=screen.lp(draw,fs,470,p.reservoir);
        double y=std::tanh(pp/(1.+droop+.12*sag*screenLoss))*p.outputScale;
        // AC30 Cut shunts the opposite-phase HF signal: larger Cut darkens.
        double R=active==AC30?1000.+presence*16000.:1600.;
        y=output.lp(y,fs,R,active==AC30?10e-9:16e-9);
        if(active==MusicMan&&cfg.halfPower)y*=.70710678; // estimated reduced plate rail and output power
        prev=y;
        return float(std::clamp(y*(active==MusicMan?1.:master),-2.,2.));
    }
};
}
