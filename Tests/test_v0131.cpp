#include "../DSP/RigEngine.h"
#include "../Source/EditorLayout.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <memory>
using namespace srv;
struct Render {std::array<std::vector<float>,2> main;std::array<std::vector<float>,2> stem;};
static Render render(RigSettings cfg,int rate,int channels=2,int block=127){
    auto engine=std::make_unique<RigEngine>();engine->prepare(rate);
    Render r;const int n=rate/9;
    for(auto& v:r.main)v.resize(n);for(auto& v:r.stem)v.resize(n);
    for(int i=0;i<n;++i){
        r.main[0][i]=.026f*std::sin(i*110.f*2*pi/rate)+.013f*std::sin(i*330.f*2*pi/rate);
        r.main[1][i]=.022f*std::sin(i*220.f*2*pi/rate);
    }
    for(int i=0;i<n;i+=block){
        float* io[]{r.main[0].data()+i,r.main[1].data()+i};StemOutputs stem{};
        stem[0]={r.stem[0].data()+i,r.stem[1].data()+i};
        engine->process(io,channels,std::min(block,n-i),cfg,nullptr,&stem);
    }
    return r;
}
static void scaled(const std::vector<float>& a,const std::vector<float>& b,float g){
    double energy=0,maxError=0;
    for(size_t i=0;i<a.size();++i){
        assert(std::isfinite(a[i])&&std::isfinite(b[i]));
        energy+=std::abs(a[i]);maxError=std::max(maxError,std::abs(double(b[i])-a[i]*g));
    }
    assert(energy>1e-4&&maxError<3e-6);
}
static bool overlap(srvUi::Rect a,srvUi::Rect b){
    return a.x<b.right()&&b.x<a.right()&&a.y<b.bottom()&&b.y<a.bottom();
}
int main(){
    // Distinct installation and power state, including older position-based
    // boards and reorder with a standby device.
    auto b=boardDefaults();b[modularBoard]=1;b[ts808On]=b[wahOn]=1;
    const auto original=fullPedalOrder(b);materializeBoard(b);
    const int installed=displayedPedalMask(b);assert(installed==activePedalMask(b));
    b[wahOn]=0;assert(displayedPedalMask(b)==installed&&activePedalMask(b)!=installed);
    auto next=moveOrderItem(original,2,7);setFullPedalOrder(b,next);
    assert(fullPedalOrder(b)==next&&displayedPedalMask(b)==installed);
    b[wahOn]=1;assert(activePedalMask(b)==installed);
    b[boardMask]=float(installed&~(1<<2));b[wahOn]=0;assert(!(displayedPedalMask(b)&(1<<2)));
    auto before=boardDefaults();before[modularBoard]=1;before[ts808On]=1;
    before[ts808On]=0;materializeBoard(before,6);assert(displayedPedalMask(before)==(1<<6));
    auto f=fxDefaults();f[fxMask]=5;f[reverbOn]=0;
    assert(fxInstalled(f,2)&&!fxInstalled(f,1));f[fxSequence]=5;assert(effectOrder(f)==effectOrders[5]&&fxInstalled(f,2));
    f[reverbOn]=1;assert(fxInstalled(f,2));f[fxMask]=1;assert(!fxInstalled(f,2));
    auto r=rigDefaults();r.front[pedal]=2;r.frontBoard[modularBoard]=0;
    assert(legacyGlobalDisplayedMask(r)&4);r.studio.legacyGlobalPower[2]=0;
    assert(legacyGlobalDisplayedMask(r)&4&&legacyGlobalTone(r)[pedal]==0);
    r.studio.legacyGlobalPower[2]=1;assert(legacyGlobalTone(r)[pedal]==2);
    r.main[legacyRackMask]=0;assert(legacyGlobalDisplayedMask(r)==0&&legacyGlobalTone(r)[pedal]==0);
    for(int i=0;i<programCount();++i){
        auto s=consoleProgramSettings(i);
        for(auto& l:s.lanes){
            assert(int(l.fx[fxMask])==activeEffectMask(l.fx,l.tone));
            if(l.board[modularBoard]>.5f)assert(customBoard(l.board));
        }
    }
    for(int sampleRate:{44100,48000,96000,192000})for(int mode:{0,1}){
        auto cfg=rigDefaults();cfg.main[rigMode]=float(mode);cfg.main[mainLevel]=-18;
        cfg.lanes[0]=makeLane(0,0,2,-30,0);cfg.lanes[0].tone[reverb]=0;
        cfg.lanes[0].tone[delay]=cfg.lanes[0].tone[tremolo]=cfg.lanes[0].tone[rotary]=0;
        cfg.lanes[0].tone[output]=-12;cfg.lanes[0].cabExtra[laneRoute]=1;
        const auto base=render(cfg,sampleRate);
        cfg.main[mainLeft]=-6;cfg.main[mainRight]=-12;auto sides=render(cfg,sampleRate);
        scaled(base.main[0],sides.main[0],gain(-6));scaled(base.main[1],sides.main[1],gain(-12));
        auto p=mode?mainLevel:legacyMainLevel;cfg.main[p]-=6;
        auto both=render(cfg,sampleRate);
        scaled(sides.main[0],both.main[0],gain(-6));scaled(sides.main[1],both.main[1],gain(-6));
        assert(base.stem==sides.stem&&base.stem==both.stem);
        auto mono=render(cfg,sampleRate,1);cfg.main[mainRight]=12;auto rightChanged=render(cfg,sampleRate,1);
        assert(mono.main[0]==rightChanged.main[0]&&mono.stem==rightChanged.stem);
        cfg.lanes[0].cabExtra[laneRoute]=2;auto stemOnly=render(cfg,sampleRate);
        for(auto& c:stemOnly.main)for(float s:c)assert(s==0);
        assert(stemOnly.stem==base.stem);
    }
    // Geometry at every supported editor size, both legacy and multi modes.
    int layouts=0;
    for(int w=1200;w<=1600;w+=10)for(int h=950;h<=1200;h+=10)for(bool opts:{false,true}){
        const int actual=std::min(h-368-20-34-8,525);
        const auto g=srvUi::mainStrip(318,actual,opts);srvUi::Rect strip{0,0,318,actual};
        std::vector<srvUi::Rect> boxes;
        for(auto r:g.labels)boxes.push_back(r);for(auto r:g.faders)boxes.push_back(r);for(auto r:g.meters)boxes.push_back(r);
        if(opts)for(auto r:g.options)boxes.push_back(r);
        for(size_t i=0;i<boxes.size();++i){
            assert(strip.contains(boxes[i])&&boxes[i].w>0&&boxes[i].h>0);
            for(size_t j=0;j<i;++j)assert(!overlap(boxes[i],boxes[j]));
        }
        ++layouts;
    }
    std::cout<<"Stereo trims/master, unchanged stems, mono, standby installation and "<<layouts<<" mixer layouts passed at 44.1/48/96/192 kHz.\n";
}
