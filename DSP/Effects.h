#pragma once
#include "Parameters.h"
#include <vector>
#include <string>
namespace srv {
enum FxParam:size_t {tremOn,delayOn,reverbOn,rotaryOn,spaceType,preDelay,spaceSize,spaceDamp,spaceLow,spaceHigh,namOn,irOn,namCab,fxMask,fxSequence,fxLegacyOrder,FXCount};
inline constexpr std::array<Spec,FXCount> fxSpecs{{
    {"tremOn","Tremolo",Group::Effects,0,1,1,1,"","Off|On"},
    {"delayOn","Delay",Group::Effects,0,1,1,1,"","Off|On"},
    {"reverbOn","Reverb",Group::Effects,0,1,1,1,"","Off|On"},
    {"rotaryOn","Rotary",Group::Effects,0,1,1,1,"","Off|On"},
    {"spaceType","Reverb algorithm",Group::Effects,0,7,1,0,"","Original|Short spring|Long spring|Plate|Studio room|Hall|Chamber|Ambient"},
    {"preDelay","Pre-delay",Group::Effects,0,160,1,8,"ms",nullptr},
    {"size","Size",Group::Effects,0,100,1,50,"%",nullptr},
    {"damping","Damping",Group::Effects,0,100,1,50,"%",nullptr},
    {"lowCut","Reverb low cut",Group::Effects,40,700,1,150,"Hz",nullptr},
    {"highCut","Reverb high cut",Group::Effects,1000,12000,10,6700,"Hz",nullptr},
    {"namOn","NAM capture",Group::Amp,0,1,1,0,"","Off|On"},
    {"irOn","User IR",Group::Cabinet,0,1,1,0,"","Off|On"},
    {"namCab","NAM includes cabinet",Group::Cabinet,0,1,1,0,"","Amp only|Full rig"},
    {"installed8","Installed effects",Group::Effects,0,7,1,7,"",nullptr},
    {"order8","Effect sequence",Group::Effects,0,5,1,0,"","Trem / Delay / Reverb|Trem / Reverb / Delay|Delay / Trem / Reverb|Delay / Reverb / Trem|Reverb / Trem / Delay|Reverb / Delay / Trem"},
    {"legacyOrder10","Legacy rack reorder",Group::Effects,0,1,1,0,"","Original|Custom"}
}};
using FxValues=std::array<float,FXCount>;
inline FxValues fxDefaults(){FxValues r{};for(size_t i=0;i<FXCount;++i)r[i]=fxSpecs[i].def;return r;}
inline float fxValue(const FxValues& a,FxParam p){auto& s=fxSpecs[p];float v=a[p];if(!std::isfinite(v))return s.def;v=std::clamp(v,s.min,s.max);return s.choices?std::round(v):v;}
inline std::string fxId(int lane,size_t p){return std::string("fx")+char('A'+lane)+"_"+fxSpecs[p].id;}
using EffectOrder=std::array<int,3>;
inline constexpr std::array<EffectOrder,6> effectOrders{{{{0,1,2}},{{0,2,1}},{{1,0,2}},{{1,2,0}},{{2,0,1}},{{2,1,0}}}};
inline EffectOrder effectOrder(const FxValues& f) noexcept{return effectOrders[size_t(int(fxValue(f,fxSequence)))];}
inline int encodeEffectOrder(const EffectOrder& o) noexcept{for(int i=0;i<6;++i)if(effectOrders[size_t(i)]==o)return i;return 0;}
inline bool fxInstalled(const FxValues& f,int i) noexcept{return i>=0&&i<3&&(int(fxValue(f,fxMask))&(1<<i))!=0;}
// A rack card must be installed, powered and have a nonzero wet mix.
inline int activeEffectMask(const FxValues& f,const Values& t) noexcept {
    constexpr Param mixControls[]{tremolo,delay,reverb};
    int mask=0;for(int i=0;i<3;++i)if(fxInstalled(f,i)&&fxValue(f,FxParam(i))>.5f&&safeValue(mixControls[i],t[mixControls[i]])>0.f){
        if(i!=2||safeValue(reverbType,t[reverbType])>0.f||fxValue(f,spaceType)>0.f)mask|=1<<i;
    }return mask;
}
enum PerfParam:size_t {monoDI,autoHeadroom,PerfCount};
inline constexpr std::array<Spec,PerfCount> perfSpecs{{
    {"monoDI","Input processing",Group::Amp,0,1,1,0,"","Stereo|Mono DI ( efficient )"},
    {"autoHeadroom","Mixer headroom",Group::Amp,0,1,1,0,"","Manual|Auto protect"}
}};
using PerfValues=std::array<float,PerfCount>;
inline PerfValues perfDefaults(){return {0,0};}
enum CabParam:size_t {cabMode,secondCab,secondMic,secondPosition,secondIR,secondLevel,firstMic2,firstPos2,firstBlend,secondMic2,secondPos2,secondBlend,laneRoute,firstSide,firstY,firstDistance,firstSide2,firstY2,firstDistance2,secondSide,secondY,secondDistance,secondSide2,secondY2,secondDistance2,eraCabA,eraCabB,hendrixCabA,hendrixCabB,midCenturyCabA,midCenturyCabB,CabCount};
inline constexpr std::array<Spec,CabCount> cabSpecs{{
    {"mode","Cabinet mode",Group::Cabinet,0,1,1,0,"","Single cabinet|Dual cabinet stereo"},
    {"secondCab","Cabinet B",Group::Cabinet,0,6,1,1,"","4x10 American|1x15 American|4x12 High Power|2x12 American|4x12 British|Rotating 1x10|Bypass"},
    {"secondMic","Cab B mic 1",Group::Cabinet,0,2,1,1,"","Dynamic|Ribbon|Condenser"},
    {"secondPosition","Cab B mic 1 position",Group::Cabinet,0,100,1,45,"%",nullptr},
    {"secondIR","Cab B user IR",Group::Cabinet,0,1,1,0,"","Native|User IR"},
    {"secondLevel","Cab B level",Group::Cabinet,-24,12,.1f,0,"dB",nullptr},
    {"firstMic2","Cab A mic 2",Group::Cabinet,0,2,1,1,"","Dynamic|Ribbon|Condenser"},
    {"firstPos2","Cab A mic 2 position",Group::Cabinet,0,100,1,65,"%",nullptr},
    {"firstBlend","Cab A mic 2 blend",Group::Cabinet,0,100,1,0,"%",nullptr},
    {"secondMic2","Cab B mic 2",Group::Cabinet,0,2,1,0,"","Dynamic|Ribbon|Condenser"},
    {"secondPos2","Cab B mic 2 position",Group::Cabinet,0,100,1,25,"%",nullptr},
    {"secondBlend","Cab B mic 2 blend",Group::Cabinet,0,100,1,0,"%",nullptr},
    {"laneRoute","Output destination",Group::Amp,0,2,1,0,"","Main mix|Main + own stem|Own stem only"},
    {"firstSide","Cab A mic 1 X side",Group::Cabinet,0,1,1,1,"","Left|Right"},
    {"firstY","Cab A mic 1 Y",Group::Cabinet,-100,100,1,0,"%",nullptr},
    {"firstDistance","Cab A mic 1 distance",Group::Cabinet,2,100,.5f,2,"cm",nullptr},
    {"firstSide2","Cab A mic 2 X side",Group::Cabinet,0,1,1,1,"","Left|Right"},
    {"firstY2","Cab A mic 2 Y",Group::Cabinet,-100,100,1,0,"%",nullptr},
    {"firstDistance2","Cab A mic 2 distance",Group::Cabinet,2,100,.5f,2,"cm",nullptr},
    {"secondSide","Cab B mic 1 X side",Group::Cabinet,0,1,1,1,"","Left|Right"},
    {"secondY","Cab B mic 1 Y",Group::Cabinet,-100,100,1,0,"%",nullptr},
    {"secondDistance","Cab B mic 1 distance",Group::Cabinet,2,100,.5f,2,"cm",nullptr},
    {"secondSide2","Cab B mic 2 X side",Group::Cabinet,0,1,1,1,"","Left|Right"},
    {"secondY2","Cab B mic 2 Y",Group::Cabinet,-100,100,1,0,"%",nullptr},
    {"secondDistance2","Cab B mic 2 distance",Group::Cabinet,2,100,.5f,2,"cm",nullptr},
    {"eraCabA","Vintage cabinet A",Group::Cabinet,0,6,1,0,"","Legacy|British 4x12 Greenback|American 1x8 Tweed|JBL 2x12 open-back|British 2x12 Alnico|JBL 2x15|American 1x8 Blackface"},
    {"eraCabB","Vintage cabinet B",Group::Cabinet,0,6,1,0,"","Legacy|British 4x12 Greenback|American 1x8 Tweed|JBL 2x12 open-back|British 2x12 Alnico|JBL 2x15|American 1x8 Blackface"},
    {"hendrixCabA","Period speaker cabinet A",Group::Cabinet,0,5,1,0,"","Off|G12H 55Hz straight|G12H 55Hz slant|G12M 75Hz|JBL D130F 2x15|Twin 2x12"},
    {"hendrixCabB","Period speaker cabinet B",Group::Cabinet,0,5,1,0,"","Off|G12H 55Hz straight|G12H 55Hz slant|G12M 75Hz|JBL D130F 2x15|Twin 2x12"},
    {"midCenturyCabA","Mid-century cabinet A",Group::Cabinet,0,2,1,0,"","Off|American 1x12 P12Q|Silvertone 2x12 C12Q"},
    {"midCenturyCabB","Mid-century cabinet B",Group::Cabinet,0,2,1,0,"","Off|American 1x12 P12Q|Silvertone 2x12 C12Q"}
}};
using CabValues=std::array<float,CabCount>;
inline CabValues cabDefaults(){CabValues p{};for(size_t i=0;i<CabCount;++i)p[i]=cabSpecs[i].def;return p;}
inline float cabValue(const CabValues& a,CabParam p){auto& s=cabSpecs[p];float v=a[p];if(!std::isfinite(v))return s.def;v=std::clamp(v,s.min,s.max);return s.choices?std::round(v):v;}
inline constexpr int nativeCabCount=20; // index 6 is the original bypass sentinel
inline int nativeCabModel(const CabValues& c,bool b,int base) noexcept {
    int mc=int(cabValue(c,b?midCenturyCabB:midCenturyCabA));if(mc>0)return 17+mc;
    int h=int(cabValue(c,b?hendrixCabB:hendrixCabA));if(h>0)return 12+h;
    int id=int(cabValue(c,b?eraCabB:eraCabA));return id>0?id+6:std::clamp(base,0,6);
}
inline constexpr const char* cabNames[]{"4x10 American","1x15 American","4x12 High Power","2x12 American","4x12 British","Rotating 1x10","Bypass","British 4x12 Greenback","American 1x8 Tweed","JBL 2x12 open-back","British 2x12 Alnico","JBL 2x15","American 1x8 Blackface","British 4x12 G12H 55Hz straight","British 4x12 G12H 55Hz slant","British 4x12 G12M 75Hz","JBL D130F 2x15","American Twin 2x12","American 1x12 P12Q (Filmosound)","Silvertone 2x12 C12Q"};
inline std::string cabId(int lane,size_t p){return std::string("cab")+char('A'+lane)+"_"+cabSpecs[p].id;}
// Existing 0..100 X offset IDs and ranges remain intact. New side is the sign;
// Y is signed (+ above center), distance is in cm. A shared mapping is used
// for UI control binding and DSP, preventing swapped mic/cab coordinates.
struct MicAxes {CabParam side,y,distance;};
inline constexpr MicAxes micAxes[2][2]{
    {{firstSide,firstY,firstDistance},{firstSide2,firstY2,firstDistance2}},
    {{secondSide,secondY,secondDistance},{secondSide2,secondY2,secondDistance2}}
};
inline float signedMicX(float magnitude,float side) noexcept{return (side>.5f?1.f:-1.f)*std::clamp(magnitude,0.f,100.f);}

// Stable 4-line feedback delay network. Presets vary delay ratios, diffusion,
// feedback and damping. Spring variants are dispersed-network approximations.
class SpatialReverb {
    struct Line{
        std::vector<float> data;size_t pos=0;
        void prepare(size_t n){data.assign(n,0);pos=0;}
        float read(float delay)const noexcept {
            const auto n=data.size();delay=std::clamp(delay,1.f,float(n-2));auto d=size_t(delay);
            size_t a=pos>=d?pos-d:pos+n-d,b=a==0?n-1:a-1;
            return data[a]+(data[b]-data[a])*(delay-float(d));
        }
        void store(float v) noexcept {data[pos]=v;if(++pos==data.size())pos=0;}
    };
    std::array<Line,4> line;
    std::array<Line,2> diffuser;
    Line predelay;
    std::array<float,4> len{},feedback{},damp{};
    float fs=48000,pre=1,preTarget=1,preCoef=0,dc=0,top=0,dampA=.1f,hpA=.01f,lpA=.1f,ap=.6f;
    int ch=0,mode=0;float oldSize=-1,oldDecay=-1,oldDamp=-1,oldLow=-1,oldHigh=-1;
    static constexpr float p=3.14159265358979323846f;
    float pole(float hz)const {return 1-std::exp(-2*p*std::min(hz,fs*.45f)/fs);}
public:
    void prepare(float rate,int channel){
        fs=rate;ch=channel;mode=0;oldSize=oldDecay=oldDamp=oldLow=oldHigh=-1;pre=preTarget=1;
        dc=top=0;damp.fill(0);preCoef=pole(10);
        for(auto& d:line)d.prepare(size_t(fs*.23f)+8);
        for(auto& d:diffuser)d.prepare(size_t(fs*.04f)+8);
        predelay.prepare(size_t(fs*.17f)+8);
    }
    void configure(int type,float size,float decay,float damping,float lo,float hi,float pd) noexcept {
        preTarget=std::max(1.f,pd*.001f*fs);
        if(type==mode&&size==oldSize&&decay==oldDecay&&damping==oldDamp&&lo==oldLow&&hi==oldHigh)return;
        mode=type;oldSize=size;oldDecay=decay;oldDamp=damping;oldLow=lo;oldHigh=hi;
        static constexpr std::array<float,8> base{{.03f,.016f,.031f,.036f,.020f,.071f,.044f,.093f}};
        static constexpr std::array<float,8> tails{{1,1.4f,2.7f,3.2f,1.5f,4.6f,2.4f,7.8f}};
        const int m=std::clamp(type,0,7);
        const float sz=.65f+size*.011f, t60=.22f+tails[m]*(.14f+.86f*decay*.01f);
        const float start=base[m]*sz;
        constexpr float ratio[]{.83f,1.07f,1.31f,1.61f};
        for(int i=0;i<4;++i){len[i]=std::clamp((start*ratio[i]+ch*.00073f*(i+1))*fs,1.f,float(line[i].data.size()-2));feedback[i]=std::pow(10.f,-3.f*len[i]/(fs*t60));}
        dampA=pole(1000+8500*(1-damping*.01f));hpA=pole(lo);lpA=pole(hi);ap=m==1||m==2?.72f:m==3?.76f:.57f;
    }
    float tick(float x) noexcept{
        pre+=preCoef*(preTarget-pre);float u=predelay.read(pre);predelay.store(x);
        for(int i=0;i<2;++i){float z=diffuser[i].read(fs*(i==0?.0047f:.0129f)*(ch?1.09f:1.f));float y=z-ap*u;diffuser[i].store(u+ap*y);u=y;}
        std::array<float,4> z{};for(int i=0;i<4;++i){float q=line[i].read(len[i]);damp[i]+=dampA*(q-damp[i]);z[i]=damp[i];}
        const float a=(z[0]+z[1]+z[2]+z[3])*.5f,b=(z[0]-z[1]+z[2]-z[3])*.5f,c=(z[0]+z[1]-z[2]-z[3])*.5f,d=(z[0]-z[1]-z[2]+z[3])*.5f;
        const float v[]{a,b,c,d};for(int i=0;i<4;++i)line[i].store(u*(i&1?-.33f:.33f)+feedback[i]*v[i]);
        float out=mode==1||mode==2?(z[0]-z[1]+z[2]-z[3])*.55f:(ch?(z[0]+z[1]-z[2]+z[3]):(z[0]-z[1]+z[2]+z[3]))*.55f;
        dc+=hpA*(out-dc);top+=lpA*((out-dc)-top);return top;
    }
};
}
