#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../Source/RotaryViewLayout.h"
#include "../DSP/Rotary.h"
#include <cassert>
#include <iostream>
#include <limits>
using namespace srvRotaryUi;
constexpr float tau=6.28318530717958647692f;
int main(){
    // All 72 slots represent five-degree steps, excluding duplicate end pose.
    for(auto s:{geminiUpper,geminiLower}){
        assert(s.frames==72&&s.columns==8&&s.frames%s.columns==0);
        assert(s.x>=0&&s.y>=0&&s.x+s.w<=geminiCanvas.w&&s.y+s.h<=geminiCanvas.h);
        for(int i=0;i<72;++i){
            assert(frameIndex(tau*i/72,72)==i);
            assert(frameIndex(-tau*i/72,72)==(72-i)%72);
            assert(frameIndex(tau*i/72+tau*2,72)==i);
            const int sx=(i%s.columns)*s.w,sy=(i/s.columns)*s.h;
            assert(sx+s.w<=s.columns*s.w&&sy+s.h<=s.frames/s.columns*s.h);
        }
        assert(frameIndex(tau*.9999f,72)==0&&frameIndex(0,72)==0&&frameIndex(tau*(-.001f),72)==0);
        assert(frameIndex(std::numeric_limits<float>::infinity(),72)==0);
    }
    assert(geminiUpper.y+geminiUpper.h<geminiLower.y); // no sprite overlap
    // Portrait and existing single/fallback ratios; MIC input uses exact drawn bounds.
    for(int w=270;w<=600;w+=5)for(int h=260;h<=650;h+=5)for(auto c:{classicCanvas,geminiCanvas}){
        auto b=fit(float(w),float(h),c);
        assert(b.x>=0&&b.y>=0&&b.x+b.w<=w+.001f&&b.y+b.h<=h+.001f);
        assert(std::abs(b.w/b.h-float(c.w)/c.h)<.00001f);
        for(float a:{-180.f,-90.f,0.f,90.f,180.f})for(float m:{0.f,50.f,100.f}){
            auto p=mic(a,m);
            const float x=b.x+p.x*b.w,y=b.y+p.y*b.h;
            auto v=micValues({(x-b.x)/b.w,(y-b.y)/b.h});
            assert(std::abs(v.x-a)<.001f&&std::abs(v.y-m)<.001f);
        }
    }
    for(int i=0;i<72;++i){
        auto h=phasePoint(geminiHorn(),geminiHornGuide(tau*i/72)),d=phasePoint(geminiDrum(),geminiDrumGuide(tau*i/72));
        assert(h.x>=0&&h.x<=1&&h.y>=0&&h.y<=1&&d.x>=0&&d.x<=1&&d.y>=0&&d.y<=1);
    }
    // Render indices follow independent DSP angles at a UI rate, not GIF elapsed time.
    for(float fs:{44100.f,48000.f,96000.f,192000.f}){
        srv::RotaryCabinet motor;motor.prepare(fs);srv::RotarySettings s;
        s.model=2;s.route=srv::RotaryRoute::Parallel;s.speed=srv::MotorMode::Slow;
        motor.configure(s);PhaseHold pose;
        bool differed=false;int beforeD=0,beforeH=0,hMoves=0,dMoves=0;
        for(int f=0;f<180;++f){
            if(f==60){s.speed=srv::MotorMode::Fast;motor.configure(s);}
            if(f==120){s.speed=srv::MotorMode::Stop;motor.configure(s);}
            for(int n=0;n<int(fs/60);++n)motor.advance();
            pose.update(true,motor.rotorAngle(),motor.hornAngle());
            int d=frameIndex(pose.drum,72),h=frameIndex(pose.horn,72);
            differed|=d!=h;dMoves+=d!=beforeD;hMoves+=h!=beforeH;beforeD=d;beforeH=h;
        }
        assert(differed&&hMoves>45&&dMoves>35);
        const auto saved=pose;
        for(int n=0;n<int(fs*.2);++n)motor.advance();
        pose.update(false,motor.rotorAngle(),motor.hornAngle());
        assert(frameIndex(pose.drum,72)==frameIndex(saved.drum,72)&&frameIndex(pose.horn,72)==frameIndex(saved.horn,72));
        pose.update(true,motor.rotorAngle(),motor.hornAngle());
        assert(pose.drum==motor.rotorAngle()&&pose.horn==motor.hornAngle());
        const auto rate=motor.rotorHz();for(int n=0;n<int(fs*4);++n)motor.advance();
        assert(motor.rotorHz()<rate*.01f&&motor.hornHz()<.01f);
    }
    std::cout<<"v0.20.3: 144 phase slots, wrap, disjoint atlas geometry, portrait and fallback hit tests, independent DSP motion and bypass hold passed.\n";
}
