#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../Source/RotaryViewLayout.h"
#include "../DSP/Rotary.h"
#include <cassert>
#include <iostream>
#include <limits>
using namespace srvRotaryUi;
constexpr float turn=6.28318530717958647692f;
int main(){
    // A complete visual loop uses only original source frames and traverses
    // adjacent poses in both directions. Frame 29 never jumps to frame 0.
    bool visited[30]{};
    for(int i=0;i<58;++i){
        const auto phase=turn*i/58;
        const int f=geminiSourceFrame(phase),next=geminiSourceFrame(turn*(i+1)/58);
        assert(f==(i<=29?i:58-i)&&f>=0&&f<30);
        assert(std::abs(f-next)==1);
        assert(geminiSourceFrame(phase+turn*2)==f);
        visited[f]=true;
    }
    for(auto v:visited)assert(v);
    assert(geminiSourceFrame(0)==0&&geminiSourceFrame(turn)==0&&geminiSourceFrame(-turn)==0);
    assert(geminiSourceFrame(std::numeric_limits<float>::quiet_NaN())==0);
    for(auto s:{geminiPhotoUpper,geminiPhotoLower}){
        assert(s.frames==30&&s.columns==6&&s.x>=0&&s.y>=0&&s.x+s.w<=geminiPhotoCanvas.w&&s.y+s.h<=geminiPhotoCanvas.h);
        assert(s.frames%s.columns==0);
        for(int i=0;i<30;++i)assert((i%s.columns+1)*s.w<=s.columns*s.w&&(i/s.columns+1)*s.h<=s.frames/s.columns*s.h);
    }
    assert(geminiPhotoUpper.y+geminiPhotoUpper.h<geminiPhotoLower.y);
    for(int w=270;w<=600;w+=5)for(int h=260;h<=650;h+=5){
        auto b=fit(float(w),float(h),geminiPhotoCanvas);
        assert(b.x>=0&&b.y>=0&&b.x+b.w<=w+.001f&&b.y+b.h<=h+.001f);
        assert(std::abs(b.w/b.h-float(geminiPhotoCanvas.w)/geminiPhotoCanvas.h)<.00001f);
        for(float a:{-180.f,-90.f,0.f,90.f,180.f})for(float height:{0.f,50.f,100.f}){
            auto p=mic(a,height);
            auto v=micValues({(b.x+p.x*b.w-b.x)/b.w,(b.y+p.y*b.h-b.y)/b.h});
            assert(std::abs(a-v.x)<.001f&&std::abs(height-v.y)<.001f);
        }
    }
    for(float fs:{44100.f,48000.f,96000.f,192000.f}){
        srv::RotaryCabinet m;m.prepare(fs);srv::RotarySettings s;
        s.model=2;s.route=srv::RotaryRoute::Parallel;s.speed=srv::MotorMode::Slow;m.configure(s);
        PhaseHold phase;int diff=0,movesD=0,movesH=0,prevD=0,prevH=0;
        for(int f=0;f<240;++f){
            if(f==90){s.speed=srv::MotorMode::Fast;m.configure(s);}
            if(f==180){s.speed=srv::MotorMode::Stop;m.configure(s);}
            for(int n=0;n<int(fs/60);++n)m.advance();
            phase.update(true,m.rotorAngle(),m.hornAngle());
            int d=geminiSourceFrame(phase.drum),h=geminiSourceFrame(phase.horn);
            diff+=d!=h;movesD+=d!=prevD;movesH+=h!=prevH;prevD=d;prevH=h;
        }
        assert(diff>100&&movesD>70&&movesH>70);
        auto hold=phase;
        for(int n=0;n<int(fs);++n)m.advance();
        phase.update(false,m.rotorAngle(),m.hornAngle());
        assert(phase.drum==hold.drum&&phase.horn==hold.horn);
        phase.update(true,m.rotorAngle(),m.hornAngle());
        assert(phase.drum==m.rotorAngle()&&phase.horn==m.hornAngle());
        for(int n=0;n<int(fs*4);++n)m.advance();
        assert(m.rotorHz()<.01f&&m.hornHz()<.01f);
    }
    std::cout<<"v0.20.4: all 60 source tiles, contiguous loop and wrap, independent phase selection, four sample rates, bypass and MIC geometry passed.\n";
}
