#include "../DSP/RigEngine.h"
#include "../Source/PresetBrowserLayout.h"
#include "../Source/LanePanelLayout.h"
#include <set>
#include <string>
#include <iostream>
#include <cassert>
using namespace srv;
struct Stats{double rms,peak;};
static Stats render(const RigSettings& r,int variant,float scale=1,float fs=48000){
    RigEngine e;e.prepare(fs);
    int n=variant==0?int(fs*4096/48000):int(fs*.5f);
    std::vector<float>x(n),y(n);
    for(int k=0;k<n;++k){
        float t=float(k)/fs;
        float v=variant==0?.13f*std::sin(2*pi*110*t)+.03f*std::sin(2*pi*870*t):
            (.1f*std::sin(2*pi*147*t)+.05f*std::sin(2*pi*220*t)+.035f*std::sin(2*pi*660*t)+.018f*std::sin(2*pi*1320*t))*std::exp(-3.0f*std::fmod(t,.125f));
        x[k]=v*scale;y[k]=x[k]*.8f;
    }
    float* p[]{x.data(),y.data()};e.process(p,2,n,r);
    double sum=0,peak=0;for(auto* a:p)for(int k=0;k<n;++k){
        assert(std::isfinite(a[k])&&std::abs(a[k])<1.001f);
        sum+=a[k]*a[k];peak=std::max(peak,double(std::abs(a[k])));
    }
    return {std::sqrt(sum/(2*n)),peak};
}
static double db(double x){return 20*std::log10(std::max(x,1e-12));}
int main(){
    assert(previousFactoryCount()==112&&v0212ProgramCount()==132);
    std::set<int> ids,stable,primary;int artists[2]{},archives[2]{},experiments=0;
    for(int i=0;i<v0212ProgramCount();++i){
        assert(ids.insert(srvBrowser::factoryMenuId(i)).second);
        assert(stable.insert(stableProgramId(i)).second);
        assert(migrateProgramId(stableProgramId(i))==i);
        const auto artist=srvBrowser::factoryArtist(i);
        const int j=primaryProgram(i);assert(j>=0&&j<programCount());
        assert(primaryProgram(j)==j&&srvBrowser::factoryArtist(j)==artist);
        primary.insert(j);
        if(archivedProgram(i))++archives[artist];else {++artists[artist];assert(consoleProgramSettings(i).main[rigMode]==1);}
        if(experimentalProgram(i)&&!archivedProgram(i))++experiments;
        assert(std::string(programName(i)).size()>0&&std::string(programPickup(i)).size()>0);
    }
    assert(primary.size()==73&&artists[0]==51&&artists[1]==22&&archives[0]==40&&archives[1]==19&&experiments==4);
    for(int j=0;j<26;++j){assert(programSource(primaryProgram(j))==49+j);assert(srvBrowser::presentationOrder(primaryProgram(j))==j);}
    for(int i=79;i<=82;++i){assert(!archivedProgram(i));assert(consoleProgramSettings(i).lanes[0].circuit[bbMode]==1);}
    int modern=0,rotor=0,clapton=0;
    for(int i=previousFactoryCount();i<v0212ProgramCount();++i){
        auto* rev=presetRevision(i);assert(rev&&!archivedProgram(i)&&archivedProgram(rev->source));
        const auto r=consoleProgramSettings(i),ref=consoleProgramSettings(rev->reference);
        assert(r.main[rigMode]==1);
        for(int v=0;v<2;++v){
            const auto a=render(ref,v),b=render(r,v),strong=render(r,v,3);
            const double error=db(b.rms/a.rms);
            std::cout<<i<<" "<<programName(i)<<" variant "<<v<<" level change "<<error<<" dB; peak "<<b.peak<<" high input "<<strong.peak<<"\n";
            assert(std::abs(error)<1.5&&b.peak<.86&&strong.peak<.98);
        }
        for(float rate:{44100.f,96000.f,192000.f})assert(render(r,0,1,rate).rms>1e-5);
        if(rev->kind==ModernBoard){++modern;assert(customBoard(r.lanes[0].board));assert(displayedPedalMask(r.lanes[0].board)!=0);
            assert(r.lanes[0].tone[ampModel]==ref.lanes[0].tone[ampModel]);
        }else if(rev->kind==PhysicalRotary){++rotor;
            bool found=false;for(int l=0;l<laneCount;++l){
                const auto& a=r.lanes[l];const auto& b=ref.lanes[l];
                assert(a.mix[rotaryRoute]==b.mix[rotaryRoute]&&a.mix[motorMode]==b.mix[motorMode]);
                if(a.mix[enabled]>.5f&&a.mix[rotaryRoute]>0&&a.tone[rotary]>0){assert(a.circuit[rotaryCircuit]==1);found=true;}
            }assert(found);
        }else {++clapton;assert(r.lanes[0].circuit[eraAmp]>0);
            if(rev->kind==ChampSong)assert(r.lanes[0].circuit[eraAmp]==vintage::TweedChamp&&nativeCabModel(r.lanes[0].cabExtra,false,int(r.lanes[0].tone[cabModel]))==8);
        }
    }
    assert(modern==6&&rotor==8&&clapton==6);
    using namespace srvLanePanel;
    const Panel panels[]{Jtm100,Champ5F1,HD130,AC30,DualShowman,SuperLead,SilverChamp};
    const int heights[]{160,154,135,140,129,151,155};
    std::set<int> used;
    for(int x=0;x<7;++x){auto m=mapping(srvAmp::Jtm100+x);assert(m.panel==panels[x]&&used.insert(m.panel).second);
        assert(m.lampX>1300&&m.lampX+m.lensDiameter/2<1536&&m.lampY-m.lensDiameter/2>0&&m.lampY+m.lensDiameter/2<heights[x]);
        for(int w:{1200,1280,1400,1600}){Rect area{0,0,(w-48)/4-25,42};const auto f=fit(area,1536,heights[x]);assert(area.contains(f)&&f.w>=240&&f.h>=19);}
    }
    std::cout<<"132 unique program IDs, 73 primary (51 SRV/22 Clapton), 59 archived; 20 revisions calibrated, no song deletions, seven distinct panel mappings.\n";
}
