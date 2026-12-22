#pragma once
#include "Parameters.h"
#include "Effects.h"
#include <string>
namespace srv {
enum InputParam:size_t {pickupOn,loadMode,loadK,coilK,coilH,cablePF,volumeK,InputCount};
inline constexpr std::array<Spec,InputCount> inputSpecs{{
    {"on","Pickup loading",Group::Amp,0,1,1,0,"","Off|On"},
    {"mode","Load source",Group::Amp,0,1,1,0,"","Manual|Auto first device"},
    {"ohms","Input load",Group::Amp,10,2000,1,1000,"kohm",nullptr},
    {"coilR","Pickup resistance",Group::Amp,3,20,.1f,6,"kohm",nullptr},
    {"coilL","Pickup inductance",Group::Amp,.8f,10,.1f,2.5f,"H",nullptr},
    {"cable","Total capacitance",Group::Amp,100,1500,5,470,"pF",nullptr},
    {"volume","Guitar pot load",Group::Amp,100,1000,5,250,"kohm",nullptr}
}};
enum AuxParam:size_t {auxOn,auxType,auxPre,auxSize,auxDecay,auxDamp,auxLow,auxHigh,auxReturn,AuxCount};
inline constexpr std::array<Spec,AuxCount> auxSpecs{{
    {"on","Power",Group::Effects,0,1,1,0,"","Off|On"},
    {"type","Algorithm",Group::Effects,0,6,1,2,"","Short spring|Long spring|Plate|Studio room|Hall|Chamber|Ambient"},
    {"predelay","Pre-delay",Group::Effects,0,160,1,18,"ms",nullptr},
    {"size","Size",Group::Effects,0,100,1,50,"%",nullptr},
    {"decay","Decay",Group::Effects,0,100,1,45,"%",nullptr},
    {"damp","Damping",Group::Effects,0,100,1,50,"%",nullptr},
    {"low","Low cut",Group::Effects,40,700,1,150,"Hz",nullptr},
    {"high","High cut",Group::Effects,1000,12000,10,6700,"Hz",nullptr},
    {"return","Return",Group::Effects,-60,6,.1f,-8,"dB",nullptr}
}};
inline constexpr Spec sendSpec{"send","Aux send",Group::Effects,0,100,1,0,"%",nullptr};
inline constexpr Spec detailSpec{"detail","Refined circuit",Group::Amp,0,1,1,0,"","Original|Refined"};
inline constexpr Spec legacySwitchSpec{"rackPower","Rack power",Group::Pedals,0,1,1,1,"","Off|On"};
template<size_t N> inline std::array<float,N> studioDefaults(const std::array<Spec,N>& a){std::array<float,N> v{};for(size_t i=0;i<N;++i)v[i]=a[i].def;return v;}
using InputValues=std::array<float,InputCount>;
using AuxValues=std::array<float,AuxCount>;
inline float studioValue(const Spec& s,float v) noexcept {return std::isfinite(v)?std::clamp(v,s.min,s.max):s.def;}
inline float iv(const InputValues& a,InputParam p){return studioValue(inputSpecs[p],a[p]);}
inline float av(const AuxValues& a,AuxParam p){return studioValue(auxSpecs[p],a[p]);}
inline std::string inputId(size_t i){return std::string("input9_")+inputSpecs[i].id;}
inline std::string auxId(int bus,size_t i){return std::string("aux9")+char('A'+bus)+"_"+auxSpecs[i].id;}
inline std::string sendId(int lane,int bus){return std::string("send9")+char('A'+lane)+char('A'+bus);}
inline std::string ampDetailId(int lane){return std::string("ampDetail9")+char('A'+lane);}
inline std::string tsDetailId(int lane){return std::string("tsDetail9")+(lane<0?"Global":std::string(1,char('A'+lane)));}
inline std::string legacyPowerId(int i){return std::string("globalLegacyPower9")+std::to_string(i);}
// Stable drag/drop insertion: move an item to the target's old index.
template<size_t N> inline std::array<int,N> moveOrderItem(std::array<int,N> order,int from,int to) noexcept {
    auto a=std::find(order.begin(),order.end(),from),b=std::find(order.begin(),order.end(),to);
    if(a==order.end()||b==order.end()||a==b)return order;
    if(a<b)std::rotate(a,a+1,b+1);else std::rotate(b,a,a+1);
    return order;
}
struct StudioSettings{
    InputValues pickup=studioDefaults(inputSpecs);
    std::array<AuxValues,2> aux{{studioDefaults(auxSpecs),studioDefaults(auxSpecs)}};
    std::array<std::array<float,2>,4> sends{};
    std::array<float,4> ampDetail{};
    std::array<float,5> tsDetail{}; // global at index zero; lane A-D at 1-4
    std::array<float,4> legacyGlobalPower{{1,1,1,1}};
};
// Series R/L pickup driving cable capacitance and parallel pot/device load.
// Bilinear transform of H(s)=1/(LCs^2+(RC+L/Rload)s+1+R/Rload).
// This is a digital loading approximation, NOT hardware impedance switching.
class PickupLoad{
    struct Coeff{double b0=1,b1=0,b2=0,a1=0,a2=0;};
    Coeff now{},target{};
    double z1=0,z2=0,fs=48000,k=0,wet=0,wanted=0;
    bool first=true;
public:
    void prepare(double rate){fs=rate;z1=z2=0;now=target={};wet=wanted=0;first=true;k=1-std::exp(-1/(.012*fs));}
    void configure(const InputValues& p,float loadKOhm) noexcept{
        double r=1000*iv(p,coilK),l=iv(p,coilH),c=1e-12*iv(p,cablePF);
        double load=1000./(1./std::max(2.f,loadKOhm)+1./iv(p,volumeK));
        double a=l*c,b=r*c+l/load,d=1+r/load,q=2*fs;
        double norm=a*q*q+b*q+d;
        target={1/norm,2/norm,1/norm,(-2*a*q*q+2*d)/norm,(a*q*q-b*q+d)/norm};
        wanted=iv(p,pickupOn)>.5f?1.:0.;
        if(first){now=target;wet=wanted;first=false;}
    }
    float tick(float x) noexcept{
        // Convex interpolation of stable second-order denominators.
        now.b0+=k*(target.b0-now.b0);now.b1+=k*(target.b1-now.b1);now.b2+=k*(target.b2-now.b2);
        now.a1+=k*(target.a1-now.a1);now.a2+=k*(target.a2-now.a2);
        wet+=k*(wanted-wet);
        double y=now.b0*x+z1;z1=now.b1*x-now.a1*y+z2;z2=now.b2*x-now.a2*y;
        if(wet<1e-8&&wanted==0){wet=0;return x;}
        return float(x+(y-x)*wet);
    }
    bool active()const noexcept{return wet>0||wanted>0;}
};
class SharedReverb{
    std::array<SpatialReverb,2> verb;
    float gainNow=0,goal=0,sm=0;bool initialized=false,awake=false;
    int silent=0;
public:
    void prepare(float fs){for(int c=0;c<2;++c)verb[c].prepare(fs,c);gainNow=goal=0;sm=1-std::exp(-1.f/(.02f*fs));initialized=false;awake=false;silent=0;}
    void configure(const AuxValues& a) noexcept {
        goal=av(a,auxOn)>.5f?std::pow(10.f,av(a,auxReturn)*.05f):0.f;
        // Turn-off fades the wet return; do not feed a disabled rack.
        if(!initialized){gainNow=goal;initialized=true;}
        if(goal>0)awake=true;
        if(awake)for(auto& v:verb)v.configure(1+int(av(a,auxType)),av(a,auxSize),av(a,auxDecay),av(a,auxDamp),av(a,auxLow),av(a,auxHigh),av(a,auxPre));
    }
    bool active()const noexcept{return awake;}
    std::array<float,2> tick(float left,float right) noexcept{
        if(!awake)return {};
        gainNow+=sm*(goal-gainNow);
        // Crossfeed recreates stereo space even with a mono send.
        const float l=verb[0].tick(goal>0?.8f*left+.2f*right:0.f);
        const float r=verb[1].tick(goal>0?.8f*right+.2f*left:0.f);
        if(goal==0&&gainNow<1e-6f&&std::abs(l)+std::abs(r)<1e-7f){if(++silent>48000){awake=false;gainNow=0;silent=0;}}
        else silent=0;
        return {l*gainNow,r*gainNow};
    }
};
}
