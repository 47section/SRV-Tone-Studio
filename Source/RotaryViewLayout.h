#pragma once
#include <algorithm>
#include <cmath>
namespace srvRotaryUi {
struct Point {float x,y;};
struct Bounds {float x,y,w,h;};
struct Ring {float x,y,rx,ry;};
inline constexpr Ring drum(bool dual){return dual?Ring{.45f,.724f,.25f,.053f}:Ring{.489f,.657f,.198f,.061f};}
inline constexpr Ring horn(){return {.45f,.222f,.235f,.088f};}
// Source art: 640x360 canvas, cropped at x176 to 320x360.
// Frame order follows the compiled source: horn forward, drum reverse.
struct Sprite {int columns,frames,w,h,x,y;};
struct Canvas {int w,h;};
inline constexpr Canvas classicCanvas{320,360},geminiCanvas{540,786};
// Gemini source: 360x640, cabinet cropped y=62..586, then scaled 1.5x.
// The stationary photo is separate from these 72-pose rendered assemblies.
inline constexpr Sprite geminiUpper{8,72,354,228,89,65},geminiLower{8,72,324,198,107,432};
inline constexpr Ring geminiHorn(){return {266.f/540.f,179.f/786.f,137.f/540.f,32.f/786.f};}
inline constexpr Ring geminiDrum(){return {269.f/540.f,543.f/786.f,143.f/540.f,25.f/786.f};}
// The camera reverses rotation sign in screen-space. These guides follow
// the phase of the reconstructed assemblies, rather than a GIF timeline.
inline float geminiHornGuide(float phase){return -3.80481777f-phase;}
inline float geminiDrumGuide(float phase){return -.1f+phase;}
inline constexpr Sprite upper{6,24,168,110,60,30},lower{8,32,168,101,60,210};
inline int frameIndex(float phase,int frames) noexcept {
    constexpr double turn=6.28318530717958647692;
    if(!std::isfinite(phase)||frames<=0)return 0;
    double p=std::fmod(double(phase),turn);if(p<0)p+=turn;
    return std::clamp(int(std::floor(p*frames/turn+.5))%frames,0,frames-1);
}
// v0.20.4: true Gemini source pixels in two independently sampled strips.
inline constexpr Canvas geminiPhotoCanvas{360,524};
inline constexpr Sprite geminiPhotoUpper{6,30,238,158,49,44},geminiPhotoLower{6,30,235,158,54,272};
inline constexpr Ring geminiPhotoHorn(){return {180.f/360.f,116.f/524.f,110.f/360.f,24.f/524.f};}
inline constexpr Ring geminiPhotoDrum(){return {179.f/360.f,352.f/524.f,104.f/360.f,18.f/524.f};}
// The original footage is not a complete revolution. Traverse the original
// sequence forward and back, without a last-to-first jump or invented poses.
// Its visual oscillation is illustrative; phase/RPM guides track actual DSP.
inline int geminiSourceFrame(float phase) noexcept {
    constexpr int last=29,period=last*2;
    const int i=frameIndex(phase,period);
    return i<=last?i:period-i;
}
struct PhaseHold {
    float drum=0,horn=0;
    void update(bool active,float d,float h) noexcept {
        if(active){if(std::isfinite(d))drum=d;if(std::isfinite(h))horn=h;}
    }
};
inline Point phasePoint(Ring r,float phase){return {r.x+r.rx*std::cos(phase),r.y+r.ry*std::sin(phase)};}
inline Bounds fit(float w,float h,Canvas canvas=classicCanvas){
    const float ratio=float(canvas.w)/float(canvas.h);
    const float iw=std::max(0.f,std::min(w,h*ratio)),ih=std::max(0.f,std::min(h,iw/ratio));
    return {(w-iw)*.5f,(h-ih)*.5f,iw,ih};
}
// A guide lives in front of the cabinet, not in the rotor itself.
inline Point mic(float azimuth,float height){
    return {.12f+.76f*(std::clamp(azimuth,-180.f,180.f)+180.f)/360.f,
            .83f-.62f*std::clamp(height,0.f,100.f)/100.f};
}
inline Point micValues(Point p){
    return {360.f*std::clamp((p.x-.12f)/.76f,0.f,1.f)-180.f,
            100.f*std::clamp((.83f-p.y)/.62f,0.f,1.f)};
}

// Shared preserves the original coordinates. Separate pickups are constrained
// to their respective rotor regions. Every visual point has an exact inverse.
struct MicPose {int type;float azimuth,height,distance;int slot;};
inline Point micFor(float azimuth,float height,int slot){
    if(slot<0)return mic(azimuth,height);
    const float y=slot==0?.85f:.43f;
    return {mic(azimuth,height).x,y-.27f*std::clamp(height,0.f,100.f)/100.f};
}
inline Point micValuesFor(Point p,int slot){
    if(slot<0)return micValues(p);
    const float y=slot==0?.85f:.43f;
    return {micValues(p).x,100.f*std::clamp((y-p.y)/.27f,0.f,1.f)};
}
}
