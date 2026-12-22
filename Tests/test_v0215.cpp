#include "../DSP/RigEngine.h"
#include "../DSP/MidiWah.h"
#include <cassert>
#include <iostream>
using namespace srv;
int main(){
    int count=0;
    for(int rate:{44100,48000,96000,192000})for(int model=0;model<3;++model)for(double fuzz:{.2,.5,1.}){
        // Pedal board processing uses oversampled circuit ticks; verify at 4x.
        const int fs=rate*4;
        vintagepedal::SiliconFace silicon;vintagepedal::Germanium germanium;silicon.prepare(fs);germanium.prepare(fs);
        double energy=0,tail=0,quiet=0;
        for(int i=0;i<fs*2;++i){
            const float x=i<fs/4||i>=fs?0.f:.03f*std::sin(2*pi*220*i/fs);
            const float y=model==0?silicon.tick(x,fuzz):germanium.tick(x,fuzz,model);
            assert(std::isfinite(y)&&std::abs(y)<2.f);
            if(i<fs/4)quiet=std::max(quiet,double(std::abs(y)));
            if(i>=fs/2&&i<fs)energy+=double(y)*y;
            if(i>=fs*3/2)tail=std::max(tail,double(std::abs(y)));
        }
        const double rms=std::sqrt(energy/(fs/2));
        assert(rms>.005&&quiet<1e-4&&tail<1e-4);
        ++count;
    }
    // Real board path (including duplicate pedal), quiet-note continuity.
    for(int rate:{44100,48000,96000,192000})for(int model=0;model<3;++model)for(bool duplicate:{false,true}){
        PedalBoard pedal;pedal.prepare(rate*4);
        auto v=boardDefaults();v[modularBoard]=1;v[boardLayout]=0;v[geOn]=v[siOn]=0;
        if(duplicate){v[duplicateMask]=1<<(model==0?5:4);v[copy_siOn]=model==0;v[copy_geOn]=model!=0;v[copy_siCircuit]=1;v[copy_fuzzCircuit]=model;v[copy_siFuzz]=5;v[copy_geFuzz]=5;v[copy_siLevel]=v[copy_geLevel]=0;}
        else {v[siOn]=model==0;v[geOn]=model!=0;v[siCircuit]=1;v[fuzzCircuit]=model;v[siFuzz]=v[geFuzz]=5;v[siLevel]=v[geLevel]=0;}
        pedal.configure(v);
        double ee=0;const int fs=rate*4;
        for(int j=0;j<fs/4;++j){float x=.003f*std::sin(2*pi*220*j/fs);float y=pedal.tick(x);assert(std::isfinite(y));if(j>=fs/8)ee+=double(y)*y;}
        assert(std::sqrt(ee/(fs/8))>.0032); // audible gain even at quiet input
    }
    // A and B see the same split, but distinct amplifier models generate distinct outputs.
    auto rig=rigDefaults();rig.lanes[0]=makeLane(0,0,2,-16,0);rig.lanes[1]=makeLane(1,1,3,-16,0);
    RigEngine e;e.prepare(48000);
    std::array<float,4096> a{},b{};float* ptr[]{a.data(),b.data()};
    auto fill=[&]{for(size_t i=0;i<a.size();++i){a[i]=.07f*std::sin(2*pi*220*i/48000);b[i]=a[i];}};
    fill();e.process(ptr,2,int(a.size()),rig);
    assert(e.activeMask()==3&&e.laneInputPeaks()[0]==e.laneInputPeaks()[1]&&e.laneInputPeaks()[0]>.06f);
    assert(e.lanePreFaderPeaks()[0]!=e.lanePreFaderPeaks()[1]);
    // Fixed trim affects stems by a constant gain and leaves pre-trim energy unchanged.
    auto two=rig;two.lanes[1].mix[enabled]=0;two.lanes[0].cabExtra[laneRoute]=1;
    auto render=[&](float db){RigEngine x;x.prepare(48000);two.lanes[0].circuit[chainLevelTrim]=db;
        std::array<float,4096> left{},right{};StemOutputs stem{};stem[0]={left.data(),right.data()};
        fill();x.process(ptr,2,int(a.size()),two,nullptr,&stem);
        return std::make_pair(left,x.laneEnergy()[0]);};
    auto zero=render(0),boosted=render(6.0205999f);assert(zero.second==boosted.second);
    for(size_t i=0;i<zero.first.size();++i)assert(std::abs(boosted.first[i]-2.f*zero.first[i])<2e-6f);
    std::array<float,laneCount> trim{};std::array<double,laneCount> energy{100,25,0,0};std::array<uint64_t,laneCount> ns{10000,10000,0,0};
    assert(matchedTrims(energy,ns,3,trim));assert(std::abs(trim[0])<1e-4&&std::abs(trim[1]-6.0206f)<.001);
    assert(!matchedTrims(energy,ns,1,trim));assert(!matchedTrims(energy,ns,7,trim));
    LevelCapture capture;capture.begin(3);assert(capture.add(1,energy,ns,1024,48000,.05f,trim)==-1);capture.begin(3);
    assert(capture.add(3,energy,ns,96000,48000,.05f,trim)==1);
    capture.begin(3);assert(capture.add(3,energy,ns,480001,48000,0,trim)==-1);
    // Two independent bounded returns, no external monitor loop.
    for(int fs:{44100,48000,96000,192000})for(int mode=0;mode<3;++mode){
        FeedbackReturn f;f.prepare(fs);f.configure(mode!=1?100:0,440,mode!=0?100:0,50);
        std::array<float,128> x{},y{};float* p[]{x.data(),y.data()};double difference=0,tail=0;
        for(int i=0;i<fs*4/128;++i){
            for(int j=0;j<128;++j)x[j]=y[j]=i<fs/128?.04f*std::sin(2*pi*440*(i*128+j)/fs):0;
            auto orig=x;f.add(p,2,128);
            for(int j=0;j<128;++j){assert(std::isfinite(x[j])&&std::abs(x[j])<=.27f);difference+=std::abs(x[j]-orig[j]);if(i>fs*3/128)tail=std::max(tail,double(std::abs(x[j])));x[j]=y[j]=std::tanh(30*x[j]);}
            f.store(p,2,128);
        }
        assert(difference>1&&tail<1e-4);
    }
    MidiWah midi;midi.configure(2,11,50);assert(!midi.receive(1,11,127)&&!midi.receive(2,4,127)&&midi.effective()==50);
    assert(midi.receive(2,11,127)&&midi.effective()==100);midi.configure(2,11,75);assert(midi.effective()==75);midi.configure(0,11,75);assert(midi.receive(16,11,0)&&midi.effective()==0);midi.configure(0,-1,50);assert(!midi.receive(1,11,127)&&midi.effective()==50);
    assert(chainLevelTrim==48&&CircuitCount==53&&programCount()==157);
    std::cout<<count<<" fuzz circuit cases, 24 quiet primary/duplicate pedal board cases; fixed stem gain, split equality, fixed match, no-input rejection, 12 feedback cases, MIDI channel/CC filtering passed.\n";
}
