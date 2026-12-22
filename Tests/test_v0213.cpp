#include "../DSP/RigEngine.h"
#include "../Source/FactoryArtistCatalog.h"
#include "../Source/AmpPanelLayout.h"
#include <cassert>
#include <iostream>
#include <set>
using namespace srv;
struct Stats{double rms,peak;};
static Stats render(const RigSettings& rig,float fs,int block,float level){
    RigEngine e;e.prepare(fs);
    int n=int(fs*.10f);std::vector<float> a(n),b(n);
    for(int i=0;i<n;++i){float t=float(i)/fs;
        a[i]=level*(.13f*std::sin(2*pi*110*t)+.03f*std::sin(2*pi*870*t));
        b[i]=a[i]*.8f;
    }
    for(int i=0;i<n;i+=block){float* p[]{a.data()+i,b.data()+i};e.process(p,2,std::min(block,n-i),rig);}
    double sum=0,peak=0;
    for(const auto& v:{a,b})for(float x:v){assert(std::isfinite(x));sum+=x*x;peak=std::max(peak,double(std::abs(x)));}
    return {std::sqrt(sum/(2*n)),peak};
}
int main(){
    assert(v0212ProgramCount()==132&&hendrixCount()==25&&programCount()==157);
    std::set<int> ids;
    for(int i=0;i<programCount();++i){assert(ids.insert(stableProgramId(i)).second);assert(migrateProgramId(stableProgramId(i))==i);}
    for(int i=0;i<hendrixCount();++i){
        const auto& h=hendrixTones[size_t(i)];const int program=i+v0212ProgramCount();
        auto r=consoleProgramSettings(program);const auto& l=r.lanes[0];const auto& b=l.board;
        assert(r.main[rigMode]==1&&r.main[frontOn]==0&&r.performance[monoDI]==1);
        assert(srvBrowser::factoryMetadata(program).artist==srvBrowser::JimiHendrix&&primaryProgram(program)==program);
        assert(l.circuit[hendrixAmp]==h.amp&&l.cabExtra[hendrixCabA]==h.cab);
        assert(l.mix[enabled]>.5f);for(int j=1;j<laneCount;++j)assert(r.lanes[j].mix[enabled]<.5f);
        assert(customBoard(b)&&b[modularBoard]==1);
        assert(pedalEnabled(b,4)==bool(h.devices&HGe)&&pedalEnabled(b,5)==bool(h.devices&HSi));
        assert(pedalEnabled(b,3)==bool(h.devices&HOct)&&pedalEnabled(b,2)==bool(h.devices&HWah));
        assert((b[vibeOn]>.5f)==bool(h.devices&HVibe));
        assert(!pedalEnabled(b,0)&&!pedalEnabled(b,1)&&!pedalEnabled(b,6)&&!pedalEnabled(b,7));
        if(h.devices&HGe)assert(b[fuzzCircuit]==1);
        if(h.devices&HSi)assert(b[siCircuit]==1);
        if(h.devices&HOct)assert(b[octCircuit]==1);
        if(h.devices&HWah)assert(b[wahCircuit]==2);
        for(float fs:{44100.f,48000.f,96000.f,192000.f}){
            const auto s=render(r,fs,127,1),strong=render(r,fs,512,3),quiet=render(r,fs,127,0);
            std::cout<<program<<" "<<h.name<<" "<<fs<<" RMS "<<s.rms<<" peak "<<s.peak<<" strong "<<strong.peak<<" silence RMS "<<quiet.rms<<std::endl;
            assert(s.rms>0.001&&s.rms<.25&&s.peak<.98&&strong.peak<1.001&&quiet.rms<.003);
        }
    }
    for(int w:{1132,1332,1532})for(int h:{350,440,467,592,717}){
        for(const int model:{srvAmp::Filmosound385,srvAmp::Silvertone1484}){
            const bool f=model==srvAmp::Filmosound385;
            const auto g=srvAmp::geometry(w,h,model,f?0:2);
            assert((srvUi::Rect{0,0,w,h}.contains(g.outer)));
            assert(g.outer.contains(g.plate)&&g.plate.contains(g.name)&&g.plate.contains(g.power)&&g.plate.contains(g.knobs)&&g.plate.contains(g.switches));
            assert(std::abs(g.outer.w*(f?916:519)-g.outer.h*(f?1718:1540))<(f?1718:1540));
            assert(g.plate.h>=43&&g.knobs.h>40);
            if(f)assert(g.plate.w*100/g.outer.w<=60&&g.plate.h*100/g.outer.h<=20);
            for(int i=0;i<(f?2:9);++i){auto cell=srvAmp::knobGeometry(g,model,f?2:9,i);assert(g.knobs.contains(cell.slider)&&g.knobs.contains(cell.label));}
            for(int i=0;i<(f?0:2);++i){auto cell=srvAmp::switchCell(g.switches,2,i);assert(g.switches.contains(cell)&&cell.h>=26);}
        }
    }
    std::cout<<"25 independent Hendrix slots verified; modern board and circuit selection, 100 sample-rate cases, strong-input and silence tests; corrected panel aspect and bounds."<<std::endl;
}
