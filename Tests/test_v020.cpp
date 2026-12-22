#include "../Source/RotaryViewLayout.h"
#include "../Source/PedalPhotoLayout.h"
#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
using namespace srvRotaryUi;
int main(){
    for(float w:{230.f,320.f,400.f,530.f})for(float h:{300.f,430.f,600.f}){
        auto b=fit(w,h);assert(b.x>=0&&b.y>=0&&b.x+b.w<=w+.01f&&b.y+b.h<=h+.01f);
        assert(std::abs(b.w/b.h-320.f/360.f)<1.e-5f);
    }
    for(float a:{-180.f,-90.f,0.f,90.f,180.f})for(float h:{0.f,25.f,50.f,75.f,100.f}){
        auto p=mic(a,h);auto v=micValues(p);assert(std::abs(v.x-a)<.001f&&std::abs(v.y-h)<.001f);
    }
    for(auto e:{drum(false),drum(true),horn()})for(int i=0;i<360;++i){
        auto p=phasePoint(e,float(i)*srv::pi/180);assert(p.x>0&&p.x<1&&p.y>0&&p.y<1);
    }
    for(int n=1;n<=12;++n){auto b=srvPedal::board(1132,490,n);
        for(int i=0;i<n;i+=b.columns){int last=std::min(n,i+b.columns)-1;
            auto a=srvPedal::slot(b,i),z=srvPedal::slot(b,last);assert(std::abs(a.x+z.right()-1132)<=1);}
    }
    for(float sr:{44100.f,48000.f,96000.f,192000.f}){
        srv::RotaryCabinet r;r.prepare(sr);srv::RotarySettings s;
        s.model=2;s.speed=srv::MotorMode::Slow;s.route=srv::RotaryRoute::Parallel;r.configure(s);
        for(int i=0;i<int(sr*.19f);++i)r.advance();
        assert(r.hornHz()>r.rotorHz()&&r.hornAngle()>r.rotorAngle());
        s.speed=srv::MotorMode::Fast;r.configure(s);
        for(int i=0;i<int(sr*.24f);++i)r.advance();
        assert(r.hornHz()>r.rotorHz()&&r.rotorHz()>40.f/60);
        s.speed=srv::MotorMode::Stop;r.configure(s);
        const auto before=r.rotorHz();for(int i=0;i<int(sr*2.f);++i)r.advance();
        assert(r.rotorHz()<before*.07f&&std::isfinite(r.hornAngle()));
    }
    srv::RigEngine r;r.prepare(48000);auto s=srv::consoleProgramSettings(49);
    s.main[srv::rigMode]=1;
    for(auto& lane:s.lanes)lane.mix[srv::enabled]=0;
    auto& l=s.lanes[0];l.mix[srv::enabled]=1;l.mix[srv::mute]=0;l.mix[srv::solo]=0;
    l.mix[srv::rotaryRoute]=1;l.mix[srv::motorMode]=2;l.circuit[srv::rotaryCircuit]=2;
    float a[512]{},b[512]{};float* io[]{a,b};r.process(io,2,512,s);
    assert(r.hornMotorRates()[0]>r.motorRates()[0]&&r.hornMotorAngles()[0]!=r.motorAngles()[0]);
    for(int i=1;i<4;++i)assert(r.motorRates()[i]==0&&r.hornMotorRates()[i]==0);
    s.main[srv::rigMode]=0;r.process(io,2,512,s);
    assert(r.motorRates()[0]==0&&r.hornMotorRates()[0]==0);
    std::cout<<"Centered rows, rotary guide mapping and independent motor telemetry passed at four sample rates.\n";
}
