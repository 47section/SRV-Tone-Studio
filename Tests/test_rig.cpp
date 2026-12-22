#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
#include <chrono>
#include <string>
using namespace srv;
using Audio=std::array<std::vector<float>,2>;
Audio inputSignal(int n,int sr,bool stereo=true){
    Audio a; for(auto& x:a)x.resize(size_t(n));
    for(int i=0;i<n;++i){float t=float(i)/sr;
        a[0][size_t(i)]=.045f*std::sin(2*pi*110*t)+.022f*std::sin(2*pi*330*t)+.012f*std::sin(2*pi*880*t);
        a[1][size_t(i)]=stereo?a[0][size_t(i)]*.91f:a[0][size_t(i)];
    }return a;
}
Audio run(const RigSettings& p,int rate=48000,int n=8192,int block=137,int channels=2,bool stereo=true){
    RigEngine e;e.prepare(rate);auto a=inputSignal(n,rate,stereo);
    for(int i=0;i<n;i+=block){float* d[]{a[0].data()+i,a[1].data()+i};e.process(d,channels,std::min(block,n-i),p);}
    for(int c=0;c<channels;++c)for(float x:a[size_t(c)])assert(std::isfinite(x)&&std::abs(x)<1.f);
    return a;
}
double rms(const std::vector<float>& v){double s=0;for(float x:v)s+=x*x;return std::sqrt(s/v.size());}
double maxDiff(const std::vector<float>& a,const std::vector<float>& b){double d=0;for(size_t i=0;i<a.size();++i)d=std::max(d,double(std::abs(a[i]-b[i])));return d;}
int main(){
    std::set<std::string> ids;
    for(auto& p:mainSpecs)assert(ids.insert(p.id).second);
    for(size_t i=0;i<frontCount;++i)assert(ids.insert(frontId(i)).second);
    for(int l=0;l<laneCount;++l){
        for(size_t i=0;i<Count;++i)assert(ids.insert(laneId(l,i)).second);
        for(size_t i=0;i<MixCount;++i)assert(ids.insert(mixId(l,i)).second);
    }
    std::cout<<"Unique automatable IDs: "<<ids.size()<<"\n";
    // New legacy path must reproduce the original engine, apart from the
    // additional fixed delay needed for the shared pedalboard.
    for(int rate:{44100,96000}){
        auto a=inputSignal(4096,rate), original=a;
        Engine old;old.prepare(rate);float* o[]{original[0].data(),original[1].data()};
        old.process(o,2,4096,presets()[9].values);
        RigEngine r;r.prepare(rate);float* x[]{a[0].data(),a[1].data()};
        r.process(x,2,4096,programSettings(9));
        for(int c=0;c<2;++c)for(size_t i=16;i<a[c].size();++i)assert(std::abs(a[c][i]-original[c][i-16])<1e-7f);
    }
    std::cout<<"Legacy routing equivalence: passed (16 extra fixed samples)\n";
    auto p=rigDefaults();p.lanes[0]=makeLane(0,0,2,-16,0);p.lanes[0].tone[reverb]=0;
    p.lanes[1]=makeLane(1,1,3,-16,0);p.lanes[1].tone[reverb]=0;
    auto both=run(p);auto one=p;one.lanes[1].mix[enabled]=0;auto a=run(one);
    auto two=p;two.lanes[0].mix[enabled]=0;auto b=run(two);
    for(int c=0;c<2;++c)for(size_t i=0;i<a[c].size();++i)assert(std::abs(both[c][i]-(a[c][i]+b[c][i]))<2.e-6f);
    auto soloed=p;soloed.lanes[1].mix[solo]=1;auto s=run(soloed);
    assert(maxDiff(s[0],b[0])<1.e-7);
    auto muted=p;muted.lanes[1].mix[mute]=1;auto m=run(muted);assert(maxDiff(m[0],a[0])<1.e-7);
    auto inverted=one;inverted.lanes[0].mix[polarity]=1;auto inv=run(inverted);
    for(size_t i=0;i<a[0].size();++i)assert(std::abs(a[0][i]+inv[0][i])<1.e-7);
    auto left=one;left.lanes[0].mix[pan]=-100;auto l=run(left);assert(rms(l[1])<1.e-9&&rms(l[0])>.0001);
    auto silent=p;silent.lanes[0].mix[enabled]=silent.lanes[1].mix[enabled]=0;auto quiet=run(silent);assert(rms(quiet[0])==0);
    auto aligned=one;aligned.lanes[0].mix[alignMs]=1;auto delayed=run(aligned);
    for(size_t i=48;i<a[0].size();++i)assert(std::abs(delayed[0][i]-a[0][i-48])<2e-6);
    std::cout<<"Parallel sum, mute, solo, polarity, pan, alignment, silence: passed\n";
    auto global=one;global.main[frontOn]=1;global.front[pedal]=4;global.front[pedalDrive]=6;
    auto globalOutput=run(global);assert(maxDiff(globalOutput[0],a[0])>.001);
    std::cout<<"Shared pedalboard changes pre-split signal: passed\n";
    // Motor rates, stop/fast transition, directional stereo, complementary crossover.
    RotaryCabinet r;r.prepare(48000);
    RotarySettings cfg;cfg.route=RotaryRoute::Crossover;cfg.speed=MotorMode::Slow;cfg.amount=0;r.configure(cfg);
    for(int i=0;i<4800;++i){r.advance();float x=std::sin(2*pi*700*i/48000);auto q=r.tick(x,0);assert(std::abs(q.stationary-x)<2e-6&&q.rotor==0);}
    assert(std::abs(r.rotorHz()-40.f/60)<1.e-4);
    cfg.speed=MotorMode::Fast;cfg.amount=1;cfg.rampUp=.5f;r.configure(cfg);
    float prev=r.rotorHz();
    double difference=0;
    for(int i=0;i<96000;++i){r.advance();float hz=r.rotorHz();assert(hz>=prev&&hz<=340.f/60+.0001f);prev=hz;float x=.2f*std::sin(2*pi*700*i/48000);auto q=r.tick(x,0),q2=r.tick(x,1);difference+=std::abs(q.rotor-q2.rotor);}
    assert(std::abs(r.rotorHz()-340.f/60)<.006f&&difference>1);
    cfg.speed=MotorMode::Stop;cfg.rampDown=.5f;r.configure(cfg);
    for(int i=0;i<96000;++i)r.advance();
    assert(r.rotorHz()<.001);
    std::cout<<"Rotary crossover conservation, directional stereo, 40/340 RPM, motor ramps: passed\n";
    int sweeps=0;double peak=0;
    for(int rate:{44100,48000,88200,96000,192000})for(int c:{1,2})for(auto& rig:rigs()){
        auto x=run(rig.settings,rate,4096,113,c);assert(rms(x[0])>.00001);
        for(float v:x[0])peak=std::max(peak,double(std::abs(v)));
        ++sweeps;
    }
    auto four=rigDefaults();for(int i=0;i<laneCount;++i)four.lanes[i]=makeLane(i,i,4,-12,float(i*20-50),2);
    for(int i=0;i<laneCount;++i){four.lanes[i].tone[rotary]=70;four.lanes[i].mix[rotaryRoute]=i%4;four.lanes[i].mix[motorMode]=i%4;}
    auto fourOut=run(four,96000,8192,8192);assert(rms(fourOut[0])>.0001);
    auto z1=run(rigs()[2].settings,48000,8192,17),z2=run(rigs()[2].settings,48000,8192,1024);
    assert(maxDiff(z1[0],z2[0])<1.e-6);
    std::cout<<"Rig sweep: "<<sweeps<<" cases; peak "<<peak<<"; four active lanes and variable host blocks passed\n";
    RigEngine stress;stress.prepare(96000);
    auto stressP=four;std::array<float,1024> sl{},sr{};float* sp[]{sl.data(),sr.data()};
    for(int j=0;j<24;++j){
        for(int l=0;l<laneCount;++l){
            auto& lane=stressP.lanes[l];
            for(size_t i=0;i<Count;++i)lane.tone[i]=(j%2)?specs[i].max:specs[i].min;
            for(size_t i=0;i<MixCount;++i)lane.mix[i]=(j%2)?mixSpecs[i].max:mixSpecs[i].min;
            lane.mix[enabled]=1;lane.mix[mute]=0;lane.mix[solo]=0;lane.mix[rotaryRoute]=float((j+l)%4);
        }
        stressP.main[frontOn]=float(j%2);stressP.main[mainLevel]=6;
        std::fill(sl.begin(),sl.end(),.8f);std::fill(sr.begin(),sr.end(),-.9f);
        sl[12]=std::numeric_limits<float>::quiet_NaN();sr[17]=std::numeric_limits<float>::infinity();
        stress.process(sp,2,1024,stressP);
        for(float x:sl)assert(std::isfinite(x)&&std::abs(x)<1.f);
        for(float x:sr)assert(std::isfinite(x)&&std::abs(x)<1.f);
    }
    std::cout<<"Four-lane extreme automation and malformed input: passed\n";
    std::cout<<"All multi-amp DSP checks passed.\n";
}
