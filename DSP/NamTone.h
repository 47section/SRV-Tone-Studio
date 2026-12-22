#pragma once
#include "Parameters.h"
#include <string>
namespace srv {
// Capture output EQ: this does not attempt to modify the learned amplifier.
enum NamToneParam : size_t { namVolume,namBass,namMiddle,namTreble,NamToneCount };
inline constexpr std::array<Spec,NamToneCount> namToneSpecs{{
    {"volume","Volume",Group::Amp,-24,12,.1f,0,"dB",nullptr},
    {"bass","Bass",Group::Amp,-12,12,.1f,0,"dB",nullptr},
    {"middle","Middle",Group::Amp,-12,12,.1f,0,"dB",nullptr},
    {"treble","Treble",Group::Amp,-12,12,.1f,0,"dB",nullptr}
}};
using NamToneValues=std::array<float,NamToneCount>;
inline std::string namToneId(int lane,size_t i){return std::string("namTone")+char('A'+lane)+"_"+namToneSpecs[i].id;}
class NamToneChannel {
    // RBJ shelf/peak/shelf, transposed direct form II. Interpolate normalized
    // coefficients and gain over 12 ms; the stable biquad denominator region
    // is convex. No allocations or pow/trig in the sample loop.
    struct Filter {
        std::array<double,5> c{{1,0,0,0,0}},target{{1,0,0,0,0}};
        double z1=0,z2=0;
        void move(int remaining) noexcept {for(size_t i=0;i<c.size();++i)c[i]+=(target[i]-c[i])/remaining;}
        double tick(double x) noexcept {
            if(c[0]==1&&c[1]==0&&c[2]==0&&c[3]==0&&c[4]==0){z1=z2=0;return x;}
            double y=c[0]*x+z1;z1=c[1]*x-c[3]*y+z2;z2=c[2]*x-c[4]*y;
            if(!std::isfinite(y)||!std::isfinite(z1)||!std::isfinite(z2)){z1=z2=0;return 0;}
            if(std::abs(z1)<1e-24)z1=0;if(std::abs(z2)<1e-24)z2=0;
            return y;
        }
    };
    std::array<Filter,3> eq{};
    NamToneValues previous{};
    double fs=48000,volume=1,volumeTarget=1;
    int remaining=0;
    bool initialized=false,flat=true;
    static std::array<double,5> coefficients(double fs,double hz,double db,int kind) noexcept {
        if(db==0)return {{1,0,0,0,0}};
        constexpr double pi=3.14159265358979323846;
        const double a=std::pow(10.,db/40.),w=2*pi*std::min(hz,fs*.42)/fs,c=std::cos(w),s=std::sin(w);
        double b0,b1,b2,a0,a1,a2;
        if(kind==1){
            const double alpha=s/(2*.8);
            b0=1+alpha*a;b1=-2*c;b2=1-alpha*a;a0=1+alpha/a;a1=-2*c;a2=1-alpha/a;
        }else{
            const double t=std::sqrt(2*a)*s,ap=a+1,am=a-1;
            if(kind==0){
                b0=a*(ap-am*c+t);b1=2*a*(am-ap*c);b2=a*(ap-am*c-t);
                a0=ap+am*c+t;a1=-2*(am+ap*c);a2=ap+am*c-t;
            }else{
                b0=a*(ap+am*c+t);b1=-2*a*(am+ap*c);b2=a*(ap+am*c-t);
                a0=ap-am*c+t;a1=2*(am-ap*c);a2=ap-am*c-t;
            }
        }
        return {{b0/a0,b1/a0,b2/a0,a1/a0,a2/a0}};
    }
public:
    void prepare(double rate) noexcept {
        *this=NamToneChannel{};fs=std::isfinite(rate)?std::clamp(rate,8000.,192000.):48000.;
    }
    void configure(const NamToneValues& values) noexcept {
        NamToneValues v{};
        for(size_t i=0;i<v.size();++i)v[i]=std::isfinite(values[i])?std::clamp(values[i],namToneSpecs[i].min,namToneSpecs[i].max):0.f;
        if(initialized&&v==previous)return;
        previous=v;flat=v==NamToneValues{};
        volumeTarget=std::pow(10.,v[namVolume]/20.);
        eq[0].target=coefficients(fs,180,v[namBass],0);
        eq[1].target=coefficients(fs,750,v[namMiddle],1);
        eq[2].target=coefficients(fs,2800,v[namTreble],2);
        if(!initialized){for(auto& f:eq)f.c=f.target;volume=volumeTarget;initialized=true;remaining=0;}
        else remaining=std::max(1,int(fs*.012));
    }
    float tick(float x) noexcept {
        if(remaining){for(auto& f:eq)f.move(remaining);volume+=(volumeTarget-volume)/remaining;
            if(--remaining==0){volume=volumeTarget;for(auto& f:eq)f.c=f.target;}}
        // Exact neutral bypass, including when loading an older session.
        if(flat&&remaining==0){for(auto& f:eq)f.z1=f.z2=0;return x;}
        double y=x;for(auto& f:eq)y=f.tick(y);y*=volume;
        return std::isfinite(y)?float(std::clamp(y,-128.,128.)):0.f;
    }
};
}
